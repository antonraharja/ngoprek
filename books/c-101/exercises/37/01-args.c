// Chapter 37 example: the command-line arguments. argc counts them,
// including the program's own name; argv[0] is that name, argv[1] to
// argv[argc - 1] are the words typed after it, and argv[argc] is NULL.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o args exercises/37/01-args.c
// Run:     ./args hello "two words" 42

#include <stdio.h>

int main(int argc, char *argv[]) {
    printf("argc = %d\n", argc);
    for (int i = 0; i < argc; i++) {
        printf("argv[%d] = \"%s\"\n", i, argv[i]);
    }
    if (argv[argc] == NULL) {
        printf("argv[%d] = NULL\n", argc);
    }
    return 0;
}
