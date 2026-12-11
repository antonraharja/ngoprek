// Homework 24, problem 4 -- solution.
//
// next_ticket keeps the last number in a static local. It starts at 0
// once, when the program starts, and every call adds one and returns
// it. main does not count: the last ticket number is the count.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

int next_ticket(void) {
    static int last = 0;
    last++;
    return last;
}

int main(void) {
    char name[50] = "";
    int tickets = 0;

    while (true) {
        printf("Name: ");
        if (fgets(name, sizeof name, stdin) == NULL) {
            printf("\n");
            break;
        }
        if (name[0] == '\n') {
            break;
        }
        name[strcspn(name, "\n")] = '\0';

        tickets = next_ticket();
        printf("Ticket %d: %s\n", tickets, name);
    }

    printf("%d tickets given out.\n", tickets);
    return 0;
}
