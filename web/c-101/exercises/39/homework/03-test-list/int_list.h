// Homework 39, problem 3: the interface of the int_list module, the
// list of Chapter 32 behind a header. This file is finished.

#ifndef INT_LIST_H
#define INT_LIST_H

#include <stdbool.h>
#include <stddef.h>

struct int_list {
    int *data;
    size_t count;
    size_t capacity;
};

// Makes the list empty. Call once before the first list_append.
void list_init(struct int_list *list);

// Adds value at the end, growing the block when it is full. Returns
// false, and changes nothing, when there is not enough memory.
bool list_append(struct int_list *list, int value);

// Stores the value at index in *value. Returns false, and changes
// nothing, when index is not below the count.
bool list_get(const struct int_list *list, size_t index, int *value);

// Frees the block and makes the list empty again. The list can be used
// again afterwards.
void list_free(struct int_list *list);

#endif
