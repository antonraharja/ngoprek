// Homework 11, problem 2 -- solution.
//
// Whole numbers are int, a decimal is double, one letter is char,
// true/false is bool (from stdbool.h). SEATS never changes, so it is
// const and written in capitals.

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    int students = 32;
    double height = 1.65;
    char row = 'C';
    bool locked = true;
    const int SEATS = 40;

    printf("Students: %d\n", students);
    printf("Height: %.2f\n", height);
    printf("Row: %c\n", row);
    printf("Locked: %d\n", locked);
    printf("Seats: %d\n", SEATS);
    return 0;
}
