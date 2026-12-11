// Homework 17, challenge: Triangle.
//
// Prompt for three whole side lengths on one line, such as 3 4 5,
// and take them out with one sscanf call.
// - If sscanf did not fill all three, print:
//     Type three whole numbers, such as 3 4 5.
// - Three sides make a triangle only if every side is greater than 0
//   and any two sides together are longer than the third. If not,
//   print:
//     Not a triangle.
// - Otherwise print one of:
//     Equilateral: all three sides are equal.
//     Isosceles: two sides are equal.
//     Scalene: no sides are equal.
// Store the conditions in bool variables with good names.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o triangle exercises/17/homework/05-triangle.c
// Run:     ./triangle

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    // TODO: read the three sides, check them and print the kind of
    // triangle, in place of this placeholder line:
    puts("TODO: replace this line");
    return 0;
}
