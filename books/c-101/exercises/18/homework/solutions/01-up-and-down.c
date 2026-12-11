// Homework 18, problem 1 -- solution.
//
// The for loop starts at 2 and adds 2 each round; i <= 20 keeps the
// 20. The while loop needs its counter declared before the loop and
// changed at the end of the body, or it never stops.

#include <stdio.h>

int main(void) {
    for (int i = 2; i <= 20; i += 2) {
        printf("%d ", i);
    }
    printf("\n");

    int n = 20;
    while (n >= 2) {
        printf("%d ", n);
        n -= 2;
    }
    printf("\n");
    return 0;
}
