// Homework 26, problem 3: Divide with a remainder.
//
// Write a function
//   bool divide(int dividend, int divisor, int *quotient, int *remainder)
// that stores the quotient and the remainder in the caller's variables
// and returns true. When divisor is 0, it returns false and leaves the
// variables alone. Then read two numbers per line until the input ends:
//   Two numbers: 17 5
//   17 / 5 = 3 remainder 2
//   Two numbers: 8 0
//   Cannot divide by zero.
//   Two numbers: hello
//   Please type two whole numbers.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o divide exercises/26/homework/03-divide.c
// Run:     ./divide
// End the input with Ctrl+D on a new line.

#include <stdbool.h>
#include <stdio.h>

// TODO: write divide here.

int main(void) {
    char line[50] = "";
    int dividend = 0;
    int divisor = 0;

    printf("Two numbers: ");
    while (fgets(line, sizeof line, stdin) != NULL) {
        if (sscanf(line, "%d %d", &dividend, &divisor) != 2) {
            puts("Please type two whole numbers.");
        } else {
            // TODO: call divide and print the result or the error.
            puts("TODO: replace this line");
        }
        printf("Two numbers: ");
    }
    printf("\n");
    return 0;
}
