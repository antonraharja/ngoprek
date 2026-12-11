// Homework 40, problem 3: the text module, the solution of Homework 39,
// problem 2.

#include <string.h>

#include "text.h"

void text_trim(char *s) {
    size_t start = 0;
    while (s[start] == ' ') {
        start++;
    }

    size_t end = strlen(s);             // one past the last character
    while (end > start && s[end - 1] == ' ') {
        end--;
    }

    size_t length = end - start;
    for (size_t i = 0; i < length; i++) {
        s[i] = s[start + i];
    }
    s[length] = '\0';
}
