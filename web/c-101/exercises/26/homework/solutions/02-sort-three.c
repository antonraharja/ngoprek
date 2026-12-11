// Homework 26, problem 2 -- solution.
//
// Three compare-and-swap steps sort three values: after the first two,
// the largest is in *c; the third puts the smaller two in order. a, b
// and c are already pointers, so they are passed to swap without &.

#include <stdio.h>

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void sort_three(int *a, int *b, int *c) {
    if (*a > *b) {
        swap(a, b);
    }
    if (*b > *c) {
        swap(b, c);
    }
    if (*a > *b) {
        swap(a, b);
    }
}

void show(int x, int y, int z) {
    printf("%d %d %d -> ", x, y, z);
    sort_three(&x, &y, &z);
    printf("%d %d %d\n", x, y, z);
}

int main(void) {
    show(3, 1, 2);
    show(9, 8, 7);
    show(5, 5, 1);
    return 0;
}
