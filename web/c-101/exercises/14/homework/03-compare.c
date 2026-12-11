// Homework 14, problem 3.
// Before running anything, write in a comment whether each strcmp
// below gives a negative number, zero or a positive number:
//   strcmp(cat, cat2)
//   strcmp(bat, cat)
//   strcmp(dog, cat)
// Then print the three results, one line each, like:
//   cat vs cat: 0
// and compare them with your predictions.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o cmp exercises/14/homework/03-compare.c
// Run:     .\cmp.exe

#include <stdio.h>
#include <string.h>

int main(void) {
    char cat[] = "cat";
    char cat2[] = "cat";
    char bat[] = "bat";
    char dog[] = "dog";

    // TODO: write the code here, in place of this placeholder line:
    printf("TODO: %s %s %s %s\n", cat, cat2, bat, dog);
    return 0;
}
