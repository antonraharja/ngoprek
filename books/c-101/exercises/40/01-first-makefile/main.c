// Chapter 40 example: sum from Chapter 39, unchanged, built by the
// Makefile in this folder instead of a typed gcc command. It reads one
// whole number per line from stdin, skips empty lines, and prints the
// sum.
// Compile: cd exercises/40/01-first-makefile && make
// Run:     printf '5\n7\n' | ./sum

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
