// Homework 18, problem 2 -- solution.
//
// The loop started at 0 and stopped before 10, so it printed 7 x 0 to
// 7 x 9: ten lines, but the wrong ten. Starting at 1 and keeping 10
// with <= gives 7 x 1 to 7 x 10.

#include <stdio.h>

int main(void) {
    for (int i = 1; i <= 10; i++) {
        printf("7 x %d = %d\n", i, 7 * i);
    }
    return 0;
}
