// Chapter 16 example: comparing strings with strcmp, never with ==.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o password exercises/16/06-compare-strings.c
// Run:     ./password

#include <stdio.h>
#include <string.h>

int main(void) {
    char answer[50] = "";

    printf("Password: ");
    fgets(answer, sizeof answer, stdin);
    answer[strcspn(answer, "\n")] = '\0';

    if (strcmp(answer, "swordfish") == 0) {
        puts("Welcome in.");
    } else {
        puts("Wrong password.");
    }
    return 0;
}
