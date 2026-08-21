#include "idt.h"
#include <string.h>

static struct idt_entry idt[IDT_ENTRIES];
static struct idt_ptr idtp;

extern void idt_load(uint32_t);
extern uint32_t isr_stubs[];
extern uint32_t irq_stubs[];
extern void isr128();

void idt_set_gate(int num, uint32_t base, uint16_t sel, uint8_t flags) {
    idt[num].base_low  = base & 0xFFFF;
    idt[num].base_high = (base >> 16) & 0xFFFF;
    idt[num].selector  = sel;
    idt[num].zero      = 0;
    idt[num].flags     = flags;
}

void idt_init(void) {
    memset(idt, 0, sizeof(idt));

    idtp.limit = sizeof(idt) - 1;
    idtp.base  = (uint32_t)&idt;

    for (int i = 0; i < 32; i++) {
        idt_set_gate(i, isr_stubs[i], 0x08, 0x8E);
    }
    for (int i = 0; i < 16; i++) {
        idt_set_gate(32 + i, irq_stubs[i], 0x08, 0x8E);
    }
    idt_set_gate(0x80, (uint32_t)isr128, 0x08, 0x8E);

    idt_load((uint32_t)&idtp);
}
