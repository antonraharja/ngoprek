// To-do Tool -- the command-line tool (finished).
//
// todo keeps a list of tasks in a text file: todo.txt in the current
// folder, or the file named with -f. Each run does one command, and
// saves the list when the command changed it. Only list and --help
// print anything when they work; problems go to stderr as
// "todo: what failed: reason", and the exit status is EXIT_FAILURE.
// main.c reads the arguments and prints; the list and the file are the
// work of task_list.c and storage.c.
//
// Build:   make
// Run:     ./todo add "buy milk"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parse.h"
#include "storage.h"
#include "task_list.h"

#define ERROR_SIZE 300

static void print_usage(FILE *out, const char *program) {
    fprintf(out, "usage: %s [-f FILE] COMMAND [ARGUMENT]\n", program);
}

static void print_help(const char *program) {
    print_usage(stdout, program);
    printf("Keeps a to-do list in a text file.\n");
    printf("Commands:\n");
    printf("  add TEXT     add a task; put TEXT in quotes\n");
    printf("  list         show every task with its number\n");
    printf("  done N       mark task N as done\n");
    printf("  remove N     remove task N; the tasks after it move up\n");
    printf("  clear-done   remove every done task\n");
    printf("Options:\n");
    printf("  -f FILE      the task file (default: todo.txt in the current folder)\n");
    printf("  --help       show this help\n");
}

static void print_list(const struct task_list *list) {
    for (size_t i = 0; i < task_list_count(list); i++) {
        const struct task *task = task_list_get(list, i);
        char mark = ' ';
        if (task->done) {
            mark = 'x';
        }
        printf("%3zu [%c] %s\n", i + 1, mark, task->text);
    }
}

// Turns the task number in text into an index into list. Returns false
// after printing a message when text is not the number of a task.
static bool task_index(const struct task_list *list, const char *text, size_t *index) {
    int number = 0;
    if (!parse_int(text, &number)) {
        fprintf(stderr, "todo: %s: not a task number\n", text);
        return false;
    }
    if (number < 1 || (size_t) number > task_list_count(list)) {
        fprintf(stderr, "todo: task %d: no such task\n", number);
        return false;
    }
    *index = (size_t) number - 1;
    return true;
}

// Checks that command got arg_count arguments, and prints a message and
// the usage line when it did not. what says what the arguments are.
static bool check_arguments(const char *program, const char *command,
                            int arg_count, int wanted, const char *what) {
    if (arg_count == wanted) {
        return true;
    }
    fprintf(stderr, "todo: %s: %s\n", command, what);
    print_usage(stderr, program);
    return false;
}

// Runs one command on list, with the arguments in args. Sets *changed to
// true when the list must be saved. Returns false after printing a
// message when the command fails.
static bool run_command(struct task_list *list, const char *program,
                        const char *command, char *args[], int arg_count,
                        bool *changed) {
    size_t index = 0;

    if (strcmp(command, "add") == 0) {
        if (!check_arguments(program, command, arg_count, 1,
                             "needs one argument, the text in quotes")) {
            return false;
        }
        if (!task_text_is_valid(args[0])) {
            fprintf(stderr, "todo: add: the text is empty or has a line break\n");
            return false;
        }
        if (!task_list_add(list, args[0], false)) {
            fprintf(stderr, "todo: add: not enough memory\n");
            return false;
        }
        *changed = true;
    } else if (strcmp(command, "list") == 0) {
        if (!check_arguments(program, command, arg_count, 0, "takes no arguments")) {
            return false;
        }
        print_list(list);
    } else if (strcmp(command, "done") == 0) {
        if (!check_arguments(program, command, arg_count, 1, "needs one task number")
            || !task_index(list, args[0], &index)) {
            return false;
        }
        task_list_mark_done(list, index);
        *changed = true;
    } else if (strcmp(command, "remove") == 0) {
        if (!check_arguments(program, command, arg_count, 1, "needs one task number")
            || !task_index(list, args[0], &index)) {
            return false;
        }
        task_list_remove_at(list, index);
        *changed = true;
    } else if (strcmp(command, "clear-done") == 0) {
        if (!check_arguments(program, command, arg_count, 0, "takes no arguments")) {
            return false;
        }
        if (task_list_clear_done(list) > 0) {
            *changed = true;
        }
    } else {
        fprintf(stderr, "todo: %s: unknown command\n", command);
        print_usage(stderr, program);
        return false;
    }
    return true;
}

int main(int argc, char *argv[]) {
    const char *path = "todo.txt";

    int i = 1;
    while (i < argc && argv[i][0] == '-') {
        if (strcmp(argv[i], "--help") == 0) {
            print_help(argv[0]);
            return EXIT_SUCCESS;
        } else if (strcmp(argv[i], "-f") == 0) {
            if (i + 1 == argc) {
                fprintf(stderr, "todo: -f needs a file name\n");
                return EXIT_FAILURE;
            }
            path = argv[i + 1];
            i += 2;
        } else {
            fprintf(stderr, "todo: %s: unknown option\n", argv[i]);
            print_usage(stderr, argv[0]);
            return EXIT_FAILURE;
        }
    }
    if (i == argc) {
        print_usage(stderr, argv[0]);
        return EXIT_FAILURE;
    }

    char error[ERROR_SIZE] = "";
    struct task_list *list = storage_load(path, error, sizeof error);
    if (list == NULL) {
        fprintf(stderr, "todo: %s\n", error);
        return EXIT_FAILURE;
    }

    bool changed = false;
    bool ok = run_command(list, argv[0], argv[i], &argv[i + 1], argc - i - 1, &changed);
    if (ok && changed && !storage_save(path, list, error, sizeof error)) {
        fprintf(stderr, "todo: %s\n", error);
        ok = false;
    }

    task_list_free(list);
    if (!ok) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
