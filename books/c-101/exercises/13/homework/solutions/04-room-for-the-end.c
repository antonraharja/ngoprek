// Homework 13, problem 4 -- solution.
//
// "Jakarta" is 7 characters plus the '\0', so it needs 8 chars;
// "JKT" needs 4.

#include <stdio.h>

int main(void) {
    char city[8] = "Jakarta";
    char code[4] = "JKT";

    printf("%s (%s)\n", city, code);
    return 0;
}
