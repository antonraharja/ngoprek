// Homework 22, challenge: Letter counts.
//
// Read one line and count how often each letter from a to z appears,
// ignoring case, in an array of 26 counters. Then print one line for
// each letter that appears at least once, in alphabetical order. For
// "Keiko Tanaka":
//   a: 3
//   e: 1
//   i: 1
//   k: 3
//   n: 1
//   o: 1
//   t: 1
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o letter-counts exercises/22/homework/05-letter-counts.c
// Run:     ./letter-counts

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char line[50] = "";

    printf("Text: ");
    fgets(line, sizeof line, stdin);
    line[strcspn(line, "\n")] = '\0';

    // TODO: an array of 26 counters, one loop over line to fill it, and
    // one loop over the counters to print them, in place of this line:
    printf("TODO: %s\n", line);
    return 0;
}
