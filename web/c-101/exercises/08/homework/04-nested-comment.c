// Homework 08, problem 4: this file does not compile.
// Someone switched off the middle lines with a /* */ block, but one of
// those lines already had a /* */ comment of its own.
// Fix it so the file compiles without warnings and prints only:
//   first
//   last
// Keep the middle lines in the file, switched off.

#include <stdio.h>

int main(void) {
    printf("first\n");
    /*
    printf("middle 1\n"); /* old greeting */
    printf("middle 2\n");
    */
    printf("last\n");
    return 0;
}
