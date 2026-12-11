// Homework 39, problem 3: the int_list module. This file is finished.

#include <stdbool.h>
#include <stdlib.h>

#include "int_list.h"

void list_init(struct int_list *list) {
    list->data = NULL;
    list->count = 0;
    list->capacity = 0;
}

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

bool list_get(const struct int_list *list, size_t index, int *value) {
    if (index >= list->count) {
        return false;
    }
    *value = list->data[index];
    return true;
}

void list_free(struct int_list *list) {
    free(list->data);
    list_init(list);
}
