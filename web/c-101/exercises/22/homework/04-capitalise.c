// Homework 22, problem 4: Capitalise words.
//
// Write a function
//   void capitalise(char text[])
// that changes text in place: the first letter of each word becomes
// upper case and every other letter lower case. A letter starts a word
// when it is the first character or comes right after a space. For
// "keIKo ana TANAKA" the program prints:
//   Keiko Ana Tanaka
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o capitalise exercises/22/homework/04-capitalise.c
// Run:     ./capitalise

#include <ctype.h>
#include <stdio.h>
#include <string.h>

// TODO: write capitalise here.

int main(void) {
    char line[50] = "";

    printf("Name: ");
    fgets(line, sizeof line, stdin);
    line[strcspn(line, "\n")] = '\0';

    // TODO: call capitalise(line) before printing.
    puts(line);
    return 0;
}
