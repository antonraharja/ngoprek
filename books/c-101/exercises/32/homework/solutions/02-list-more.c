// Homework 32, problem 2 -- solution.
//
// list_sum and list_contains only read, so they take a const pointer.
// list_remove_at is remove_at from Chapter 23 on the struct: check the
// index first, move every later element one place forward, and make
// the count one smaller. The capacity stays; the block does not shrink.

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

long long list_sum(const struct int_list *list) {
    long long total = 0;
    for (size_t i = 0; i < list->count; i++) {
        total += list->data[i];
    }
    return total;
}

bool list_contains(const struct int_list *list, int value) {
    for (size_t i = 0; i < list->count; i++) {
        if (list->data[i] == value) {
            return true;
        }
    }
    return false;
}

// Removes the element at index. Returns false, and changes nothing,
// when index is not in the list.
bool list_remove_at(struct int_list *list, size_t index) {
    if (index >= list->count) {
        return false;
    }
    for (size_t i = index; i + 1 < list->count; i++) {
        list->data[i] = list->data[i + 1];
    }
    list->count--;
    return true;
}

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

    printf("Sum: %lld\n", list_sum(&list));
    bool has_9 = list_contains(&list, 9);
    bool has_7 = list_contains(&list, 7);
    printf("Contains 9: %d\n", has_9);
    printf("Contains 7: %d\n", has_7);

    bool removed = list_remove_at(&list, 0);
    printf("Removed index 0: %d\n", removed);
    removed = list_remove_at(&list, 99);
    printf("Removed index 99: %d\n", removed);
    list_print(&list);

    list_free(&list);
    return 0;
}
