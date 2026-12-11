// Chapter 40 example: sum from Chapter 39, unchanged. The Makefile in
// this folder builds it and its tests; make test runs test-parse and
// run-tests.sh.
// Compile: cd exercises/40/03-tests && make
// Run:     ./sum < tests/simple-input.txt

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
