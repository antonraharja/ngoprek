// Homework 26, problem 2: Sort three.
//
// Write a function
//   void sort_three(int *a, int *b, int *c)
// that puts the caller's three variables in order, so that afterwards
// a <= b <= c. Use the swap function below. The program prints:
//   3 1 2 -> 1 2 3
//   9 8 7 -> 7 8 9
//   5 5 1 -> 1 5 5
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o sort-three exercises/26/homework/02-sort-three.c
// Run:     ./sort-three

#include <stdio.h>

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// TODO: write sort_three here.

void show(int x, int y, int z) {
    printf("%d %d %d -> ", x, y, z);
    // TODO: call sort_three on x, y and z.
    printf("%d %d %d\n", x, y, z);
}

int main(void) {
    show(3, 1, 2);
    show(9, 8, 7);
    show(5, 5, 1);
    return 0;
}
