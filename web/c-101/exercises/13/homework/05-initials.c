// Homework 13, challenge.
// first holds "keiko" and last holds "tanaka". Upper-case the first
// letter of each, then fill the array initials with the two first
// letters so that it holds the string "KT". Print exactly:
//   Keiko Tanaka (KT)
// Change the names to "bo" and "lee" and run again: the line must
// follow them.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o initials exercises/13/homework/05-initials.c
// Run:     .\initials.exe

#include <ctype.h>
#include <stdio.h>

int main(void) {
    char first[20] = "keiko";
    char last[20] = "tanaka";
    char initials[3] = "";

    // TODO: write the code here, in place of this placeholder line:
    printf("TODO: %s %s [%s]\n", first, last, initials);
    return 0;
}
