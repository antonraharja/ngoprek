// Homework 40, problem 4: Add clean.
// The stack program from Chapter 35, unchanged: it reads whole numbers
// until the end of input and prints them in reverse order. The C code is
// finished; the task is in the Makefile.
// Compile: cd exercises/40/homework/04-add-clean && make
// Run:     printf '1\n2\n3\n' | ./stack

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
