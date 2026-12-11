// Homework 26, challenge: A stack of numbers.
//
// A stack keeps values in an array: push adds a value at the end, pop
// takes the last value off again. Write
//   bool push(int values[], size_t *count, size_t capacity, int value)
//   bool pop(int values[], size_t *count, int *value)
// push returns false when the stack is full; pop returns false when it
// is empty, and otherwise stores the value it took off in *value. Both
// update the caller's count through the pointer.
//
// Then read commands until a blank line or the end of input:
//   push N   push N, or print "Stack is full."
//   pop      print "Popped N", or "Stack is empty."
//   show     print the stack, as print_stack does
// Anything else prints "Unknown command."
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o stack exercises/26/homework/05-stack.c
// Run:     ./stack

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

void print_stack(const int values[], size_t count) {
    printf("Stack:");
    for (size_t i = 0; i < count; i++) {
        printf(" %d", values[i]);
    }
    printf(" (%zu)\n", count);
}

// TODO: write push and pop here.

int main(void) {
    int stack[4] = {0};
    const size_t CAPACITY = sizeof(stack) / sizeof(stack[0]);
    size_t count = 0;
    char line[50] = "";

    printf("A stack of up to %zu numbers.\n", CAPACITY);
    while (true) {
        printf("> ");
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            break;
        }
        line[strcspn(line, "\n")] = '\0';
        if (line[0] == '\0') {
            break;
        }

        // TODO: handle push N, pop and show.
        puts("Unknown command.");
    }

    print_stack(stack, count);
    return 0;
}
