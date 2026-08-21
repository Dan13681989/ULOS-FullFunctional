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

    // Stack layout for task start (similar to earlier cooperative version)
    uint32_t *stack_top = (uint32_t*)(stack + STACK_SIZE);
    *--stack_top = (uint32_t)task_exit;  // return address
    *--stack_top = 0;                     // ebp
    *--stack_top = 0;                     // ebx
    *--stack_top = 0;                     // esi
    *--stack_top = 0;                     // edi
    tasks[idx].esp = (uint32_t)stack_top;

    task_count++;
    return idx;
}

void task_yield(void) {
    if (task_count == 0) return;

    // Save current task's ESP
    if (current_task >= 0) {
        __asm__ volatile("pushal");
        __asm__ volatile("movl %%esp, %0" : "=r"(tasks[current_task].esp));
        __asm__ volatile("popal");
    }

    // Find next active task
    int next = current_task;
    do {
        next = (next + 1) % task_count;
    } while (!tasks[next].active && next != current_task);

    if (next == current_task && !tasks[next].active) {
        // No other active tasks
        return;
    }

    current_task = next;

    // Restore next task's ESP
    __asm__ volatile("movl %0, %%esp" : : "r"(tasks[current_task].esp));
    __asm__ volatile("popal");
    __asm__ volatile("ret");
}

void task_exit(void) {
    if (current_task >= 0) {
        tasks[current_task].active = 0;
    }
    task_yield();
    // If we return here, no tasks left; halt
    for (;;) __asm__("hlt");
}
