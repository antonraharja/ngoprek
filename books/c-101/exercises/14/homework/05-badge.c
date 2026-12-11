// Homework 14, challenge.
// Build a badge code in the array badge from first and number: the
// first three letters of the name in upper case, a dash, and the
// number padded with zeros to three digits. Use one snprintf call.
// Then print exactly:
//   KEI-042 (7 characters)
// Change first to "amara" and number to 7 and run again: the line
// must read AMA-007.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o badge exercises/14/homework/05-badge.c
// Run:     .\badge.exe

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char first[] = "keiko";
    int number = 42;
    char badge[16] = "";

    // TODO: write the code here, in place of this placeholder line:
    printf("TODO: %s %d [%s]\n", first, number, badge);
    return 0;
}
