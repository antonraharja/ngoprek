// Chapter 23 example: a list with a fixed capacity and a count of used
// slots. Inserting shifts elements right, removing shifts them left.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o insert-remove exercises/23/04-insert-remove.c
// Run:     ./insert-remove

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

// Returns the new count. A full list or a position past the end is left
// unchanged, and the old count is returned.
size_t insert_at(int values[], size_t count, size_t capacity, size_t pos, int value) {
    if (count == capacity || pos > count) {
        return count;
    }
    for (size_t i = count; i > pos; i--) {
        values[i] = values[i - 1];
    }
    values[pos] = value;
    return count + 1;
}

// Returns the new count. A position that is not in use changes nothing.
size_t remove_at(int values[], size_t count, size_t pos) {
    if (pos >= count) {
        return count;
    }
    for (size_t i = pos; i + 1 < count; i++) {
        values[i] = values[i + 1];
    }
    return count - 1;
}

int main(void) {
    int list[5] = {0};
    const size_t CAPACITY = sizeof(list) / sizeof(list[0]);
    size_t count = 0;

    count = insert_at(list, count, CAPACITY, count, 30);    // add at the end
    count = insert_at(list, count, CAPACITY, count, 50);
    print_list(list, count);

    count = insert_at(list, count, CAPACITY, 0, 10);        // add at the front
    count = insert_at(list, count, CAPACITY, 2, 40);        // add in the middle
    print_list(list, count);

    count = remove_at(list, count, 1);                      // remove 30
    print_list(list, count);

    count = insert_at(list, count, CAPACITY, count, 60);
    count = insert_at(list, count, CAPACITY, count, 70);
    count = insert_at(list, count, CAPACITY, count, 80);    // full: ignored
    print_list(list, count);
    return 0;
}
