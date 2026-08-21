#ifndef SCHEDULER_H
#define SCHEDULER_H

typedef void (*task_func_t)(void);

void scheduler_init(void);
void task_create(task_func_t func);
void task_yield(void);
void scheduler_start(void);

#endif
