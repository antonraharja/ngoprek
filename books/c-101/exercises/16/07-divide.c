// Chapter 16 example: check what sscanf found, and check before dividing.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o divide exercises/16/07-divide.c
// Run:     ./divide

#include <stdio.h>

int main(void) {
    char line[50] = "";
    int total = 0;
    int people = 0;

    printf("Coins and people: ");
    fgets(line, sizeof line, stdin);

    if (sscanf(line, "%d %d", &total, &people) != 2) {
        puts("Please type two whole numbers, such as 17 5.");
    } else if (people == 0) {
        puts("Nobody to share with.");
    } else {
        printf("Each gets %d, %d left over.\n", total / people, total % people);
    }
    return 0;
}
