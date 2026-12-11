// Homework 24, problem 1: Predict the output.
//
// Do not run this program yet. Read it and write down the five lines
// it prints, A to E, in the comment below. Then compile and run it,
// and for every line you got wrong, find the rule from Chapter 24 that
// explains it.
//
// Your prediction:
//   A:
//   B:
//   C:
//   D:
//   E:
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o predict exercises/24/homework/01-predict.c
// Run:     ./predict

#include <stdio.h>

int add_ten(int n) {
    n += 10;
    return n;
}

int next_number(void) {
    static int last = 0;
    last++;
    return last;
}

int main(void) {
    int n = 1;

    if (n > 0) {
        int n = 2;
        printf("A: %d\n", n);
    }
    printf("B: %d\n", n);

    printf("C: %d\n", add_ten(n));
    printf("D: %d\n", n);

    for (int i = 0; i < 3; i++) {
        next_number();
    }
    printf("E: %d\n", next_number());
    return 0;
}
