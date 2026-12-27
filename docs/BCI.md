
BCI module

Status: simulated. src/bci.c prints BCI module initialized (simulated) and otherwise does nothing yet. This document records the
intended design so the stub can be filled in without guesswork.

Scope

ULOS consumes processed intent events, not raw neural samples. Raw
signal acquisition belongs in a driver outside the kernel; the kernel
sees intent events (e.g. "select", "scroll up", "focus next").

Intended data flow

text
hardware → driver → [ ring buffer ] → intent decoder → scheduler
Requirements (target, not yet implemented)

Bounded latency: intent decode ≤ 1 ms p99.
Isolation: BCI buffers are not readable from userland.
No timing side channels: the decode path must not branch on secret state.
Deterministic queueing: ring buffer depth fixed at compile time,
drop-oldest on overflow.
Open questions

Which BCI hardware profile is the first reference target?
Ring buffer depth — start at 256 events?
Which intent vocabulary is minimal for the shell
(select / scroll / confirm / cancel)?
Files

src/bci.c — module stub
src/bci.h — public interface
