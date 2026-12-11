// Chapter 23 example: search an array, returning the index or -1.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o search exercises/23/01-search.c
// Run:     ./search

#include <stdbool.h>
#include <stdio.h>

int find_index(const int values[], size_t count, int target) {
    for (size_t i = 0; i < count; i++) {
        if (values[i] == target) {
            return (int) i;         // first match: stop here
        }
    }
    return -1;                      // no element matched
}

bool contains(const int values[], size_t count, int target) {
    return find_index(values, count, target) != -1;
}

int main(void) {
    int tickets[6] = {104, 233, 87, 410, 233, 56};
    size_t count = sizeof(tickets) / sizeof(tickets[0]);
    int wanted[3] = {233, 999, 56};

    for (size_t i = 0; i < 3; i++) {
        int index = find_index(tickets, count, wanted[i]);
        if (index != -1) {
            printf("%d is at index %d\n", wanted[i], index);
        } else {
            printf("%d is not in the list\n", wanted[i]);
        }
    }

    bool has_87 = contains(tickets, count, 87);
    printf("Contains 87: %d\n", has_87);
    return 0;
}
