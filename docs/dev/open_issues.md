# Open issues found by the 2027-01-01 documentation audit

The whole of `docs/` was audited against the compiler on 2027-01-01: every documented example and
claim was compiled or checked. Where a document described intended behaviour that the compiler gets
wrong, the document was left describing the intended behaviour and the bug is listed here. This file
is the to-do list for those bugs; remove an entry in the commit that fixes it (with its regression test).

Status: **fixed** (with the test that pins it), **confirmed** (re-run and reproduced by a second check),
or **reported** (found by one audit pass, minimal repro given, not yet independently re-run).
Memory-safety items are also tracked in [the known soundness gaps](../lang/advanced/10_known_soundness_gaps.md).

## Memory safety (safe code)

| Status | Issue | Test / repro |
|---|---|---|
| fixed | A function local (str / List / class) assigned to a module-level variable left the global dangling (heap-use-after-free) | `tests/regression/global_assign_from_local.tr` |
| fixed | `mut l: List[IAnimal] = [d, d]` stored raw pointers where readers expect boxed interface objects (crash on the first method call) | `tests/regression/safety_audit_fixes.tr` |
| fixed | The same `List[IAnimal]` literal returned from a function, assigned to an existing variable or field (now boxed), or passed as an argument (now [E-5]: bind it first) | `tests/regression/iface_list_literal_return_assign.tr`, `tests/soundness/reject/iface_list_literal_arg.tr` |
| fixed | `str(obj)` / `repr(obj)` of a class with no `__str__`/`__repr__` released the object as a string (heap-use-after-free) | `tests/regression/safety_audit_fixes.tr` |
| fixed | A failing `assert cond, "msg"` crashed (the message struct was passed to `%s`) | prints the message and aborts (runtime `_TR_ASSERT_MSG`) |
| fixed | A tuple literal with more than 8 elements wrote past the 8-slot tuple | `tests/soundness/reject/tuple_more_than_8.tr` ([E-5]) |
| fixed | `LruCache` / `Cache` index removal broke linear-probe chains (evicted keys still reported, recent ones missed) | `tests/regression/lru_remove_probe_chain.tr` |
| reported | `def get_config() -> Dict:` returning a literal, then `cfg.get("host")` printed garbage (`Dict[str, str]` works); untyped Dict with non-str values gives wrong values | see `docs/lang/07_collections.md` |
| reported | `List[int].get(i)` out of range silently returns 0 (`items[i]` is bounds-checked) | `xs.get(10)` on a 3-element list |
| reported | `d.set("count", 5)` on an untyped `Dict` is a runtime null-pointer fatal error, not a compile error | |
| reported | `StrSet`: `add("a"); remove("a"); add("a")` gives `len() == 1` but `to_vec()` has 2 entries | |
| reported | LeakSanitizer leaks: `print(mk().s)` with a `ref str` field (45 B); `shared k = [1, 2]` (64 B); `@value_type` with str/List fields in loops or collections; a global's old value is not released when a function assigns a new one | |
| confirmed | LeakSanitizer leaks: an unbound temporary `Result` (`f().is_err()`); a returned `Option[str]` built from a concatenation; a temporary enum with a collection payload used as a method receiver; a generic-class local on a failing `?` | `print(f().is_err())` with `f() throws str` |

## Type checking gaps (accepted, then a late C error or wrong code)

All of these compile far enough to fail in the C compiler (`[C-1]`/`[ICE]`/`[LNK-1]`) or produce wrong
output instead of giving a Tauraro diagnostic. None is a silent memory error unless noted. All **reported**.

- `type(x)` outside a generic returns a C string literal, so any use (`print(type(3))`, `type(x) == "int"`)
  is a late [C-1] (inside a generic on a `T` value it is now [G-3]).
- Recursive by-value enum ("field has incomplete type") is an [ICE]; an unnamed enum payload
  `Disconnected(str)` binds with the wrong type; an enum `extend` method named `to_str` is [C-1].
- Error handling: `except T as e` using `e` is [C-1]; with several `except` clauses all of them run; in a
  `throws` function `?` and `raise` skip `finally` and a local `except` does not catch the `raise`; a
  `throws str` function may `raise(ClassInstance)`; `?` inside `def main() throws str` is [C-1].
- `with`: `__exit__` is not called when the body returns, raises or breaks (only on normal completion).
- Interfaces: a `-> void` interface method accepts an implementation returning a value ([I-3] skipped);
  parameter types of implementations are not checked; `IAnimal.init("x")` or assigning a non-implementing
  class to an interface variable is a late [C-1]; `[T: IComparable]` with `less_than(self, other: IComparable)`
  is an [ICE]; `[T where T: IKey]` is accepted then [LNK-1]; methods named `read`/`write` in an `extend` of a
  class implementing an interface give [ICE].
- Generics: `def f[K, V](a: List[K], b: List[V])` with an inferred call gives [LNK-1]; `type(x) == "int"` in a
  generic used with str is an [ICE]; `Box.init(3)` (no type argument) is a late [C-1]; a generic printing an
  f-string for int and str is an [ICE]; a generic value type as a Dict value is [C-1].
