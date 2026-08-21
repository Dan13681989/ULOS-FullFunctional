#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdint.h>

typedef void (*task_func_t)(void);

void scheduler_init(void);
int  task_create(task_func_t func);
void task_yield(void);
void schedule(void);
void task_exit(void);

extern int task_count;
extern int current_task;

#endif
