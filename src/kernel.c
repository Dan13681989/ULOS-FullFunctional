#include "console.h"
#include "scheduler.h"
#include "bci.h"
#include "quantum.h"

void task_a(void) {
    int i = 0;
    while (1) {
        console_printf("[Task A] tick %d\n", i++);
        task_yield();
    }
}

void task_b(void) {
    int i = 0;
    while (1) {
        console_printf("[Task B] tick %d\n", i++);
        task_yield();
    }
}

void kernel_main(unsigned long magic, unsigned long addr) {
    (void)magic;
    (void)addr;

    console_init();
    console_printf("ULOS - Universal Layered Operating System\n");
    console_printf("Initializing scheduler...\n");

    scheduler_init();
    bci_init();
    quantum_init();

    console_printf("Creating tasks...\n");
    task_create(&task_a);
    task_create(&task_b);

    console_printf("Starting scheduler...\n");
    scheduler_start();

    while (1) { }
}
