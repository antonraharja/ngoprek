// Homework 32, problem 4 -- solution.
//
// struct string_list is int_list with char * elements: one element is
// sizeof *list->items, the size of a pointer. string_list_append stores
// a copy of the text, so the list owns every string in it and the
// fgets buffer can be reused. string_list_free frees the strings, then
// the array of their addresses. qsort sorts the pointers, as in
// Chapter 28.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct string_list {
    char **items;
    size_t count;
    size_t capacity;
};

// Returns a new copy of text, or NULL. The caller must free it.
char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;
    char *copy = malloc(size);
    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
}

void string_list_init(struct string_list *list) {
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}

// Adds a copy of text at the end. Returns false, and changes nothing,
// when there is not enough memory.
bool string_list_append(struct string_list *list, const char *text) {
    if (list->count == list->capacity) {
        size_t new_capacity = 4;
        if (list->capacity > 0) {
            new_capacity = list->capacity * 2;
        }
        char **bigger = realloc(list->items, new_capacity * sizeof *bigger);
        if (bigger == NULL) {
            return false;
        }
        list->items = bigger;
        list->capacity = new_capacity;
    }
    char *copy = copy_string(text);
    if (copy == NULL) {
        return false;
    }
    list->items[list->count] = copy;
    list->count++;
    return true;
}

// Frees every string, then the array, and makes the list empty again.
void string_list_free(struct string_list *list) {
    for (size_t i = 0; i < list->count; i++) {
        free(list->items[i]);
    }
    free(list->items);
    string_list_init(list);
}

int compare_strings(const void *a, const void *b) {
    const char *const *left = a;
    const char *const *right = b;
    return strcmp(*left, *right);
}

int main(void) {
    struct string_list names;
    string_list_init(&names);
    char line[50] = "";

    while (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        if (line[0] == '\0') {
            continue;
        }
        if (!string_list_append(&names, line)) {
            puts("Not enough memory.");
            break;
        }
    }

    qsort(names.items, names.count, sizeof(names.items[0]), compare_strings);
    for (size_t i = 0; i < names.count; i++) {
        printf("%zu. %s\n", i + 1, names.items[i]);
    }
    printf("%zu names, capacity %zu\n", names.count, names.capacity);

    string_list_free(&names);
    return 0;
}
