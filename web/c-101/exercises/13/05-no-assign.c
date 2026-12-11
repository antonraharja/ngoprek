// Chapter 13 example: this file does not compile, on purpose.
// Compile it and read the error. Then replace the line marked WRONG
// with three lines that each change one position, so that the
// program compiles with no errors or warnings and prints:
//   Ana
//   Bo
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o noassign exercises/13/05-no-assign.c
// Run:     .\noassign.exe

#include <stdio.h>

int main(void) {
    char name[20] = "Ana";
    puts(name);

    name = "Bo";    // WRONG: a char array cannot be assigned with =
    puts(name);
    return 0;
}
