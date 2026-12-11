// Chapter 39 example: a function written test first. The tests in
// test_count_words were written before count_words, from a list of
// cases; then count_words was written until they all passed.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-first exercises/39/06-test-first.c
// Run:     ./test-first

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

static int checks_run = 0;
static int checks_failed = 0;

static void check_record(bool ok, const char *text, const char *file, int line) {
    checks_run++;
    if (!ok) {
        checks_failed++;
        fprintf(stderr, "%s:%d: check failed: %s\n", file, line, text);
    }
}

#define CHECK(cond) check_record((cond), #cond, __FILE__, __LINE__)

// Returns the number of words in text. Words are separated by one or
// more spaces.
size_t count_words(const char *text) {
    size_t count = 0;
    bool in_word = false;
    for (size_t i = 0; text[i] != '\0'; i++) {
        if (text[i] == ' ') {
            in_word = false;
        } else if (!in_word) {
            in_word = true;
            count++;
        }
    }
    return count;
}

static void test_count_words(void) {
    CHECK(count_words("") == 0);                    // empty
    CHECK(count_words("hello") == 1);               // one word
    CHECK(count_words("hello world") == 2);         // two words
    CHECK(count_words("a b c d") == 4);             // one-letter words
    CHECK(count_words("   ") == 0);                 // only spaces
    CHECK(count_words("  hello") == 1);             // spaces before
    CHECK(count_words("hello  ") == 1);             // spaces after
    CHECK(count_words("one   two") == 2);           // several spaces between
}

int main(void) {
    test_count_words();

    if (checks_failed > 0) {
        printf("%d of %d checks failed.\n", checks_failed, checks_run);
        return EXIT_FAILURE;
    }
    printf("All %d checks passed.\n", checks_run);
    return EXIT_SUCCESS;
}
