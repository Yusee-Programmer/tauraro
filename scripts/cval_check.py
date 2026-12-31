#!/usr/bin/env python3
"""C-step ownership-trace checker (12_formal_core.md §8 A1, gap G-50).

Judges one run of an emitted C program, compiled with -DTAURARO_OWN_TRACE and
-finstrument-functions (see the instrumentation block at the end of
runtime/tauraro_rt.h), against the ownership facts that `tauraroc --emit-proof`
exported for the same source and that Lean validated (Tauraro.Validate core
functions + Tauraro.MirValidate live OC-MIR functions).

This is TESTING-LEVEL validation of the MIR -> C step: it checks the events of
the runs it is given, not every path, and it trusts the recorder (the runtime
macro layer, gcc's -finstrument-functions, dladdr). It does not parse C.

Checks (every one must hold, otherwise exit 1 with the first violation):

  V1  refcount automaton, per object: every retain/release targets an object
      allocated through the traced layer and not yet freed; the count the
      runtime reports before each operation equals the count reconstructed from
      the object's own event history (so no count change bypasses the traced
      primitives); a release frees the object exactly when the count reaches 0.
      (C-level counterpart of emitted_no_memory_error / emitted_mir_no_error.)
  V2  no leak at program end: the run terminates normally (END record) and every
      allocated object has been freed.  (Counterpart of emitted_no_leak_store_free
      / emitted_leak_only_cycles for these acyclic programs, emitted_mir_no_leak.)
  V3  frame-exit leak freedom: for every activation of a function f whose
      exported model gives no escape route -- no OC-MIR return/raise consumes an
      owned RC place of f, and no core function reachable from f stores into a
      heap object derived from its own parameters -- every object allocated
      while that activation is on the stack is freed before it returns.
      (Counterpart of emitted_mir_no_leak: own p = 0 at every exit.)  The escape
      analysis only decides WHERE V3 is applied: if it wrongly declared a
      function escape-free, V3 could only reject a correct run, never accept a
      wrong one (fail-closed).
  V4  activation conformance: every instrumented C function that runs is one of
      the functions exported (and validated) as both a core FnDef and an OC-MIR
      MirFn, and entries/exits are properly nested.

Usage: cval_check.py <emitted.lean> <trace.txt>
"""
import re
import sys


def fail(code, msg):
    print("REJECT %s: %s" % (code, msg))
    sys.exit(1)


def nat_list(s):
    s = s.strip()
    return [int(x) for x in s.split(",") if x.strip()] if s else []


def parse_lean(text):
    # ---- core functions (Tauraro.Validate FnDef) ----
    core = {}          # name -> dict(fid, params, body)
    fidx = {}          # FnList id -> fn_k index
    m = re.search(r"def emittedFns : FnList := \[(.*?)\]\n", text)
    if m:
        for a, b in re.findall(r"\((\d+), fn_(\d+)\)", m.group(1)):
            fidx[int(a)] = int(b)
    k_to_name = {}
    for mm in re.finditer(r"^-- (\S+)\ndef fn_(\d+) : FnDef :=\n(.*?)(?=^\n|^-- |^def )", text, re.S | re.M):
        name, k, body = mm.group(1), int(mm.group(2)), mm.group(3)
        pm = re.match(r"\s*⟨\[(.*?)\],", body, re.S)
        params = [int(p) for p in re.findall(r"\((\d+), \.\w+\)", pm.group(1))] if pm else []
        core[name] = {"k": k, "params": params, "body": body}
        k_to_name[k] = name
    # ---- live OC-MIR functions (Tauraro.MirValidate MirFn) ----
    mir = {}
    for mm in re.finditer(r"^-- live OC-MIR: (\S+) \(.*?\)\ndef mirFn_\d+ : MirFn :=\n\s*⟨\d+, \[([0-9, ]*)\], \[([0-9, ]*)\],(.*?)(?=^-- live OC-MIR|^def emittedMirFns)",
                          text, re.S | re.M):
        name, owned, body = mm.group(1), set(nat_list(mm.group(2))), mm.group(4)
        owned_ret = False
        for t in re.findall(r"MirTerm\.t(?:Return|Raise) \[([0-9, ]*)\]", body):
            if set(nat_list(t)) & owned:
                owned_ret = True
        mir[name] = {"owned": owned, "owned_ret": owned_ret}
    return core, fidx, k_to_name, mir


STORE_RE = re.compile(r"\b(store|lpush|lset|dset|sadd) (\d+)\b")
DERIVE_RE = re.compile(r"\b(dup|mov|load|borrow|mborrow|lpop) (\d+) (\d+)\b")
DERIVE3_RE = re.compile(r"\b(lget|dget|ddel) (\d+) (\d+) \d+\b")
CALL_RE = re.compile(r"\bcall (\d+) (\d+) \[([0-9, ]*)\]")


def stores_into_params(fn):
    """Flow-insensitive: does the core body store into a slot derived from a parameter?"""
    derived = set(fn["params"])
    body = fn["body"]
    edges = [(int(d), int(s)) for _, d, s in DERIVE_RE.findall(body)]
    edges += [(int(d), int(s)) for _, d, s in DERIVE3_RE.findall(body)]
    calls = [(int(d), nat_list(a)) for d, _, a in CALL_RE.findall(body)]
    changed = True
    while changed:
        changed = False
        for d, s in edges:
            if s in derived and d not in derived:
                derived.add(d); changed = True
        for d, args in calls:
            if d not in derived and any(a in derived for a in args):
                derived.add(d); changed = True
    return any(int(t) in derived for _, t in STORE_RE.findall(body))


