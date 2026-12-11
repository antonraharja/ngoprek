// Homework 15, problem 1 -- solution.
//
// fgets reads the whole line, spaces included, and keeps the newline
// at the end. strcspn finds where the newline is, and writing '\0'
// there ends the string one character earlier.

#include <stdio.h>
#include <string.h>

int main(void) {
    char name[50] = "";

    printf("Full name: ");
    fgets(name, sizeof name, stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("Hello, %s!\n", name);
    return 0;
}
