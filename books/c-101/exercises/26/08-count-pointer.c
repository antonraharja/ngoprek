// Chapter 26 example: insert_at and remove_at from Chapter 23, with a
// pointer to the count. The functions update the caller's count
// themselves and return whether they did anything.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o count-pointer exercises/26/08-count-pointer.c
// Run:     ./count-pointer

#include <stdbool.h>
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

bool insert_at(int values[], size_t *count, size_t capacity, size_t pos, int value) {
    if (*count == capacity || pos > *count) {
        return false;
    }
    for (size_t i = *count; i > pos; i--) {
        values[i] = values[i - 1];
    }
    values[pos] = value;
    (*count)++;
    return true;
}

bool remove_at(int values[], size_t *count, size_t pos) {
    if (pos >= *count) {
        return false;
    }
    for (size_t i = pos; i + 1 < *count; i++) {
        values[i] = values[i + 1];
    }
    (*count)--;
    return true;
}

int main(void) {
    int list[5] = {0};
    const size_t CAPACITY = sizeof(list) / sizeof(list[0]);
    size_t count = 0;

    insert_at(list, &count, CAPACITY, count, 30);
    insert_at(list, &count, CAPACITY, count, 50);
    insert_at(list, &count, CAPACITY, 0, 10);
    print_list(list, count);

    remove_at(list, &count, 1);
    print_list(list, count);

    for (int value = 60; value <= 100; value += 10) {
        if (!insert_at(list, &count, CAPACITY, count, value)) {
            printf("No room for %d\n", value);
        }
    }
    print_list(list, count);

    if (!remove_at(list, &count, 7)) {
        puts("Nothing at position 7");
    }
    return 0;
}
