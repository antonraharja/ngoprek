// Homework 35, challenge -- solution: test_tally.c, unchanged.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-tally exercises/35/homework/solutions/04-tally/test_tally.c exercises/35/homework/solutions/04-tally/tally.c
// Run:     ./test-tally

#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "tally.h"

static void test_new_tally_is_empty(void) {
    struct tally *t = tally_new();
    assert(t != NULL);
    assert(tally_size(t) == 0);
    assert(tally_total(t) == 0);
    assert(tally_get(t, "Ana") == 0);
    tally_free(t);
}

static void test_counts(void) {
    struct tally *t = tally_new();
    assert(t != NULL);
    assert(tally_add(t, "Ana"));
    assert(tally_add(t, "Budi"));
    assert(tally_add(t, "Ana"));
    assert(tally_get(t, "Ana") == 2);
    assert(tally_get(t, "Budi") == 1);
    assert(tally_get(t, "ana") == 0);       // keys are compared exactly
    assert(tally_size(t) == 2);
    assert(tally_total(t) == 3);
    tally_free(t);
}

static void test_keys_in_first_seen_order(void) {
    struct tally *t = tally_new();
    assert(t != NULL);
    assert(tally_add(t, "Keiko"));
    assert(tally_add(t, "Ana"));
    assert(tally_add(t, "Keiko"));
    assert(strcmp(tally_key(t, 0), "Keiko") == 0);
    assert(strcmp(tally_key(t, 1), "Ana") == 0);
    tally_free(t);
}

static void test_keeps_a_copy(void) {
    struct tally *t = tally_new();
    assert(t != NULL);
    char name[10] = "Mei";
    assert(tally_add(t, name));
    snprintf(name, sizeof name, "%s", "Rina");  // the caller reuses its buffer
    assert(tally_get(t, "Mei") == 1);
    assert(tally_get(t, "Rina") == 0);
    tally_free(t);
}

static void test_many_keys(void) {
    struct tally *t = tally_new();
    assert(t != NULL);
    char key[10] = "";
    for (int i = 0; i < 100; i++) {
        snprintf(key, sizeof key, "key%d", i);
        assert(tally_add(t, key));
        assert(tally_add(t, key));
    }
    assert(tally_size(t) == 100);
    assert(tally_total(t) == 200);
    assert(tally_get(t, "key57") == 2);
    tally_free(t);
}

int main(void) {
    test_new_tally_is_empty();
    test_counts();
    test_keys_in_first_seen_order();
    test_keeps_a_copy();
    test_many_keys();
    tally_free(NULL);
    puts("All tally tests passed.");
    return 0;
}
