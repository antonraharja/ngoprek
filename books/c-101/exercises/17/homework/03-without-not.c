// Homework 17, problem 3: Without the outer not.
//
// This program works. Rewrite the two conditions marked REWRITE so
// that neither starts with !( ... ). Use De Morgan's laws: flip each
// comparison and swap && with ||. The output must stay the same for
// every value of hp, has_shield and day. Change the values at the top
// to check, before and after your change.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o without-not exercises/17/homework/03-without-not.c
// Run:     ./without-not

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    int hp = 0;
    bool has_shield = true;
    int day = 3;    // 1 is Monday, 7 is Sunday

    if (!(hp > 0 && has_shield)) {     // REWRITE
        puts("Vulnerable.");
    } else {
        puts("Protected.");
    }

    if (!(day == 6 || day == 7)) {     // REWRITE
        puts("Working day.");
    } else {
        puts("Weekend.");
    }
    return 0;
}
