#include "shell.h"
#include "console.h"
#include "keyboard.h"
#include "scheduler.h"
#include "bci.h"
#include "quantum.h"

static int my_stricmp(const char *a, const char *b) {
    while (*a && *b) {
        char ca = *a;
        char cb = *b;
        if (ca >= 'A' && ca <= 'Z') ca += 32;
        if (cb >= 'A' && cb <= 'Z') cb += 32;
        if (ca != cb) return (unsigned char)ca - (unsigned char)cb;
        a++;
        b++;
    }
    return (unsigned char)*a - (unsigned char)*b;
}

static void cmd_help(void) {
    console_printf("Commands: help, echo, clear, tasks, bci, quantum, about\n");
}

static void cmd_echo(char *args) {
    console_printf("%s\n", args);
}

static void cmd_clear(void) {
    console_init();
}

static void cmd_tasks(void) {
    console_printf("Tasks: count=%d current=%d\n", task_count, current_task);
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
    console_printf("Cooperative multitasking, polling keyboard, heap.\n");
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

                if (my_stricmp(cmd, "help") == 0) cmd_help();
                else if (my_stricmp(cmd, "echo") == 0) cmd_echo(args);
                else if (my_stricmp(cmd, "clear") == 0) cmd_clear();
                else if (my_stricmp(cmd, "tasks") == 0) cmd_tasks();
                else if (my_stricmp(cmd, "bci") == 0) cmd_bci();
                else if (my_stricmp(cmd, "quantum") == 0) cmd_quantum();
                else if (my_stricmp(cmd, "about") == 0) cmd_about();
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
