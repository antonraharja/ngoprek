// Homework 32, problem 2: More list functions.
//
// The int_list of Chapter 32 is below. Add three functions:
//   long long list_sum(const struct int_list *list)
//   bool list_contains(const struct int_list *list, int value)
//   bool list_remove_at(struct int_list *list, size_t index)
//       (removes the element at index and moves the later ones one
//       place forward; returns false, and changes nothing, when index
//       is not in the list)
// Use them in main so that it prints:
//   [3, 1, 4, 1, 5, 9, 2, 6] (8 used, capacity 8)
//   Sum: 31
//   Contains 9: 1
//   Contains 7: 0
//   Removed index 0: 1
//   Removed index 99: 0
//   [1, 4, 1, 5, 9, 2, 6] (7 used, capacity 8)
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o list-more exercises/32/homework/02-list-more.c
// Run:     ./list-more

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

// TODO: write list_sum, list_contains and list_remove_at here.

int main(void) {
    const int DIGITS[8] = {3, 1, 4, 1, 5, 9, 2, 6};
    struct int_list list;
    list_init(&list);
    for (size_t i = 0; i < 8; i++) {
        if (!list_append(&list, DIGITS[i])) {
            puts("Not enough memory.");
            list_free(&list);
            return 1;
        }
    }
    list_print(&list);

    // TODO: the sum, the two searches, the two removals, and the list.

    list_free(&list);
    return 0;
}
