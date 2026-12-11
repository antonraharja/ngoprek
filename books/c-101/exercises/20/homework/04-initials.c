// Homework 20, problem 4: Initials.
//
// Read a full name. Build a string of its initials in upper case,
// one character at a time, and print:
//   Initials: KAT
// for the name "keiko ana tanaka". A letter is an initial when it is
// the first character of the line or comes right after a space.
// The initials array holds 9 letters plus the '\0'; stop adding when
// it is full.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o initials exercises/20/homework/04-initials.c
// Run:     ./initials

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char name[50] = "";

    printf("Full name: ");
    fgets(name, sizeof name, stdin);
    name[strcspn(name, "\n")] = '\0';

    // TODO: declare char initials[10] = "" and a size_t length counter,
    // loop over name, append each initial to initials by index, then
    // print it in place of this placeholder line:
    puts("TODO: replace this line");
    return 0;
}
