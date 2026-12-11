// Homework 17, problem 3 -- solution.
//
// De Morgan: !(a && b) is !a || !b, and !(a || b) is !a && !b.
// The ! of a comparison is the opposite comparison: !(hp > 0) is
// hp <= 0, and !(day == 6) is day != 6. A bool takes a plain !.

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    int hp = 0;
    bool has_shield = true;
    int day = 3;    // 1 is Monday, 7 is Sunday

    if (hp <= 0 || !has_shield) {
        puts("Vulnerable.");
    } else {
        puts("Protected.");
    }

    if (day != 6 && day != 7) {
        puts("Working day.");
    } else {
        puts("Weekend.");
    }
    return 0;
}
