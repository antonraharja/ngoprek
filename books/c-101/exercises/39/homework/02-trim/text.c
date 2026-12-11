// Homework 39, problem 2: the text module. It has a bug that the one
// test in test_text.c does not reach.

#include <string.h>

#include "text.h"

void text_trim(char *s) {
    size_t start = 0;
    while (s[start] == ' ') {
        start++;
    }

    size_t end = strlen(s) - 1;         // the last character
    while (s[end] == ' ') {
        end--;
    }

    size_t length = end - start + 1;
    for (size_t i = 0; i < length; i++) {
        s[i] = s[start + i];
    }
    s[length] = '\0';
}
