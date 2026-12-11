// Homework 33, problem 3 -- solution.
//
// The numbers 0, 1 and 2 become TODO, DOING and DONE. STATUS_COUNT,
// the last enumerator, sizes both the table of names and the array of
// counts, and the counting loop uses a status as an index, so the
// if-chains are gone. A fourth status needs one enumerator and one name.

#include <stdio.h>

enum status { TODO, DOING, DONE, STATUS_COUNT };

static const char *const STATUS_NAMES[STATUS_COUNT] = {
    [TODO] = "to do",
    [DOING] = "doing",
    [DONE] = "done",
};

struct task {
    char title[30];
    enum status status;
};

int main(void) {
    struct task tasks[5] = {
        {.title = "Write outline", .status = DONE},
        {.title = "Draft chapter 1", .status = DOING},
        {.title = "Draw diagrams", .status = TODO},
        {.title = "Check examples", .status = DONE},
        {.title = "Send to editor", .status = TODO},
    };
    size_t counts[STATUS_COUNT] = {0};

    for (size_t i = 0; i < 5; i++) {
        printf("%-16s %s\n", tasks[i].title, STATUS_NAMES[tasks[i].status]);
        counts[tasks[i].status]++;
    }

    for (enum status s = TODO; s < STATUS_COUNT; s++) {
        printf("%s: %zu\n", STATUS_NAMES[s], counts[s]);
    }
    return 0;
}
