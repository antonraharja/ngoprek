// To-do Tool -- the task list module's header. A task list is a growable
// array of tasks in the order they were added. struct task_list is
// defined in task_list.c; struct task is defined here, so callers can
// read a task's members. Tasks have no stored number: task number N is
// the task at index N - 1, so the numbers after a removed task move up.

#ifndef TASK_LIST_H
#define TASK_LIST_H

#include <stdbool.h>
#include <stddef.h>

// One task. The list owns every task and its text: callers only read
// tasks, through the const pointers the functions return.
struct task {
    bool done;
    char *text;
};

struct task_list;

// Returns true when text can be the text of a task: it is not empty and
// holds no line break ('\n' or '\r'), which would break the file format.
bool task_text_is_valid(const char *text);

// Returns a new, empty list, or NULL when there is not enough memory.
// The caller must free it with task_list_free.
struct task_list *task_list_new(void);

// Frees the list, its tasks and their texts. Accepts NULL.
void task_list_free(struct task_list *list);

// Adds a task with a copy of text at the end. Returns false, and changes
// nothing, when there is not enough memory. text must be valid
// (task_text_is_valid).
bool task_list_add(struct task_list *list, const char *text, bool done);

// Returns the number of tasks.
size_t task_list_count(const struct task_list *list);

// Returns task number index, counting from 0; index must be below
// task_list_count. Valid until the next call that changes or frees the
// list.
const struct task *task_list_get(const struct task_list *list, size_t index);

// Marks the task at index as done. Marking a done task again changes
// nothing. Returns false when there is no task at index.
bool task_list_mark_done(struct task_list *list, size_t index);

// Removes the task at index and frees it. The other tasks keep their
// order. Returns false when there is no task at index.
bool task_list_remove_at(struct task_list *list, size_t index);

// Removes every done task, keeping the order of the others. Returns how
// many were removed.
size_t task_list_clear_done(struct task_list *list);

#endif
