// Chapter 15 example: read one word with scanf and a width.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-word exercises/15/02-read-word.c
// Run:     .\read-word.exe

#include <stdio.h>

int main(void) {
    char name[20] = "";

    printf("What is your name? ");
    scanf("%19s", name);

    printf("Hello, %s!\n", name);
    return 0;
}
