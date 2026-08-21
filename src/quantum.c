#include "quantum.h"
#include "console.h"

void quantum_init(void) {
    console_printf("Quantum module initialized (simulated)\n");
}

void quantum_schedule_hook(void) {
    int x = 1;
    for (int i = 0; i < 10; i++) x = (x << 1) ^ 0x9E;
    (void)x;
}
