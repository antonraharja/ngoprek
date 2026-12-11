// Homework 35, problem 1 -- solution.
//
// Every opening bracket is pushed. A closing bracket must match the most
// recent opening bracket that is still open, which is the top of the
// stack: pop it and compare. An empty stack at a closing bracket means
// there was no opening one; a stack that is not empty at the end of the
// line means a bracket was never closed, and the top is the last one
// opened. main.c uses only the functions in stack.h.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o brackets exercises/35/homework/solutions/01-brackets/main.c exercises/35/homework/solutions/01-brackets/stack.c
// Run:     ./brackets
// End the input with Ctrl+D on a new line.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "stack.h"

// Returns the opening bracket that belongs to closer, or '\0' when
// closer is not a closing bracket.
static char opener_for(char closer) {
    switch (closer) {
    case ')':
        return '(';
    case ']':
        return '[';
    case '}':
        return '{';
    default:
        break;
    }
    return '\0';
}

// Checks the brackets of line and prints the result. Returns false only
// when there is not enough memory.
static bool check_line(const char *line) {
    struct stack *open = stack_new();
    if (open == NULL) {
        return false;
    }

    for (size_t i = 0; line[i] != '\0'; i++) {
        char c = line[i];
        if (c == '(' || c == '[' || c == '{') {
            if (!stack_push(open, c)) {
                stack_free(open);
                return false;
            }
        } else if (opener_for(c) != '\0') {
            int top = 0;
            if (!stack_pop(open, &top)) {
                printf("%s: '%c' at column %zu has no opening bracket\n", line, c, i + 1);
                stack_free(open);
                return true;
            }
            if (top != opener_for(c)) {
                printf("%s: '%c' at column %zu does not match '%c'\n", line, c, i + 1, top);
                stack_free(open);
                return true;
            }
        }
    }

    int last = 0;
    if (stack_peek(open, &last)) {
        printf("%s: '%c' is not closed\n", line, last);
    } else {
        printf("%s: balanced\n", line);
    }
    stack_free(open);
    return true;
}

int main(void) {
    char line[50] = "";

    while (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        if (!check_line(line)) {
            puts("Not enough memory.");
            return 1;
        }
    }
    return 0;
}
