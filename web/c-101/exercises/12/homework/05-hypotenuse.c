// Homework 12, challenge. The hypotenuse.
// a and b are the two short sides of a right triangle. The long side
// c is the square root of a*a + b*b. Print, exactly:
//   a = 5, b = 7
//   c = 8.60
//   c rounded = 9
// The last line must be an int: round the value, then cast it.
// You need #include <math.h>, and -lm in the compile command.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o hypotenuse exercises/12/homework/05-hypotenuse.c -lm
// Run:     .\hypotenuse.exe

#include <stdio.h>

int main(void) {
    int a = 5;
    int b = 7;

    printf("a = %d, b = %d\n", a, b);

    // TODO: write the rest here, in place of this placeholder line:
    puts("TODO: replace this line");
    return 0;
}
