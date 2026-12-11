// Homework 33, problem 2: The missing ticket.
//
// STUDENT was added to the enum later, and the program prints "unknown"
// and Rp0 for it. It compiles without a warning, because both switches
// have a default. Delete the two default labels (and their returns),
// compile, and read the warnings. Then add what is missing. The fixed
// program prints:
//   adult    Rp25000
//   child    Rp15000
//   student  Rp18000
//   adult    Rp25000
//   senior   Rp20000
//   student  Rp18000
//   Total:   Rp121000
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o ticket-prices exercises/33/homework/02-ticket-prices.c
// Run:     ./ticket-prices

#include <stdio.h>

enum ticket { CHILD, ADULT, SENIOR, STUDENT };

const char *ticket_name(enum ticket t) {
    switch (t) {
    case CHILD:
        return "child";
    case ADULT:
        return "adult";
    case SENIOR:
        return "senior";
    default:
        return "unknown";
    }
}

int ticket_price(enum ticket t) {
    switch (t) {
    case CHILD:
        return 15000;
    case ADULT:
        return 25000;
    case SENIOR:
        return 20000;
    default:
        return 0;
    }
}

int main(void) {
    enum ticket sold[6] = {ADULT, CHILD, STUDENT, ADULT, SENIOR, STUDENT};
    int total = 0;

    for (size_t i = 0; i < 6; i++) {
        printf("%-8s Rp%d\n", ticket_name(sold[i]), ticket_price(sold[i]));
        total += ticket_price(sold[i]);
    }
    printf("Total:   Rp%d\n", total);
    return 0;
}
