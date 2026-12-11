// Homework 28, problem 1 -- solution.
//
// end starts at text and moves until it points at the '\0'. The number
// of steps it took is end - text. skip_spaces moves its own copy of the
// pointer and returns it; the caller's pointer does not change.

#include <stdio.h>

size_t text_length(const char *text) {
    const char *end = text;
    while (*end != '\0') {
        end++;
    }
    return end - text;
}

const char *skip_spaces(const char *text) {
    while (*text == ' ') {
        text++;
    }
    return text;
}

int main(void) {
    const char *samples[] = {"hello", "   two words", "    "};

    printf("[%s] length %zu\n", samples[0], text_length(samples[0]));
    for (size_t i = 1; i < 3; i++) {
        printf("[%s] length %zu, without leading spaces: [%s]\n",
               samples[i], text_length(samples[i]), skip_spaces(samples[i]));
    }
    return 0;
}
