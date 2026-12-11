// Chapter 27 example: why sscanf and scanf need & for an int but not
// for a char array. The array name already is an address.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-name exercises/27/05-read-name.c
// Run:     ./read-name

#include <stdio.h>

int main(void) {
    char line[50] = "";
    char name[20] = "";
    int age = 0;

    printf("Name and age: ");
    fgets(line, sizeof line, stdin);

    if (sscanf(line, "%19s %d", name, &age) != 2) {
        puts("Please type a name and a number.");
        return 1;
    }
    printf("%s is %d.\n", name, age);
    return 0;
}