- Operators: `__add__ -> int` (also `__truediv__`, `__neg__`, `__call__`) types the result as the class;
  `__div__` is not used for `/` (use `__truediv__`); `mut d = a * 2.0` with `__mul__(self, k: float)` is
  [C-1] while `d = a * 2.0` works; `not obj` prints `X.obj at 0x..`.
- Ownership checks: [M-2] is not reported for a `ref` view followed by a move of the owner; [M-4] misses
  `append` and reassignment through a `get(0)` view; [L-3] is not reported for
  `def f(s: ref str) -> ref str from s: return s.upper()`; `view = &items` is [C-1]; default-mode move tracking
  treats `mut b = a` and `b = a` differently for a List.
- Concurrency: `Shared[Mutex[T]]` use is [C-1] ('Mutex' undeclared); `Mutex[List[int]].init([1, 2])` and
  `Atomic[int].init(0)` are C errors; `case chans[0].send(3):` in `chan_select` is [C-1]; a `chan_select`
  recv on a closed empty channel with no timeout arm hangs.
- Misc: `import mod` then `mod.fn()` is [N-3] (qualified module access does not exist); circular imports are
  not diagnosed; the same `pub` function name in two modules silently resolves to the first; a const named
  `O_RDONLY`/`RTLD_LAZY` or a global named `input` gives [ICE]/[C-1].
- FFI: an extern variadic call with extra arguments is [E-4]; `-L dir` before the input file crashes the
  driver, otherwise `-L` and `-fopenmp` are ignored.
- Misc: `a, b = [1, 2]` passes `--check` then fails in C ([R-4]); `Set[int]()` is [LNK-1] and
  `Dict[str, int]()` is [C-1]; `s.clone()` on a `Set` is [LNK-1]; `for v in set` is [C-1]; `items.remove("a")`
  on `List[str]` is a late [C-1]; `ints = floats` (List[float] to List[int]) is accepted; `a: bool = 1` and
  passing 1 to a bool parameter are accepted; `a as B` between unrelated classes is accepted; `if s.find("b"):`
  is accepted ([T-5] not applied to call results); `X += 4` on an immutable global inside a function creates a
  local silently; variant field access `s.code` / `.value` on a Result / `mut x = if c: 1` give late [C-1];
  `@property` is accepted but not implemented ([E-7] on use); a string literal spanning lines is accepted.
- f-strings: `{255:b}` and `{n:,}` print junk; `{b:>6}` on a bool crashes; `f"value = {}"` prints
  `value = None`.
- FFI: `--export-cpp` leaks the boxed `str` slots of a returned or passed tuple.
- Checker gaps that are only caught by the C compile (late `[C-1]`; they were silent miscompiles while the
  driver passed `-w`): `Pointer[A]` passed, returned or assigned as `Pointer[B]`; a pointer stored in an
  `int` or an `int` in a `Pointer` without `as`; a generic `T` bound to two unrelated classes in one call.
  Gaps that go through type-erased storage still build: a class `B` value in a `List[A]` / `Dict[str, A]`,
  `Ok("x")` in a `Result[int, str]`.
- C diagnostics: an `extern "C"` declaration that
  disagrees with the real C signature (`Pointer[int]` for `int*`) is not detected.
- A local in a generic class's method that has the same name as a module global is typed as the global
  when passed to a function value (a global `input` plus `from std.test import ...` gives a false [E-5]).
- `Chan` objects are never freed (LeakSanitizer reports them).
- `str(t)` of a tuple is [C-1]. A freshly built list passed straight to `str()`/`print()` and a
  `Mutex[List[T]]` payload are not freed (LeakSanitizer reports them).
- Element views (`x = xs[i]`, `xs.get(i)`) block mutation of `xs` ([M-4]) until the end of their block,
  not just until the view's last use.
- bindgen: zlib.h emits an undefined `off_t`; Python.h with `--macros` emits reserved words as identifiers;
  `--macros` plus `--link m.c` gives [LNK-1].
- std: `std.net.dns` and `std.net.dnsmsg` both define `class Dns` (an import of both clashes, seen through
  `std.net.client`); `std.async.mutex` exports `RWLock` but only `RwLock` dispatches; top-level tuple
  destructuring from a static method leaves the names undefined; `--no-heap` rejects a fixed-array
  initialiser `[int; 4] = [1, 2, 3, 4]` as a list literal; `Shared[T]` copy then field read is [M-1]/C error.
- Driver: `--prof` exists but is missing from `--help`.
- reported: a tuple holding a collection prints a raw address for it (`print(([1], 2))`).

## How this list was produced

Five audit passes, one per part of `docs/` (README and safety pages; language chapters 01-09; chapters
10-26; the error reference and `docs/dev`; `docs/std`), each compiling the documented examples with
`./tauraroc` and comparing output, error codes and flags. The memory-safety rows marked **fixed** were then
reproduced under ASan with the previous compiler and shown fixed with the new one.
