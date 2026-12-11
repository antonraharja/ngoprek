// To-do Tool -- the storage module's header. A task file is a text file
// with one task per line: the state, '|', and the text.
//
//     todo|buy milk
//     done|call Arif
//
// The text is everything after the first '|', so it may hold '|' too.
// Lines may end with "\n" or "\r\n"; empty lines are skipped. The
// functions do not print: when they fail, they write a message such as
// "todo.txt:3: state is not todo or done" into error, for the
// caller to print.

#ifndef STORAGE_H
#define STORAGE_H

#include <stdbool.h>
#include <stddef.h>

#include "task_list.h"

// Reads the task file at path into a new list. A file that does not
// exist gives an empty list. Returns NULL, after writing a message into
// error, when the file cannot be read, a line is not a task, or memory
// runs out. The caller must free the list with task_list_free.
struct task_list *storage_load(const char *path, char *error, size_t error_size);

// Writes every task in list to path. The tasks are written to path with
// ".tmp" added first, which is then renamed to path, so a failed save
// leaves the old file as it was. Returns false, after writing a message
// into error, when a step fails.
bool storage_save(const char *path, const struct task_list *list,
                  char *error, size_t error_size);

#endif
