// To-do Tool -- the storage module. Loading reads the file line by line
// with read_line and stops at the first line that is not a task. Saving
// writes a temporary file and renames it over the old one.

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "read_line.h"
#include "storage.h"
#include "task_list.h"

// Splits a line of the file into its state and text. The '|' in line is
// replaced by '\0', and *text points into line, after it. Returns NULL
// when the line is a task, or a description of what is wrong with it.
static const char *parse_record(char *line, bool *done, char **text) {
    char *bar = strchr(line, '|');
    if (bar == NULL) {
        return "no '|' between state and text";
    }
    *bar = '\0';
    if (strcmp(line, "todo") == 0) {
        *done = false;
    } else if (strcmp(line, "done") == 0) {
        *done = true;
    } else {
        return "state is not todo or done";
    }
    *text = bar + 1;
    if ((*text)[0] == '\0') {
        return "empty task text";
    }
    return NULL;
}

struct task_list *storage_load(const char *path, char *error, size_t error_size) {
    bool ok = false;
    struct task_list *list = NULL;
    FILE *in = NULL;
    char *line = NULL;
    int line_number = 0;

    list = task_list_new();
    if (list == NULL) {
        snprintf(error, error_size, "%s: not enough memory", path);
        goto cleanup;
    }
    in = fopen(path, "r");
    if (in == NULL) {
        if (errno == ENOENT) {
            ok = true;                  // no file yet: an empty list
        } else {
            snprintf(error, error_size, "%s: %s", path, strerror(errno));
        }
        goto cleanup;
    }

    while (true) {
        enum read_result result = read_line(in, &line);
        if (result == READ_END) {
            break;
        }
        if (result == READ_NO_MEMORY) {
            snprintf(error, error_size, "%s: not enough memory", path);
            goto cleanup;
        }
        line_number++;
        if (line[0] != '\0') {
            bool done = false;
            char *text = NULL;
            const char *problem = parse_record(line, &done, &text);
            if (problem != NULL) {
                snprintf(error, error_size, "%s:%d: %s", path, line_number, problem);
                goto cleanup;
            }
            if (!task_list_add(list, text, done)) {
                snprintf(error, error_size, "%s: not enough memory", path);
                goto cleanup;
            }
        }
        free(line);
        line = NULL;
    }
    if (ferror(in)) {                   // read_line stopped on an error
        snprintf(error, error_size, "%s: %s", path, strerror(errno));
        goto cleanup;
    }
    ok = true;

cleanup:
    free(line);
    if (in != NULL) {
        fclose(in);
    }
    if (!ok) {
        task_list_free(list);
        return NULL;
    }
    return list;
}

bool storage_save(const char *path, const struct task_list *list,
                  char *error, size_t error_size) {
    bool ok = false;
    FILE *out = NULL;
    int closed = 0;
    size_t size = strlen(path) + sizeof ".tmp";
    char *temp_path = malloc(size);
    if (temp_path == NULL) {
        snprintf(error, error_size, "%s: not enough memory", path);
        goto cleanup;
    }
    snprintf(temp_path, size, "%s.tmp", path);

    out = fopen(temp_path, "w");
    if (out == NULL) {
        snprintf(error, error_size, "%s: %s", temp_path, strerror(errno));
        goto cleanup;
    }
    for (size_t i = 0; i < task_list_count(list); i++) {
        const struct task *task = task_list_get(list, i);
        const char *state = "todo";
        if (task->done) {
            state = "done";
        }
        if (fprintf(out, "%s|%s\n", state, task->text) < 0) {
            snprintf(error, error_size, "%s: %s", temp_path, strerror(errno));
            goto cleanup;
        }
    }
    closed = fclose(out);
    out = NULL;                         // closed, even when fclose failed
    if (closed == EOF) {
        snprintf(error, error_size, "%s: %s", temp_path, strerror(errno));
        goto cleanup;
    }
    if (rename(temp_path, path) != 0) {
        snprintf(error, error_size, "%s: %s", path, strerror(errno));
        goto cleanup;
    }
    ok = true;

cleanup:
    if (out != NULL) {
        fclose(out);
    }
    if (!ok && temp_path != NULL) {
        remove(temp_path);              // the old file stays as it was
    }
    free(temp_path);
    return ok;
}
