#include "console.h"
#include "keyboard.h"
#include "scheduler.h"
#include "heap.h"
#include "shell.h"
#include "bci.h"
#include "quantum.h"

void task_worker(void) {
    int i = 0;
    while (1) {
        // Print only every 1000 iterations to avoid spam
        if (i % 1000 == 0) {
            console_printf("[Worker] %d\n", i);
        }
        i++;
        task_yield();
    }
}

void kernel_main(unsigned long magic, unsigned long addr) {
    (void)magic;
    (void)addr;

    console_init();
    console_printf("ULOS - Universal Layered Operating System\n");
    console_printf("Initializing...\n");

    heap_init();
    console_printf("Heap ready\n");

    keyboard_init();
    console_printf("Keyboard ready\n");

    scheduler_init();
    console_printf("Scheduler ready\n");

    bci_init();
    quantum_init();

    task_create(task_worker);

    // Run the shell (main task never returns)
    console_printf("BOOT OK\n");
    shell_run();

    while (1) __asm__("hlt");
}
