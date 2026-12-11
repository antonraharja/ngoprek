// To-do Tool -- the storage module (starter).
//
// Loading reads the file line by line with read_line and stops at the
// first line that is not a task. Saving writes a temporary file and
// renames it over the old one. Write the two functions marked TODO, as
// described in storage.h and on the project page
// (project-07-todo-cli.html).

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "read_line.h"
#include "storage.h"
#include "task_list.h"

// TODO: write a static helper above this function,
//   static const char *parse_record(char *line, bool *done, char **text)
// that finds the '|' with strchr, checks the state before it ("todo" or
// "done") and the text after it, and returns NULL or the problem.
// Then: make an empty list; open path (a missing file, errno ENOENT, is
// an empty list); read every line with read_line; skip empty lines; add
// each task; stop at the first bad line with "path:line: problem" in
// error. Check ferror at the end. Free what was made on every way out:
// goto cleanup, as in Chapter 38.
struct task_list *storage_load(const char *path, char *error, size_t error_size) {
    snprintf(error, error_size, "%s: TODO: storage_load is not written yet", path);
    return NULL;
}

// TODO: build the name path + ".tmp" in a block from malloc, write each
// task as "todo|text" or "done|text" to that file, check every fprintf
// and the fclose, then rename the temporary file to path. On any failure
// write the message into error, remove the temporary file, and return
// false. Free the name on every way out.
bool storage_save(const char *path, const struct task_list *list,
                  char *error, size_t error_size) {
    (void) list;
    snprintf(error, error_size, "%s: TODO: storage_save is not written yet", path);
    return false;
}
