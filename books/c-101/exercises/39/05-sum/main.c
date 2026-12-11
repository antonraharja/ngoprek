// Chapter 39 example: sum, the program that run-tests.sh tests from the
// outside. It reads one whole number per line from stdin, skips empty
// lines, and prints the sum. A line that is not a whole number stops it
// with a message on stderr and exit status 1.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o sum exercises/39/05-sum/main.c exercises/39/05-sum/parse.c
// Run:     ./sum < exercises/39/05-sum/tests/simple-input.txt

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parse.h"

int main(void) {
    char line[50] = "";
    int line_number = 0;
    long long sum = 0;

    while (fgets(line, sizeof line, stdin) != NULL) {
        line_number++;
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') {
            continue;
        }
        int number = 0;
        if (!parse_int(line, &number)) {
            fprintf(stderr, "sum: line %d: not a whole number: [%s]\n", line_number, line);
            return EXIT_FAILURE;
        }
        sum += number;
    }

    printf("%lld\n", sum);
    return EXIT_SUCCESS;
}
