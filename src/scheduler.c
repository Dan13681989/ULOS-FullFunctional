#include "scheduler.h"
#include "console.h"
#include "heap.h"

#define MAX_TASKS 16
#define STACK_SIZE 8192

typedef struct {
    task_func_t func;
    uint32_t esp;
    int active;
} task_t;

static task_t tasks[MAX_TASKS];
int current_task = -1;
int task_count = 0;

extern uint32_t saved_esp;  // defined in interrupts.s

void scheduler_init(void) {
    for (int i = 0; i < MAX_TASKS; i++) {
        tasks[i].active = 0;
        tasks[i].esp = 0;
    }
    task_count = 0;
    current_task = -1;
}

int task_create(task_func_t func) {
    if (task_count >= MAX_TASKS) return -1;

    int idx = task_count;
    tasks[idx].func = func;
    tasks[idx].active = 1;

    uint8_t *stack = kmalloc(STACK_SIZE);
    if (!stack) return -1;

    uint32_t *stack_top = (uint32_t*)(stack + STACK_SIZE);

    // Interrupt frame (eip, cs, eflags)
    uint32_t *iframe = stack_top - 3;
    iframe[0] = (uint32_t)func;  // eip
    iframe[1] = 0x08;            // cs
    iframe[2] = 0x202;           // eflags (IF set)

    // Error code and int_no (skipped by add esp,8)
    uint32_t *error_code = iframe - 1;
    *error_code = 0;
    uint32_t *int_no = error_code - 1;
    *int_no = 0x80;

    // pusha context (8 regs)
    uint32_t *ctx = int_no - 1;
    for (int i = 0; i < 8; i++) ctx[i] = 0;

    tasks[idx].esp = (uint32_t)ctx;
    task_count++;
    return idx;
}

void schedule(void) {
    if (task_count == 0) return;

    if (current_task >= 0) {
        tasks[current_task].esp = saved_esp;
    }

    int next = (current_task < 0) ? 0 : (current_task + 1) % task_count;
    while (!tasks[next].active) {
        next = (next + 1) % task_count;
        if (next == current_task) break;
    }

    current_task = next;

    __asm__ volatile("mov %0, %%esp" : : "r"(tasks[current_task].esp));
}

void task_yield(void) {
    __asm__ volatile("int $0x80");
}

void task_exit(void) {
    if (current_task >= 0) {
        tasks[current_task].active = 0;
    }
    schedule();
    for (;;) __asm__("hlt");
}
