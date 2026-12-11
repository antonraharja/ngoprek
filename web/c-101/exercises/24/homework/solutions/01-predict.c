// Homework 24, problem 1 -- solution.
//
// The program is unchanged; the prediction with the reason for each
// line:
//   A: 2   the inner n, declared in the if block, hides main's n
//   B: 1   the inner n is gone after the block; main's n was never
//          changed
//   C: 11  add_ten works on a copy of n and returns 1 + 10
//   D: 1   the copy changed, main's n did not
//   E: 4   last is static: it keeps counting over the three calls in
//          the loop, and the fourth call returns 4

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
