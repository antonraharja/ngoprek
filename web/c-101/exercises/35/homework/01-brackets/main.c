// Homework 35, problem 1: Brackets.
//
// Use the stack module (stack.h and stack.c, both finished) to check
// whether the brackets ( ) [ ] { } in each input line are balanced. Use
// the stack only through the functions in stack.h.
//
// Read lines until the end of input. For each line, print the line, a
// colon, and one of:
//   balanced
//   '<closer>' at column <n> does not match '<opener>'
//   '<closer>' at column <n> has no opening bracket
//   '<opener>' is not closed
// Columns count from 1. Stop a line at its first problem. When several
// brackets are left open, name the last one opened.
//
//   printf '(a[1] + b) * c\n{[}]\nf(x))\nif (a[i] {\n' | ./brackets
//   (a[1] + b) * c: balanced
//   {[}]: '}' at column 3 does not match '['
//   f(x)): ')' at column 5 has no opening bracket
//   if (a[i] {: '{' is not closed
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o brackets exercises/35/homework/01-brackets/main.c exercises/35/homework/01-brackets/stack.c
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

// TODO: check the brackets of line and print the result as described
// above. Make a stack with stack_new, push each opening bracket (a char
// fits in an int), and for each closing bracket compare it with the
// value you pop. Free the stack before every return. Return false only
// when there is not enough memory.
static bool check_line(const char *line) {
    // Replace this placeholder line:
    printf("%s: TODO (')' belongs to '%c')\n", line, opener_for(')'));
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
