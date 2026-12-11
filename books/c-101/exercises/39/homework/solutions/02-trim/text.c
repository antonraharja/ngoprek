// Homework 39, problem 2 -- solution.
//
// end is now one past the last character that stays, so it can be 0,
// and the loop checks end > start before looking at s[end - 1]. For ""
// and "   " the old code started at strlen(s) - 1, which for an empty
// string is not -1 but the largest size_t, and read far outside s.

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
