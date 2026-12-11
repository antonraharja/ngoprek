// Homework 27, problem 4 -- solution.
//
// find_first returns a pointer into the caller's array, which lives on
// after the function returns. NULL means "no such element", so the
// caller checks for it before using *. The index is the distance from
// the start of the array: found - scores.

#include <stdio.h>

void print_list(const int *values, size_t count) {
    printf("[");
    for (size_t i = 0; i < count; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("%d", values[i]);
    }
    printf("]\n");
}

int *find_first(int *values, size_t count, int target) {
    for (int *p = values; p < values + count; p++) {
        if (*p == target) {
            return p;
        }
    }
    return NULL;
}

int main(void) {
    int scores[6] = {70, 82, 64, 64, 58, 64};
    size_t count = sizeof(scores) / sizeof(scores[0]);

    int *found = find_first(scores, count, 64);
    if (found != NULL) {
        printf("64 found at index %td\n", found - scores);
        *found = 0;
    }

    found = find_first(scores, count, 100);
    if (found == NULL) {
        puts("100 not found");
    }

    print_list(scores, count);
    return 0;
}
