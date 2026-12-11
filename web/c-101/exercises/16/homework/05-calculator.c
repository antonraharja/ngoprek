// Homework 16, challenge: Calculator.
//
// Prompt for a calculation on one line, such as 12 / 4: a whole
// number, an operator and a whole number. Take the three parts out of
// the line with one sscanf call and the format "%d %c %d".
// - If sscanf did not fill all three, print:
//     Type a number, an operator and a number, such as 12 / 4.
// - Use a switch on the operator for + - * / and %, and print, for
//   example:
//     12 / 4 = 3
// - For / and %, when the second number is 0, print:
//     Cannot divide by zero.
// - For any other operator, print, for example:
//     Unknown operator '^'.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o calc exercises/16/homework/05-calculator.c
// Run:     ./calc

#include <stdio.h>

int main(void) {
    // TODO: read the line, check what sscanf found, then switch on the
    // operator, in place of this placeholder line:
    puts("TODO: replace this line");
    return 0;
}
