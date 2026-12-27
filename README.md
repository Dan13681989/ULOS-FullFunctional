# ULOS — Universal Layered Operating System

A small x86 kernel with a modular design, a cooperative scheduler, a shell,
and two simulation-only modules (BCI and quantum) that sketch the long-term
direction.

> **Status: early prototype.** Boots via GRUB to a shell. BCI and quantum
> modules are simulated stubs. See [Roadmap](#roadmap).

## What works

| Feature | State |
|---|---|
| Boot via GRUB (BIOS, i386) | ✅ |
| VGA text console + COM1 serial mirror | ✅ |
| Kernel heap (`kmalloc` / `kfree`, splitting, no coalescing yet) | ✅ |
| Cooperative round-robin scheduler | ✅ |
| Polling keyboard driver | ✅ |
| Shell (`help`, unknown-command handling) | ✅ |
| BCI module | 🟡 simulated |
| Quantum module | 🟡 simulated |
| Preemptive scheduling, filesystem, paging | ❌ not yet |

## Quick start

The kernel is 32-bit i386 ELF. It builds with a Linux toolchain
(`nasm`, `gcc -m32`, `ld -m elf_i386`, `grub-mkrescue`). On macOS and
Windows, use the Docker image — macOS cannot build it natively.

### Build with Docker (any OS)

```bash
git clone https://github.com/Dan13681989/ULOS-FullFunctional.git
cd ULOS-FullFunctional
docker build -t ulos .
docker run --rm -v "$PWD":/workspace ulos make
This produces build/ulos.iso and build/kernel.bin.

Build natively (Linux)

bash
sudo apt-get install -y nasm gcc make xorriso grub-pc-bin mtools
make
Boot it

With QEMU installed on the host (brew install qemu on macOS,
apt-get install qemu-system-x86 on Debian/Ubuntu):

bash
make run
That boots build/ulos.iso in a QEMU window. For a terminal-only boot:

bash
qemu-system-i386 -cdrom build/ulos.iso -m 128M -serial stdio -display curses
Or boot the bare kernel without an ISO (what CI does):

bash
qemu-system-i386 -kernel build/kernel.bin -m 128M -serial stdio -display none
Expected serial output:

text
ULOS - Universal Layered Operating System
Initializing...
Heap ready
Keyboard ready
Scheduler ready
BCI module initialized (simulated)
Quantum module initialized (simulated)
BOOT OK
ULOS Shell ready. Type 'help' for commands.
>
Run the tests

bash
make test
Expected: test_heap: PASS. On macOS this works natively (the test is host
C, not kernel C); the kernel build itself still needs Docker on macOS.

Project layout

text
src/            kernel source — all modules and headers live here
  boot.s        Multiboot entry (nasm)
  kernel.c      kernel_main, task_worker
  console.c/.h  VGA text console + serial (COM1) mirror
  heap.c/.h     kmalloc/kfree (1 MB heap at 0x200000)
  keyboard.c/.h polling keyboard driver
  scheduler.c/.h cooperative round-robin
  shell.c/.h    interactive shell
  bci.c/.h      BCI module (simulated)
  quantum.c/.h  quantum module (simulated)
  io.h          port I/O helpers
  linker.ld     linker script
iso/boot/       GRUB files (grub.cfg, kernel.bin)
tests/          host-side unit tests
build/          build artifacts
.github/        CI workflow
Architecture

text
┌──────────────────────────────────────────────┐
│ shell  (interactive commands)                │
├──────────────────────────────────────────────┤
│ bci (sim)   quantum (sim)   keyboard         │
├──────────────────────────────────────────────┤
│ scheduler   heap   console                   │
├──────────────────────────────────────────────┤
│ kernel_main · boot.s · linker.ld             │
└──────────────────────────────────────────────┘
Module contracts live in each src/<module>.h. See
docs/ARCHITECTURE.md for the dependency rules.

CI

Every push and PR builds the kernel, runs make test, and boots
build/kernel.bin headless under QEMU, grepping the serial log for
BOOT OK. See .github/workflows/ci.yml.

Roadmap

☑ GRUB boot, VGA console, serial mirror
☑ Heap (kmalloc / kfree)
☑ Cooperative scheduler
☑ Polling keyboard driver
☑ Shell
☑ Unit test + CI (build, test, boot smoke test)
☑ BCI module (simulated)
☑ Quantum module (simulated)
□ Preemptive scheduler (timer IRQ)
□ Coalescing kfree
□ Real BCI intent decoder (see docs/BCI.md)
□ Quantum-hybrid scheduling policy (see docs/QUANTUM.md)
□ Filesystem
□ More unit tests
Contributing

See CONTRIBUTING.md. Issues and PRs welcome.

License

See LICENSE.
