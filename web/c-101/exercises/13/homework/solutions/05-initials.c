// Homework 13, challenge -- solution.
//
// Each name's first letter is at position 0. After upper-casing,
// those two letters go into initials[0] and initials[1], and
// initials[2] gets the '\0' that ends the string.

#include <ctype.h>
#include <stdio.h>

int main(void) {
    char first[20] = "keiko";
    char last[20] = "tanaka";
    char initials[3];

    first[0] = toupper(first[0]);
    last[0] = toupper(last[0]);

    initials[0] = first[0];
    initials[1] = last[0];
    initials[2] = '\0';

    printf("%s %s (%s)\n", first, last, initials);
    return 0;
}
