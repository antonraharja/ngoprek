// Homework 40, problem 5 -- solution: main.c, unchanged.
// Compile: cd exercises/40/homework/solutions/05-auto-deps && make
// Run:     printf '3 4 + 2 *\n' | ./rpn

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rpn.h"

int main(void) {
    char line[100] = "";
    int line_number = 0;
    bool all_ok = true;

    while (fgets(line, sizeof line, stdin) != NULL) {
        line_number++;
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') {
            continue;
        }
        int value = 0;
        if (rpn_eval(line, &value)) {
            printf("%d\n", value);
        } else {
            fprintf(stderr, "rpn: line %d: cannot evaluate: [%s]\n", line_number, line);
            all_ok = false;
        }
    }

    if (!all_ok) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
