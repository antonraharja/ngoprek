// Chapter 26 example: a pointer variable holds an address. * reads and
// changes the variable it points to.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o first-pointer exercises/26/02-first-pointer.c
// Run:     ./first-pointer

#include <stdio.h>

int main(void) {
    int score = 90;
    int *p = &score;            // p holds the address of score

    printf("score:    %d\n", score);
    printf("&score:   %p\n", (void *) &score);
    printf("p:        %p\n", (void *) p);
    printf("*p:       %d\n", *p);

    *p = 75;                    // changes score, through p
    printf("score is now %d\n", score);

    *p += 10;
    printf("score is now %d\n", score);

    int bonus = 5;
    p = &bonus;                 // p now points to another variable
    *p = 20;
    printf("score %d, bonus %d\n", score, bonus);
    return 0;
}
