// Homework 23, problem 2 -- solution.
//
// i reads every element; kept is the number of elements kept so far and
// also the index where the next one goes. kept never passes i, so a
// kept element is never written over before it has been read.

#include <stdio.h>

void print_list(const int values[], size_t count) {
    printf("[");
    for (size_t i = 0; i < count; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("%d", values[i]);
    }
    printf("] (%zu used)\n", count);
}

size_t remove_all(int values[], size_t count, int unwanted) {
    size_t kept = 0;
    for (size_t i = 0; i < count; i++) {
        if (values[i] != unwanted) {
            values[kept] = values[i];
            kept++;
        }
    }
    return kept;
}

int main(void) {
    int list[10] = {3, 0, 5, 0, 0, 8, 1, 0};
    size_t count = 8;

    print_list(list, count);
    count = remove_all(list, count, 0);
    print_list(list, count);
    return 0;
}
