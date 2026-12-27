
Contributing to ULOS

Thanks for taking a look. ULOS is an early-stage hobby kernel; small,
focused PRs are the easiest to review.

Dev setup

Build and test everything in Docker (works on any OS):

bash
docker build -t ulos .
docker run --rm -v "$PWD":/workspace ulos make        # build kernel + ISO
docker run --rm -v "$PWD":/workspace ulos make test   # host unit tests
Boot interactively in a terminal:

bash
docker run --rm -it -v "$PWD":/workspace ulos \
  qemu-system-i386 -cdrom build/ulos.iso -m 128M -display curses
On Linux you can also build natively — see the README for the package list.

Ground rules

One logical change per PR.
Every new kernel function needs at least one test in tests/ when it is
host-testable (see tests/test_heap.c and HEAP_HOST_TEST in src/heap.c).
Update the header (src/<module>.h) when you change a module's contract,
and update docs/ARCHITECTURE.md if the change is structural.
Boot smoke test must pass: BOOT OK on serial. CI enforces it.
Commit style

<module>: <imperative summary>, e.g.

heap: add coalescing on kfree
console: fix scroll on newline
ci: cache apt packages
Where help is needed

scheduler: preemptive variant with timer IRQ
heap: coalescing on kfree
bci: define the raw → intent abstraction (see docs/BCI.md)
tests: more host-side tests (console, shell parsing)
docs: fill in the design docs where marked
Reporting bugs

Open an issue with the bug-report template. Include:

commit hash (git rev-parse --short HEAD)
host OS and how you built (Docker / native)
the QEMU command you ran
what you expected vs. what happened
the serial log (-serial stdio output), if you can capture it
Code style

Match the surrounding code. Four-space indent in C, no C++ features,
freestanding C only in src/ (no libc). Host-side tests in tests/ may
use libc.
