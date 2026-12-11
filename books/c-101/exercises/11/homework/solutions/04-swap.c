// Homework 11, challenge -- solution.
//
// left = right alone would lose the 3. So the 3 is saved in a third
// variable first, then copied into right at the end.

#include <stdio.h>

int main(void) {
    int left = 3;
    int right = 8;

    printf("Before: left = %d, right = %d\n", left, right);

    int temp = left;
    left = right;
    right = temp;

    printf("After:  left = %d, right = %d\n", left, right);
    return 0;
}
