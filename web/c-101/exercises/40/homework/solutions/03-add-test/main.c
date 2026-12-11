// Homework 40, problem 3 -- solution: main.c, unchanged.
// Compile: cd exercises/40/homework/solutions/03-add-test && make
// Run:     printf '  two words  \n' | ./trim

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "text.h"

int main(void) {
    char line[100] = "";
    while (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        text_trim(line);
        printf("[%s]\n", line);
    }
    return EXIT_SUCCESS;
}
