// Chapter 17 example: the truth table of &&, || and !.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o truth exercises/17/01-truth-table.c
// Run:     ./truth

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    bool t = true;
    bool f = false;

    puts("a  b  a&&b  a||b  !a");
    printf("%d  %d  %d     %d     %d\n", t, t, t && t, t || t, !t);
    printf("%d  %d  %d     %d     %d\n", t, f, t && f, t || f, !t);
    printf("%d  %d  %d     %d     %d\n", f, t, f && t, f || t, !f);
    printf("%d  %d  %d     %d     %d\n", f, f, f && f, f || f, !f);
    return 0;
}
