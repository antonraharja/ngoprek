// Homework 40, problem 3: Add a test target.
// trim reads lines from stdin and prints each one without the spaces at
// its start and end, between brackets. The C code is finished; the task
// is in the Makefile.
// Compile: cd exercises/40/homework/03-add-test && make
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
