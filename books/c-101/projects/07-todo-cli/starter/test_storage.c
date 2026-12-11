// To-do Tool -- tests for the storage module. Compiled with storage.c,
// read_line.c, task_list.c and check.c instead of main.c; make test builds and runs
// it under AddressSanitizer. The tests write the file test-storage.txt
// in the current folder and remove it at the end.

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "check.h"
#include "storage.h"
#include "task_list.h"

#define TEST_FILE "test-storage.txt"
#define ERROR_SIZE 200

// Writes text to path, replacing the file. Returns false when it fails.
static bool write_file(const char *path, const char *text) {
    FILE *out = fopen(path, "w");
    if (out == NULL) {
        return false;
    }
    fputs(text, out);
    return fclose(out) != EOF;
}

// Returns true when the file at path holds exactly text.
static bool file_holds(const char *path, const char *text) {
    char content[200] = "";
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        return false;
    }
    size_t length = 0;
    int c = fgetc(in);
    while (c != EOF && length + 1 < sizeof content) {
        content[length] = (char) c;
        length++;
        c = fgetc(in);
    }
    content[length] = '\0';
    fclose(in);
    return strcmp(content, text) == 0;
}

// Returns true when there is a task at index, with this text and state.
static bool task_is(const struct task_list *list, size_t index,
                    const char *text, bool done) {
    if (index >= task_list_count(list)) {
        return false;
    }
    const struct task *task = task_list_get(list, index);
    return strcmp(task->text, text) == 0 && task->done == done;
}

static void test_missing_file_is_empty(void) {
    char error[ERROR_SIZE] = "";
    remove(TEST_FILE);
    struct task_list *list = storage_load(TEST_FILE, error, sizeof error);
    CHECK(list != NULL);
    if (list == NULL) {
        return;
    }
    CHECK(task_list_count(list) == 0);
    task_list_free(list);
}

static void test_load(void) {
    char error[ERROR_SIZE] = "";
    CHECK(write_file(TEST_FILE, "todo|buy milk\n"
                                "done|call Arif\r\n"      // Windows line end
                                "\n"                      // empty line: skipped
                                "todo|a|b\n"              // '|' in the text
                                "todo|no newline at the end"));
    struct task_list *list = storage_load(TEST_FILE, error, sizeof error);
    CHECK(list != NULL);
    if (list == NULL) {
        return;
    }
    CHECK(task_list_count(list) == 4);
    CHECK(task_is(list, 0, "buy milk", false));
    CHECK(task_is(list, 1, "call Arif", true));
    CHECK(task_is(list, 2, "a|b", false));
    CHECK(task_is(list, 3, "no newline at the end", false));
    task_list_free(list);
}

// Writes text to the test file and checks that loading it fails with
// the message wanted.
static void check_bad_file(const char *text, const char *wanted) {
    char error[ERROR_SIZE] = "";
    CHECK(write_file(TEST_FILE, text));
    struct task_list *list = storage_load(TEST_FILE, error, sizeof error);
    CHECK(list == NULL);
    CHECK(strcmp(error, wanted) == 0);
    task_list_free(list);
}

static void test_bad_lines(void) {
    check_bad_file("todo|a\nbuy milk\n",
                   TEST_FILE ":2: no '|' between state and text");
    check_bad_file("todo|a\n\ntodo|b\nmaybe|c\n",
                   TEST_FILE ":4: state is not todo or done");
    check_bad_file("Todo|a\n", TEST_FILE ":1: state is not todo or done");
    check_bad_file("done|\n", TEST_FILE ":1: empty task text");
}

static void test_save_and_load_again(void) {
    char error[ERROR_SIZE] = "";
    struct task_list *list = task_list_new();
    CHECK(list != NULL);
    if (list == NULL) {
        return;
    }
    CHECK(task_list_add(list, "buy milk", false));
    CHECK(task_list_add(list, "call Arif", true));
    CHECK(task_list_add(list, "a|b", false));
    CHECK(storage_save(TEST_FILE, list, error, sizeof error));
    CHECK(file_holds(TEST_FILE, "todo|buy milk\ndone|call Arif\ntodo|a|b\n"));
    CHECK(!file_holds(TEST_FILE ".tmp", ""));       // renamed, so gone
    task_list_free(list);

    list = storage_load(TEST_FILE, error, sizeof error);
    CHECK(list != NULL);
    if (list == NULL) {
        return;
    }
    CHECK(task_list_count(list) == 3);
    CHECK(task_is(list, 0, "buy milk", false));
    CHECK(task_is(list, 1, "call Arif", true));
    CHECK(task_is(list, 2, "a|b", false));
    task_list_free(list);
}

static void test_save_empty_list(void) {
    char error[ERROR_SIZE] = "";
    struct task_list *list = task_list_new();
    CHECK(list != NULL);
    if (list == NULL) {
        return;
    }
    CHECK(storage_save(TEST_FILE, list, error, sizeof error));
    CHECK(file_holds(TEST_FILE, ""));
    task_list_free(list);
}

static void test_save_fails(void) {
    char error[ERROR_SIZE] = "";
    struct task_list *list = task_list_new();
    CHECK(list != NULL);
    if (list == NULL) {
        return;
    }
    CHECK(task_list_add(list, "buy milk", false));
    CHECK(!storage_save("no-such-folder/tasks.txt", list, error, sizeof error));
    CHECK(strcmp(error, "no-such-folder/tasks.txt.tmp: No such file or directory") == 0);
    task_list_free(list);
}

int main(void) {
    test_missing_file_is_empty();
    test_load();
    test_bad_lines();
    test_save_and_load_again();
    test_save_empty_list();
    test_save_fails();
    remove(TEST_FILE);
    return check_summary();
}
