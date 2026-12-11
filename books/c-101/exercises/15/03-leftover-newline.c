// Chapter 15 example: the newline that scanf leaves behind.
// This program has a bug on purpose: it never waits for the city.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o leftover exercises/15/03-leftover-newline.c
// Run:     .\leftover.exe

#include <stdio.h>
#include <string.h>

int main(void) {
    int age = 0;
    char city[50] = "";

    printf("Age: ");
    scanf("%d", &age);

    printf("City: ");
    fgets(city, sizeof city, stdin);
    city[strcspn(city, "\n")] = '\0';

    printf("Age %d, city [%s]\n", age, city);
    return 0;
}
