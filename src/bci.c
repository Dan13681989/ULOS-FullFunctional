#include "bci.h"
#include "console.h"

static int simulated_signal = 42;

void bci_init(void) {
    console_printf("BCI module initialized (simulated)\n");
}

int bci_read_signal(void) {
    simulated_signal = (simulated_signal * 7 + 3) % 100;
    return simulated_signal;
}
