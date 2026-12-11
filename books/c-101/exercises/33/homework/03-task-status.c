// Homework 33, problem 3: Names instead of numbers.
//
// The program works, but the status of a task is a bare number, and the
// reader has to remember what 0, 1 and 2 mean. Rewrite it with
// enum status { TODO, DOING, DONE, STATUS_COUNT }, a table of names
// indexed by the enum (const char *const STATUS_NAMES[STATUS_COUNT]),
// and an array of counts indexed by the status, so that no if-chain is
// left. The output stays the same:
//   Write outline    done
//   Draft chapter 1  doing
//   Draw diagrams    to do
//   Check examples   done
//   Send to editor   to do
//   to do: 2
//   doing: 1
//   done: 2
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o task-status exercises/33/homework/03-task-status.c
// Run:     ./task-status

#include <stdio.h>

struct task {
    char title[30];
    int status;                         // 0 = to do, 1 = doing, 2 = done
};

int main(void) {
    struct task tasks[5] = {
        {.title = "Write outline", .status = 2},
        {.title = "Draft chapter 1", .status = 1},
        {.title = "Draw diagrams", .status = 0},
        {.title = "Check examples", .status = 2},
        {.title = "Send to editor", .status = 0},
    };
    size_t todo = 0;
    size_t doing = 0;
    size_t done = 0;

    for (size_t i = 0; i < 5; i++) {
        printf("%-16s ", tasks[i].title);
        if (tasks[i].status == 0) {
            puts("to do");
            todo++;
        } else if (tasks[i].status == 1) {
            puts("doing");
            doing++;
        } else {
            puts("done");
            done++;
        }
    }

    printf("to do: %zu\n", todo);
    printf("doing: %zu\n", doing);
    printf("done: %zu\n", done);
    return 0;
}
