// Chapter 24 example: a variable in an inner block hides one with the
// same name outside it. This compiles without warnings with the usual
// flags. Add -Wshadow to see the problem:
//   gcc -std=c17 -Wall -Wextra -pedantic -Wshadow -o shadowing exercises/24/03-shadowing.c
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o shadowing exercises/24/03-shadowing.c
// Run:     ./shadowing

#include <stdio.h>

int main(void) {
    int score = 72;
    int bonus = 0;

    if (score >= 60) {
        int bonus = 15;
        printf("Bonus inside the if: %d\n", bonus);
    }

    printf("Bonus after the if: %d\n", bonus);
    printf("Final score: %d\n", score + bonus);
    return 0;
}
