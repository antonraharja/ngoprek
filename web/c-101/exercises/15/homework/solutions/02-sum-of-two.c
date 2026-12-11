// Homework 15, problem 2 -- solution.
//
// One line buffer is enough: each number is converted with atoi
// before the next fgets overwrites the buffer. atoi stops at the
// newline, so it does not need to be removed first.

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";

    printf("First number:  ");
    fgets(line, sizeof line, stdin);
    int a = atoi(line);

    printf("Second number: ");
    fgets(line, sizeof line, stdin);
    int b = atoi(line);

    printf("%d + %d = %d\n", a, b, a + b);
    return 0;
}
