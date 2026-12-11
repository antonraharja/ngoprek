// Chapter 13 example: toupper, tolower, isalpha and isdigit from <ctype.h>.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o ctype exercises/13/02-ctype.c
// Run:     .\ctype.exe

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>

int main(void) {
    printf("%c %c\n", toupper('k'), tolower('K'));
    printf("%c %c\n", toupper('7'), toupper('!'));  // not letters: unchanged

    // isalpha and isdigit give 0 for "no" and some other number for
    // "yes". Storing the result in a bool turns that into 1 or 0.
    bool k_is_letter = isalpha('k');
    bool seven_is_letter = isalpha('7');
    bool seven_is_digit = isdigit('7');
    bool k_is_digit = isdigit('k');

    printf("isalpha('k'): %d\n", k_is_letter);
    printf("isalpha('7'): %d\n", seven_is_letter);
    printf("isdigit('7'): %d\n", seven_is_digit);
    printf("isdigit('k'): %d\n", k_is_digit);
    return 0;
}
