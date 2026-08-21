#include "shell.h"
#include "console.h"
#include "keyboard.h"
#include "scheduler.h"
#include "bci.h"
#include "quantum.h"
#include <string.h>

static void cmd_help(void) {
    console_printf("Available commands:\n");
    console_printf("  help    - show this help\n");
    console_printf("  echo    - print text\n");
    console_printf("  clear   - clear screen\n");
    console_printf("  tasks   - list tasks\n");
    console_printf("  bci     - read simulated BCI signal\n");
    console_printf("  quantum - run quantum schedule hook\n");
    console_printf("  about   - show OS info\n");
}

static void cmd_echo(char *args) {
    console_printf("%s\n", args);
}

static void cmd_clear(void) {
    console_init();
}

static void cmd_tasks(void) {
    console_printf("Current task count: %d\n", task_count);
    console_printf("Running task ID: %d\n", current_task);
}

static void cmd_bci(void) {
    int sig = bci_read_signal();
    console_printf("BCI signal: %d\n", sig);
}

static void cmd_quantum(void) {
    quantum_schedule_hook();
    console_printf("Quantum hook executed\n");
}

static void cmd_about(void) {
    console_printf("ULOS - Universal Layered Operating System\n");
    console_printf("Preemptive multitasking, paging, heap, shell.\n");
}

void shell_run(void) {
    char input[256];
    int pos = 0;

    console_printf("ULOS Shell ready. Type 'help' for commands.\n> ");

    while (1) {
        char c = keyboard_getchar();

        if (c == '\n') {
            input[pos] = '\0';
            console_printf("\n");
            if (pos > 0) {
                char *cmd = input;
                char *args = input;
                while (*args && *args != ' ') args++;
                if (*args) {
                    *args = '\0';
                    args++;
                } else {
                    args = input + pos;
                }

                if (strcmp(cmd, "help") == 0) cmd_help();
                else if (strcmp(cmd, "echo") == 0) cmd_echo(args);
                else if (strcmp(cmd, "clear") == 0) cmd_clear();
                else if (strcmp(cmd, "tasks") == 0) cmd_tasks();
                else if (strcmp(cmd, "bci") == 0) cmd_bci();
                else if (strcmp(cmd, "quantum") == 0) cmd_quantum();
                else if (strcmp(cmd, "about") == 0) cmd_about();
                else console_printf("Unknown command: %s\n", cmd);
            }
            pos = 0;
            console_printf("> ");
        } else if (c == '\b') {
            if (pos > 0) {
                console_printf("\b \b");
                pos--;
            }
        } else {
            if (pos < 255) {
                console_putchar(c);
                input[pos++] = c;
            }
        }
    }
}
