#include "scheduler.h"
#include "console.h"

#define MAX_TASKS 16
#define STACK_SIZE 4096

typedef struct {
    task_func_t func;
    unsigned long stack[STACK_SIZE];
    unsigned long esp;
    int active;
} task_t;

static task_t tasks[MAX_TASKS];
static int current_task = -1;
static int task_count = 0;

static void task_exit(void) {
    tasks[current_task].active = 0;
    task_yield();
}

void scheduler_init(void) {
    for (int i = 0; i < MAX_TASKS; i++) {
        tasks[i].active = 0;
    }
    task_count = 0;
    current_task = -1;
}

void task_create(task_func_t func) {
    if (task_count >= MAX_TASKS) return;

    int idx = task_count;
    tasks[idx].func = func;
    tasks[idx].active = 1;
    tasks[idx].esp = (unsigned long)&tasks[idx].stack[STACK_SIZE - 1];

    unsigned long *stack = (unsigned long*)tasks[idx].esp;
    *--stack = (unsigned long)task_exit;
    *--stack = 0;
    *--stack = 0;
    *--stack = 0;
    *--stack = 0;
    tasks[idx].esp = (unsigned long)stack;

    task_count++;
}

void task_yield(void) {
    if (task_count == 0) return;

    if (current_task >= 0) {
        asm volatile(
            "pushal\n"
            "movl %%esp, %0\n"
            : "=r"(tasks[current_task].esp)
            :
            : "memory"
        );
    }

    int next = current_task;
    do {
        next = (next + 1) % task_count;
    } while (!tasks[next].active && next != current_task);

    if (next == current_task && !tasks[next].active) {
        while (1) {}
    }

    current_task = next;

    asm volatile(
        "movl %0, %%esp\n"
        "popal\n"
        "ret\n"
        :
        : "r"(tasks[current_task].esp)
        : "memory"
    );
}

void scheduler_start(void) {
    if (task_count == 0) return;

    current_task = 0;
    asm volatile(
        "movl %0, %%esp\n"
        "popal\n"
        "ret\n"
        :
        : "r"(tasks[current_task].esp)
        : "memory"
    );
}
