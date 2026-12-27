# Architecture

## Module contracts

Every module exposes a header `src/<module>.h`. Do not reach into another
module's private state; include only its header.

### console (`src/console.h`)

```c
void console_init(void);
void console_printf(const char *fmt, ...);
void console_putchar(char c);
Writes to VGA text memory at 0xB8000 and mirrors every character to
COM1 (0x3F8).
80x25, scrolls on overflow.
heap (src/heap.h)

c
void heap_init(void);
void *kmalloc(uint32_t size);
void kfree(void *ptr);
1 MB heap at 0x200000.
kmalloc splits blocks when there is room for another header + 4 bytes.
kfree marks the block free; no coalescing yet.
-DHEAP_HOST_TEST swaps the physical address for a static array so the
allocator can be unit-tested on the host (make test).
keyboard (src/keyboard.h)

Polling driver — no IRQ yet. See the header for exact functions.
scheduler (src/scheduler.h)

Cooperative round-robin. Tasks yield with task_yield().
See src/scheduler.h for the task-spawn API.
shell (src/shell.h)

c
void shell_run(void);
Reads from the keyboard and dispatches commands.
help lists commands; unknown input prints Unknown command: ....
bci (src/bci.h)

Simulated module. Prints BCI module initialized (simulated).
Design notes: BCI.md.
quantum (src/quantum.h)

Simulated module. Prints Quantum module initialized (simulated).
Design notes: QUANTUM.md.
kernel (src/kernel.c)

kernel_main(unsigned long magic, unsigned long addr) — entry from
boot.s.
Initializes modules in order, prints BOOT OK, calls shell_run().
Boot flow

GRUB reads iso/boot/grub/grub.cfg and loads multiboot /boot/kernel.bin.
src/boot.s sets up the stack and calls kernel_main.
kernel_main initializes heap → console → keyboard → scheduler →
bci → quantum, prints BOOT OK, then runs the shell.
Dependency rules

kernel.c may include any module header.
shell.c may include keyboard.h, console.h, bci.h, quantum.h.
heap.c and console.c should not include each other or any higher-level
module. (Known cleanup: heap.c currently includes console.h unused;
console.c carries its own outb/inb copies instead of using io.h.)
src/io.h holds port I/O helpers; new code should use it rather than
rolling its own copies.
