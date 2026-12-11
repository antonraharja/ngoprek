// To-do Tool -- the task list module. The tasks are a growable array of
// structs (Chapter 32), in the order they were added. Each task owns a
// copy of its text.

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "task_list.h"

struct task_list {
    struct task *tasks;     // owned by the list
    size_t count;
    size_t capacity;
};

bool task_text_is_valid(const char *text) {
    return text[0] != '\0' && strchr(text, '\n') == NULL
           && strchr(text, '\r') == NULL;
}

// Returns a new copy of text, or NULL. The caller must free it.
static char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;
    char *copy = malloc(size);
    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
}

struct task_list *task_list_new(void) {
    struct task_list *list = malloc(sizeof *list);
    if (list == NULL) {
        return NULL;
    }
    list->tasks = NULL;
    list->count = 0;
    list->capacity = 0;
    return list;
}

void task_list_free(struct task_list *list) {
    if (list == NULL) {
        return;
    }
    for (size_t i = 0; i < list->count; i++) {
        free(list->tasks[i].text);
    }
    free(list->tasks);
    free(list);
}

// Makes room for one more task: 4 at first, then twice as many.
// Returns false, and changes nothing, when there is not enough memory.
static bool grow(struct task_list *list) {
    size_t new_capacity = 4;
    if (list->capacity > 0) {
        new_capacity = list->capacity * 2;
    }
    struct task *bigger = realloc(list->tasks, new_capacity * sizeof *bigger);
    if (bigger == NULL) {
        return false;
    }
    list->tasks = bigger;
    list->capacity = new_capacity;
    return true;
}

bool task_list_add(struct task_list *list, const char *text, bool done) {
    if (list->count == list->capacity) {
        if (!grow(list)) {
            return false;
        }
    }
    char *copy = copy_string(text);
    if (copy == NULL) {
        return false;
    }
    list->tasks[list->count].done = done;
    list->tasks[list->count].text = copy;
    list->count++;
    return true;
}

size_t task_list_count(const struct task_list *list) {
    return list->count;
}

const struct task *task_list_get(const struct task_list *list, size_t index) {
    return &list->tasks[index];
}

bool task_list_mark_done(struct task_list *list, size_t index) {
    if (index >= list->count) {
        return false;
    }
    list->tasks[index].done = true;
    return true;
}

bool task_list_remove_at(struct task_list *list, size_t index) {
    if (index >= list->count) {
        return false;
    }
    free(list->tasks[index].text);
    for (size_t i = index; i + 1 < list->count; i++) {
        list->tasks[i] = list->tasks[i + 1];
    }
    list->count--;
    return true;
}

size_t task_list_clear_done(struct task_list *list) {
    size_t kept = 0;
    for (size_t i = 0; i < list->count; i++) {
        if (list->tasks[i].done) {
            free(list->tasks[i].text);
        } else {
            list->tasks[kept] = list->tasks[i];
            kept++;
        }
    }
    size_t removed = list->count - kept;
    list->count = kept;
    return removed;
}
