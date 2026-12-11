// Chapter 15 example: read a whole line with fgets and remove the newline.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-line exercises/15/04-read-line.c
// Run:     .\read-line.exe

#include <stdio.h>
#include <string.h>

int main(void) {
    char name[50] = "";

    printf("Full name: ");
    fgets(name, sizeof name, stdin);
    printf("Raw:   [%s]\n", name);

    name[strcspn(name, "\n")] = '\0';
    printf("Clean: [%s]\n", name);

    printf("Hello, %s!\n", name);
    return 0;
}
