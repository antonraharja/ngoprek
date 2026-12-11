// Chapter 24 example: a static local variable keeps its value between
// calls.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o static-counter exercises/24/06-static-counter.c
// Run:     ./static-counter

#include <stdio.h>

void visit_plain(void) {
    int visits = 0;
    visits++;
    printf("plain:  visit %d\n", visits);
}

void visit_static(void) {
    static int visits = 0;
    visits++;
    printf("static: visit %d\n", visits);
}

int main(void) {
    for (int i = 0; i < 3; i++) {
        visit_plain();
        visit_static();
    }
    return 0;
}
