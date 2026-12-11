// To-do Tool -- the task list module (starter).
//
// The tasks are a growable array of structs (Chapter 32), in the order
// they were added. Each task owns a copy of its text. The struct,
// task_list_new, task_list_free, task_list_count and task_list_get are
// finished. Write the five functions marked TODO, as described in
// task_list.h and on the project page (project-07-todo-cli.html).

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "task_list.h"

struct task_list {
    struct task *tasks;     // owned by the list
    size_t count;
    size_t capacity;
};

// TODO: return true when text is not empty and holds neither '\n' nor
// '\r' (strchr, Chapter 28).
bool task_text_is_valid(const char *text) {
    (void) text;
    return false;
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

// TODO: grow the array when it is full, with a static helper grow
// written above this function: 4 tasks at first, then twice as many,
// realloc into bigger (the grow of the Inventory project). Copy the text
// with copy_string (Chapter 29; write it above too), fill the next task
// and count it. Return false, and change nothing, on any failure.
bool task_list_add(struct task_list *list, const char *text, bool done) {
    (void) list;
    (void) text;
    (void) done;
    return false;
}

size_t task_list_count(const struct task_list *list) {
    return list->count;
}

const struct task *task_list_get(const struct task_list *list, size_t index) {
    return &list->tasks[index];
}

// TODO: return false for an index that is not below count; otherwise
// set the task's done to true.
bool task_list_mark_done(struct task_list *list, size_t index) {
    (void) list;
    (void) index;
    return false;
}

// TODO: return false for an index that is not below count. Free the
// task's text, move every task after it one place down (Chapter 23),
// and count one task less.
bool task_list_remove_at(struct task_list *list, size_t index) {
    (void) list;
    (void) index;
    return false;
}

// TODO: one pass over the tasks with two indexes: i reads every task,
// kept says where the next task that stays goes. Free the text of each
// done task; copy every other task to tasks[kept]. Then count is kept.
// Return how many were removed.
size_t task_list_clear_done(struct task_list *list) {
    (void) list;
    return 0;
}
