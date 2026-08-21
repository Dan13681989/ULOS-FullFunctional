#include "isr.h"
#include "console.h"
#include "pic.h"
#include "scheduler.h"
#include "keyboard.h"
#include "timer.h"

void isr_handler(int int_no) {
    console_printf("Exception %d! Halting.\n", int_no);
    for (;;) __asm__("hlt");
}

void irq_handler(int int_no) {
    if (int_no >= 32 && int_no <= 47) {
        pic_send_eoi(int_no - 32);
    }

    switch (int_no) {
        case 32:
            timer_handler();
            break;
        case 33:
            keyboard_handler();
            break;
        case 0x80:
            schedule();
            break;
        default:
            console_printf("Unhandled IRQ %d\n", int_no);
    }
}
