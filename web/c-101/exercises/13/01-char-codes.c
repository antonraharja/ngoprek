// Chapter 13 example: a char is a small number.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o codes exercises/13/01-char-codes.c
// Run:     .\codes.exe

#include <stdio.h>

int main(void) {
    char letter = 'A';
    char digit = '7';

    printf("%c is %d\n", letter, letter);           // one value, two views
    printf("%c is %d\n", letter + 1, letter + 1);   // the next code
    printf("%c is %d\n", 'a', 'a');                 // lower case is 32 higher
    printf("%c is %d\n", digit, digit);             // the character 7 is 55
    printf("value of '7': %d\n", digit - '0');      // 55 - 48 = 7
    printf("tab %d, newline %d, end of string %d\n", '\t', '\n', '\0');
    return 0;
}
