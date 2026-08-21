#include "timer.h"
#include "io.h"
#include "scheduler.h"

#define PIT_COMMAND 0x43
#define PIT_CHANNEL0 0x40

static uint32_t tick = 0;

void timer_init(uint32_t frequency) {
    uint32_t divisor = 1193180 / frequency;
    outb(PIT_COMMAND, 0x36);
    outb(PIT_CHANNEL0, divisor & 0xFF);
    outb(PIT_CHANNEL0, (divisor >> 8) & 0xFF);
}

void timer_handler(void) {
    tick++;
    schedule();
}
