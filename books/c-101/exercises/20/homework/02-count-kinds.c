// Homework 20, problem 2: Count kinds of characters.
//
// Read one line of text. Count its letters, digits and spaces, and
// print one line:
//   <l> letters, <d> digits, <s> spaces
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o count-kinds exercises/20/homework/02-count-kinds.c
// Run:     ./count-kinds

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char line[50] = "";

    printf("Text: ");
    fgets(line, sizeof line, stdin);
    line[strcspn(line, "\n")] = '\0';

    // TODO: three counters, one loop over the characters of line, then
    // print the counts in place of this placeholder line:
    puts("TODO: replace this line");
    return 0;
}
