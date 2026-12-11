// Chapter 35 example: a program that uses the stack module. It reads
// whole numbers until the end of input and prints them in reverse
// order. main.c knows only stack.h: it holds a pointer to a stack and
// calls the functions, and never reaches inside.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o stack exercises/35/01-stack/main.c exercises/35/01-stack/stack.c
// Run:     ./stack
// End the input with Ctrl+D on a new line.

#include <stdio.h>
#include <string.h>

#include "stack.h"

int main(void) {
    struct stack *numbers = stack_new();
    if (numbers == NULL) {
        puts("Not enough memory.");
        return 1;
    }

    char line[50] = "";
    while (fgets(line, sizeof line, stdin) != NULL) {
        int n = 0;
        if (sscanf(line, "%d", &n) != 1) {
            line[strcspn(line, "\n")] = '\0';
            printf("Skipping '%s'.\n", line);
            continue;
        }
        if (!stack_push(numbers, n)) {
            puts("Not enough memory.");
            stack_free(numbers);
            return 1;
        }
    }

    int top = 0;
    if (stack_peek(numbers, &top)) {
        printf("%zu numbers, the last one was %d.\n", stack_count(numbers), top);
    }

    printf("In reverse:");
    int value = 0;
    while (stack_pop(numbers, &value)) {
        printf(" %d", value);
    }
    printf("\n");

    stack_free(numbers);
    return 0;
}
