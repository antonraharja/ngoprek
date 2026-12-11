// Homework 14, problem 2.
// A name tag has room for 7 letters. Copy long_name into tag with
// snprintf, keep its result in an int, and print exactly:
//   Christo
//   wanted 11, kept 7
// using the result of snprintf and strlen for the two numbers.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o nametag exercises/14/homework/02-name-tag.c
// Run:     .\nametag.exe

#include <stdio.h>
#include <string.h>

int main(void) {
    char long_name[] = "Christopher";
    char tag[8] = "";

    // TODO: write the code here, in place of this placeholder line:
    printf("TODO: %s [%s]\n", long_name, tag);
    return 0;
}