def escape_free(name, core, fidx, k_to_name, mir):
    if name not in mir or name not in core or mir[name]["owned_ret"]:
        return False
    seen, work = set(), [name]
    while work:
        n = work.pop()
        if n in seen:
            continue
        seen.add(n)
        if n not in core or stores_into_params(core[n]):
            return False
        for _, fid, _ in CALL_RE.findall(core[n]["body"]):
            k = fidx.get(int(fid))
            if k is None or k not in k_to_name:
                return False
            work.append(k_to_name[k])
    return True


def main():
    if len(sys.argv) != 3:
        print(__doc__)
        sys.exit(2)
    text = open(sys.argv[1], encoding="utf-8").read()
    core, fidx, k_to_name, mir = parse_lean(text)
    if not mir or not core:
        fail("INPUT", "no core/OC-MIR functions found in %s" % sys.argv[1])
    validated = set(core) & set(mir)
    esc_free = {n: escape_free(n, core, fidx, k_to_name, mir) for n in validated}

    objs = {}        # id -> dict(rc, live, alloc_acts)
    acts = []        # stack of (act_id, name)
    act_objs = {}    # act_id -> list of object ids allocated while it was on the stack
    next_act = 0
    n_ev = {"A": 0, "R": 0, "D": 0, "F": 0, "E": 0}
    v3_checked_acts = 0
    v3_checked_objs = 0
    ended = False
    for ln, line in enumerate(open(sys.argv[2], encoding="utf-8", errors="replace"), 1):
        f = line.split()
        if not f:
            continue
        tag = f[0]
        where = "trace line %d (%s)" % (ln, line.strip())
        if ended:
            fail("V2", "event after END at " + where)
        if tag == "A":
            n_ev["A"] += 1
            oid = int(f[1])
            if oid in objs:
                fail("V1", "object %d allocated twice at %s" % (oid, where))
            objs[oid] = {"rc": 1, "live": True, "site": " ".join(f[2:])}
            for aid, _ in acts:
                act_objs[aid].append(oid)
        elif tag in ("R", "D"):
            n_ev[tag] += 1
            op = "retain" if tag == "R" else "release"
            if f[1] == "?":
                fail("V1", "%s of an object not allocated through the traced layer at %s" % (op, where))
            oid = int(f[1])
            o = objs.get(oid)
            if o is None:
                fail("V1", "%s of unknown object %d at %s" % (op, oid, where))
            if not o["live"] or f[2] == "-":
                fail("V1", "%s of FREED object %d (use-after-free / double free) at %s" % (op, oid, where))
            if int(f[2]) != o["rc"]:
                fail("V1", "count of object %d is %s before the %s but its event history gives %d "
                     "(a count change bypassed the traced primitives) at %s" % (oid, f[2], op, o["rc"], where))
            if tag == "R":
                o["rc"] += 1
            else:
                o["rc"] -= 1
                if o["rc"] == 0:
                    o["live"] = False
                    o["await_free"] = True
        elif tag == "F":
            n_ev["F"] += 1
            oid = int(f[1])
            o = objs.get(oid)
            if o is None or not o.get("await_free"):
                fail("V1", "object %d freed while its count was not 0 at %s" % (oid, where))
            o["await_free"] = False
        elif tag == "E":
            n_ev["E"] += 1
            name = f[1]
            if name not in validated:
                fail("V4", "C function '%s' ran but is not an exported+validated core/OC-MIR function (%s)" % (name, where))
            acts.append((next_act, name))
            act_objs[next_act] = []
            next_act += 1
        elif tag == "X":
            name = f[1]
            if not acts or acts[-1][1] != name:
                fail("V4", "exit of '%s' does not match the activation stack %s at %s" % (name, [a[1] for a in acts], where))
            aid, _ = acts.pop()
            if esc_free.get(name):
                v3_checked_acts += 1
                for oid in act_objs[aid]:
                    v3_checked_objs += 1
                    if objs[oid]["live"]:
                        fail("V3", "activation #%d of '%s' returned while object %d (allocated at %s) is still live: "
                             "the exported OC-MIR gives this function no escape route (frame-exit leak) at %s"
                             % (aid, name, oid, objs[oid]["site"], where))
            del act_objs[aid]
        elif tag == "END":
            ended = True
        else:
            fail("INPUT", "unrecognised trace record at " + where)
    if not ended:
        fail("V2", "run did not terminate normally (no END record; recorder stopped the program?)")
    for oid, o in objs.items():
        if o.get("await_free"):
            fail("V1", "object %d reached count 0 but no free was recorded" % oid)
        if o["live"]:
            fail("V2", "object %d (allocated at %s) leaked: count %d at program end" % (oid, o["site"], o["rc"]))
    if acts:
        fail("V4", "activations still open at END: %s" % [a[1] for a in acts])
    ef = sorted(n for n in validated if esc_free[n])
    print("ACCEPT objects=%d retains=%d releases=%d frees=%d activations=%d | V3 on %d activation(s) / %d object-frame pair(s); escape-free fns=%s"
          % (n_ev["A"], n_ev["R"], n_ev["D"], n_ev["F"], n_ev["E"], v3_checked_acts, v3_checked_objs, ",".join(ef) or "-"))


if __name__ == "__main__":
    main()
