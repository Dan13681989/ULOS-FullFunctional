#include "console.h"
#include "idt.h"
#include "pic.h"
#include "timer.h"
#include "keyboard.h"
#include "scheduler.h"
#include "paging.h"
#include "heap.h"
#include "shell.h"
#include "bci.h"
#include "quantum.h"

void task_worker(void) {
    int i = 0;
    while (1) {
        console_printf("[Worker] %d\n", i++);
        task_yield();
    }
}

void kernel_main(unsigned long magic, unsigned long addr) {
    (void)magic;
    (void)addr;

    console_init();
    console_printf("ULOS - Universal Layered Operating System\n");
    console_printf("Initializing subsystems...\n");

    heap_init();
    console_printf("Heap initialized\n");

    paging_init();
    console_printf("Paging enabled\n");

    idt_init();
    pic_remap(32, 40);
    console_printf("IDT and PIC configured\n");

    timer_init(100);
    console_printf("Timer started\n");

    keyboard_init();
    console_printf("Keyboard ready\n");

    scheduler_init();
    console_printf("Scheduler ready\n");

    bci_init();
    quantum_init();

    task_create(task_worker);

    __asm__ volatile("sti");

    shell_run();

    while (1) __asm__("hlt");
}
