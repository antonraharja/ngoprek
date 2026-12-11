// Homework 37, problem 1 -- solution.
//
// The usage check comes first, so the loop only runs with at least one
// number. Each argument is converted before it is added; the first one
// that is not a whole number stops the program with a message naming
// it. The total is a long long, so many large ints do not overflow it.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// Converts text to an int in result. Returns false, and leaves result
// unchanged, when text is not a whole number with nothing after it.
bool parse_int(const char *text, int *result) {
    int value = 0;
    char extra = '\0';
    if (sscanf(text, "%d %c", &value, &extra) != 1) {
        return false;
    }
    *result = value;
    return true;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s NUMBER...\n", argv[0]);
        return EXIT_FAILURE;
    }

    long long total = 0;
    for (int i = 1; i < argc; i++) {
        int number = 0;
        if (!parse_int(argv[i], &number)) {
            fprintf(stderr, "sum: not a whole number: %s\n", argv[i]);
            return EXIT_FAILURE;
        }
        total += number;
    }
    printf("%lld\n", total);
    return EXIT_SUCCESS;
}
