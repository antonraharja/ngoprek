// Homework 16, problem 1 -- solution.
//
// sscanf returns how many values it filled. Anything other than 1
// means the line held no number at the start. For a negative odd
// number, n % 2 is -1, not 1, so the test asks whether it is 0.

#include <stdio.h>

int main(void) {
    char line[50] = "";
    int n = 0;

    printf("Whole number: ");
    fgets(line, sizeof line, stdin);

    if (sscanf(line, "%d", &n) != 1) {
        puts("That is not a whole number.");
    } else if (n % 2 == 0) {
        printf("%d is even.\n", n);
    } else {
        printf("%d is odd.\n", n);
    }
    return 0;
}
