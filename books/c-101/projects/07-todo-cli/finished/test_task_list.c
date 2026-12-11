// To-do Tool -- tests for the task list module. Compiled with
// task_list.c and check.c instead of main.c; make test builds and runs
// it under AddressSanitizer.

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "check.h"
#include "task_list.h"

// Returns true when there is a task at index, with this text and state.
static bool task_is(const struct task_list *list, size_t index,
                    const char *text, bool done) {
    if (index >= task_list_count(list)) {
        return false;
    }
    const struct task *task = task_list_get(list, index);
    return strcmp(task->text, text) == 0 && task->done == done;
}

static void test_valid_text(void) {
    CHECK(task_text_is_valid("buy milk"));
    CHECK(task_text_is_valid(" "));
    CHECK(task_text_is_valid("a|b"));
    CHECK(!task_text_is_valid(""));
    CHECK(!task_text_is_valid("two\nlines"));
    CHECK(!task_text_is_valid("line end\r"));
}

static void test_new_list_is_empty(void) {
    struct task_list *list = task_list_new();
    CHECK(list != NULL);
    if (list == NULL) {
        return;
    }
    CHECK(task_list_count(list) == 0);
    CHECK(!task_list_mark_done(list, 0));
    CHECK(!task_list_remove_at(list, 0));
    CHECK(task_list_clear_done(list) == 0);
    task_list_free(list);
}

static void test_add_keeps_order_and_copies(void) {
    struct task_list *list = task_list_new();
    CHECK(list != NULL);
    if (list == NULL) {
        return;
    }
    char text[20] = "buy milk";
    CHECK(task_list_add(list, text, false));
    snprintf(text, sizeof text, "%s", "call Arif");  // the list has its own copy
    CHECK(task_list_add(list, text, true));
    CHECK(task_list_count(list) == 2);
    CHECK(task_is(list, 0, "buy milk", false));
    CHECK(task_is(list, 1, "call Arif", true));
    task_list_free(list);
}

static void test_mark_done(void) {
    struct task_list *list = task_list_new();
    CHECK(list != NULL);
    if (list == NULL) {
        return;
    }
    CHECK(task_list_add(list, "a", false));
    CHECK(task_list_add(list, "b", false));
    CHECK(task_list_mark_done(list, 1));
    CHECK(task_is(list, 0, "a", false));
    CHECK(task_is(list, 1, "b", true));
    CHECK(task_list_mark_done(list, 1));            // again: still done
    CHECK(task_is(list, 1, "b", true));
    CHECK(!task_list_mark_done(list, 2));           // no task 2
    CHECK(task_list_count(list) == 2);
    task_list_free(list);
}

static void test_remove(void) {
    struct task_list *list = task_list_new();
    CHECK(list != NULL);
    if (list == NULL) {
        return;
    }
    CHECK(task_list_add(list, "a", false));
    CHECK(task_list_add(list, "b", true));
    CHECK(task_list_add(list, "c", false));
    CHECK(task_list_add(list, "d", false));

    CHECK(task_list_remove_at(list, 1));            // the middle
    CHECK(task_list_count(list) == 3);
    CHECK(task_is(list, 0, "a", false));
    CHECK(task_is(list, 1, "c", false));
    CHECK(task_is(list, 2, "d", false));

    CHECK(task_list_remove_at(list, 2));            // the last
    CHECK(task_list_remove_at(list, 0));            // the first
    CHECK(task_list_count(list) == 1);
    CHECK(task_is(list, 0, "c", false));

    CHECK(!task_list_remove_at(list, 1));           // no such task
    CHECK(task_list_count(list) == 1);
    CHECK(task_list_remove_at(list, 0));            // the only one
    CHECK(task_list_count(list) == 0);
    task_list_free(list);
}

static void test_clear_done(void) {
    struct task_list *list = task_list_new();
    CHECK(list != NULL);
    if (list == NULL) {
        return;
    }
    CHECK(task_list_add(list, "a", true));
    CHECK(task_list_add(list, "b", false));
    CHECK(task_list_add(list, "c", true));
    CHECK(task_list_add(list, "d", true));
    CHECK(task_list_add(list, "e", false));

    CHECK(task_list_clear_done(list) == 3);
    CHECK(task_list_count(list) == 2);
    CHECK(task_is(list, 0, "b", false));
    CHECK(task_is(list, 1, "e", false));
    CHECK(task_list_clear_done(list) == 0);         // nothing done now
    CHECK(task_list_count(list) == 2);

    CHECK(task_list_mark_done(list, 0));
    CHECK(task_list_mark_done(list, 1));
    CHECK(task_list_clear_done(list) == 2);         // all of them
    CHECK(task_list_count(list) == 0);
    task_list_free(list);
}

static void test_many_tasks(void) {
    struct task_list *list = task_list_new();
    CHECK(list != NULL);
    if (list == NULL) {
        return;
    }
    char text[20] = "";
    bool all_added = true;
    for (int i = 0; i < 100; i++) {
        snprintf(text, sizeof text, "task %d", i);
        if (!task_list_add(list, text, false)) {
            all_added = false;
        }
    }
    CHECK(all_added);
    CHECK(task_list_count(list) == 100);
    CHECK(task_is(list, 0, "task 0", false));
    CHECK(task_is(list, 99, "task 99", false));
    task_list_free(list);
}

int main(void) {
    test_valid_text();
    test_new_list_is_empty();
    test_add_keeps_order_and_copies();
    test_mark_done();
    test_remove();
    test_clear_done();
    test_many_tasks();
    task_list_free(NULL);                           // must do nothing
    return check_summary();
}
