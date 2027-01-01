# Advanced — Channel Select

> This is an advanced topic. Core Tauraro development does not require understanding this. See the [Advanced Docs Index](README.md).

---

## Overview

Basic channel usage (see [chapter 16](../16_concurrency.md)) covers sending and receiving on a single channel. `chan_select:` lets you wait on *multiple* channel operations simultaneously, taking whichever one is ready first.

---

## When You Need This

- You are reading from multiple producers and want to process whichever message arrives first (fan-in)
- You need a timeout: do the channel operation, but give up after N milliseconds
- You need a non-blocking channel check: attempt an operation, but don't block if nothing is ready
- You are implementing a cancellation mechanism using a "done" channel

---

## Syntax Reference

```python
chan_select:
    case msg = chan_a.recv():
        # msg received from chan_a
        print(f"got {msg} from a")

    case chan_b.send(42):
        # successfully sent 42 to chan_b
        print("sent to b")

    case timeout(100):
        # no arm was ready within 100 milliseconds
        print("timed out")
```

A non-blocking form replaces the `timeout` arm with `case default:`, which runs
when no other arm is ready at once.

Rules:
- The keyword is `chan_select:`, and every arm starts with `case`
- Each channel arm is `v = ch.recv()` or `ch.send(value)`; `v` has the channel's element type, and
  the channel may be any expression (`chans[0]`), evaluated once when the statement starts, as is a
  value to send
- `break` and `continue` in an arm body apply to the enclosing loop
- Use at most one `timeout(ms)` arm and at most one `default` arm
- Do not combine `timeout` and `default`: the compiler accepts both, but `default` runs
  immediately, so the timeout never fires
- If several arms are ready, the search starts at a random arm
- A `recv` arm is ready only when a value is buffered; a closed, empty channel does not make it ready
- When every channel arm's channel is closed for good (nothing left to receive, nothing can be sent)
  and there is no `timeout` or `default` arm, the statement ends without running any arm
- The statement is a polling loop: while it waits it keeps checking the arms (yielding between
  rounds), so a long wait uses CPU

---

## Examples

### Fan-in: reading from two producers

```python
def merge(chan_a: Chan[int], chan_b: Chan[int], out: Chan[int]) -> void:
    while true:
        chan_select:
            case msg = chan_a.recv():
                out.send(msg)
            case msg = chan_b.recv():
                out.send(msg)
```

This loop reads from whichever channel has a message and forwards it to `out`.

### Timeout: give up if nothing arrives

```python
def fetch_with_timeout(req_chan: Chan[int], resp_chan: Chan[int]) -> Option[int]:
    req_chan.send(1)
    mut out: Option[int] = Option.None
    chan_select:
        case result = resp_chan.recv():
            out = Option.Some(result)
        case timeout(500):    # 500ms
            pass
    return out
```

### Non-blocking check with default

```python
def try_recv(ch: Chan[int]) -> Option[int]:
    mut out: Option[int] = Option.None
    chan_select:
        case val = ch.recv():
            out = Option.Some(val)
        case default:
            pass    # nothing in the channel right now
    return out
```

Use `default` for polling — check channels without ever blocking.

### Cancellation via a "done" channel

A common pattern for stopping a worker task gracefully:

```python
def worker(work: Chan[int], done: Chan[bool]) -> void:
    mut running = true
    while running:
        chan_select:
            case job = work.recv():
                print(f"job {job}")
            case stop = done.recv():
                print("worker stopping")
                running = false

async def main():
    mut work: Chan[int] = Chan.init(16)
    mut done: Chan[bool] = Chan.init(1)

    task_group:
        spawn worker(work, done)
        work.send(1)
        work.send(2)
        # signal shutdown
        done.send(true)
```

Jobs still queued when the `done` arm wins are not processed. `task_group:` and `spawn`
must appear inside an `async def`.

### Sending to one of multiple channels

```python
def send_either(msg: int, first: Chan[int], second: Chan[int]) -> void:
    mut sent = false
    while not sent:
        chan_select:
            case first.send(msg):
                sent = true
                print("sent to channel 0")
            case second.send(msg):
                sent = true
                print("sent to channel 1")
            case timeout(1000):
                print("all channels full — retrying")
```

---

## Common Mistakes

**Forgetting `default` when you don't want to block.** A `chan_select:` with no `default` and no `timeout` waits until one arm is ready or every channel in it is closed. If all channels are empty and nobody closes them or sends, it never returns:

```python
# HANGS if both channels are empty, stay open and no sender exists:
chan_select:
    case msg = chan_a.recv():
        print(msg)
    case msg = chan_b.recv():
        print(msg)
```

Add a `case default:` arm or a `case timeout(ms):` arm to prevent this.

**Using `chan_select:` for a single channel without a timeout or default.** Just call `.recv()` or `.send()` directly; they block on a condition variable instead of polling.

**Expecting deterministic ordering.** When multiple arms are ready at the same time, any of them may be chosen. Do not write code that depends on a specific arm being chosen first.

---

## Best Practices

- **Always have an exit path.** Every `chan_select:` loop should have a `timeout` arm, a `default` arm, or a `done` channel that can end the loop.
- **Use `timeout` for operations that must not wait forever.**
- **Keep `case` bodies short.** Heavy work inside an arm delays the next iteration.
- **Use a dedicated `done` channel for cancellation** rather than a flag variable.
- **Size channels appropriately.** Capacity is at least 1: `Chan.init(0)` behaves like `Chan.init(1)`, so there is no unbuffered rendezvous channel.

---

See also:
- [16 — Concurrency](../16_concurrency.md)
- [06 — Sendable](06_sendable.md)
