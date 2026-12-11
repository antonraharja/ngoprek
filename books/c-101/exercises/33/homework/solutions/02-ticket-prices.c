// Homework 33, problem 2 -- solution.
//
// With the two default labels gone, GCC printed one warning per switch:
// enumeration value 'STUDENT' not handled in switch. Adding the STUDENT
// case to both fixes the output and the warnings. The returns after the
// switches stay: they are reached only by a value that is not a ticket.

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
    case STUDENT:
        return "student";
    }
    return "unknown";
}

int ticket_price(enum ticket t) {
    switch (t) {
    case CHILD:
        return 15000;
    case ADULT:
        return 25000;
    case SENIOR:
        return 20000;
    case STUDENT:
        return 18000;
    }
    return 0;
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
