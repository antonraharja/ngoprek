// Chapter 37 example: a usage message and the exit status. Without
// names the program prints how to run it, on stderr, and ends with
// EXIT_FAILURE; otherwise it greets each name and ends with
// EXIT_SUCCESS. Check the status with echo $? after each run.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o greet exercises/37/02-greet.c
// Run:     ./greet Ana "Budi Santoso"

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s NAME...\n", argv[0]);
        return EXIT_FAILURE;
    }

    for (int i = 1; i < argc; i++) {
        printf("Hello, %s!\n", argv[i]);
    }
    return EXIT_SUCCESS;
}
