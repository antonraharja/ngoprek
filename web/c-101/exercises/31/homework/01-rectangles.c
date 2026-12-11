// Homework 31, problem 1: Rectangles.
//
// struct rectangle is defined below. Write these functions, each taking
// the rectangle by value:
//   int area(struct rectangle r)
//   int perimeter(struct rectangle r)
//   struct rectangle scaled(struct rectangle r, int factor)
//       (both sides multiplied by factor)
//   bool same_size(struct rectangle a, struct rectangle b)
//   void print_rectangle(struct rectangle r)
// Then make main print:
//   3 x 4: area 12, perimeter 14
//   6 x 8: area 48, perimeter 28
//   small and big same size: 0
//   big and other same size: 1
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o rectangles exercises/31/homework/01-rectangles.c
// Run:     ./rectangles

#include <stdbool.h>
#include <stdio.h>

struct rectangle {
    int width;
    int height;
};

// TODO: write the five functions here.

int main(void) {
    struct rectangle small = {.width = 3, .height = 4};
    struct rectangle other = {.width = 6, .height = 8};

    // TODO: make big, a scaled copy of small with factor 2, print small
    // and big, and compare the sizes.
    printf("TODO: %d x %d and %d x %d\n", small.width, small.height, other.width, other.height);
    return 0;
}
