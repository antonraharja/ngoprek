// Homework 12, problem 4 -- solution.
//
// srand runs once, at the start. Each die gets its own rand() call,
// so the two rolls are independent. rand() % 6 gives 0 to 5; + 1
// makes it 1 to 6.

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    srand(time(NULL));

    int die1 = rand() % 6 + 1;
    int die2 = rand() % 6 + 1;

    printf("Die 1: %d\n", die1);
    printf("Die 2: %d\n", die2);
    printf("Total: %d\n", die1 + die2);
    return 0;
}
