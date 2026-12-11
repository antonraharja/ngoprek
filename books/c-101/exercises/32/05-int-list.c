// Chapter 32 example: the growable list of Chapter 29 as one struct.
// The three variables become three members, and every function takes
// one pointer to the list instead of three separate addresses.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o int-list exercises/32/05-int-list.c
// Run:     ./int-list

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct int_list {
    int *data;
    size_t count;
    size_t capacity;
};

// Makes the list empty. Call once before the first list_append.
void list_init(struct int_list *list) {
    list->data = NULL;
    list->count = 0;
    list->capacity = 0;
}

// Adds value at the end, growing the block when it is full. Returns
// false, and changes nothing, when there is not enough memory.
bool list_append(struct int_list *list, int value) {
    if (list->count == list->capacity) {
        size_t new_capacity = 4;
        if (list->capacity > 0) {
            new_capacity = list->capacity * 2;
        }
        int *bigger = realloc(list->data, new_capacity * sizeof *bigger);
        if (bigger == NULL) {
            return false;
        }
        list->data = bigger;
        list->capacity = new_capacity;
    }
    list->data[list->count] = value;
    list->count++;
    return true;
}

void list_print(const struct int_list *list) {
    printf("[");
    for (size_t i = 0; i < list->count; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("%d", list->data[i]);
    }
    printf("] (%zu used, capacity %zu)\n", list->count, list->capacity);
}

// Frees the block and makes the list empty again.
void list_free(struct int_list *list) {
    free(list->data);
    list_init(list);
}

int main(void) {
    struct int_list squares;
    list_init(&squares);

    list_print(&squares);
    for (int n = 1; n <= 9; n++) {
        if (!list_append(&squares, n * n)) {
            puts("Not enough memory.");
            break;
        }
        if (n == 1 || n == 5 || n == 9) {
            list_print(&squares);
        }
    }

    list_free(&squares);
    list_print(&squares);
    return 0;
}
