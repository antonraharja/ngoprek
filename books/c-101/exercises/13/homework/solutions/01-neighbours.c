// Homework 13, problem 1 -- solution.
//
// A char is a number, so letter - 1 and letter + 1 are the codes of
// the letters before and after it. %c shows a code as a character,
// %d as a number.

#include <stdio.h>

int main(void) {
    char letter = 'G';

    printf("%c %c %c\n", letter - 1, letter, letter + 1);
    printf("%c is %d\n", letter, letter);
    return 0;
}
