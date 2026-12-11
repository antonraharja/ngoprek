// Chapter 14 example: comparing strings with strcmp.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o compare exercises/14/04-compare.c
// Run:     .\compare.exe

#include <stdio.h>
#include <string.h>

int main(void) {
    char ana[] = "Ana";
    char bo[] = "Bo";
    char also_ana[] = "Ana";

    printf("Ana vs Ana: %d\n", strcmp(ana, also_ana));   // 0: equal
    printf("Ana vs Bo:  %d\n", strcmp(ana, bo));         // negative: Ana first
    printf("Bo vs Ana:  %d\n", strcmp(bo, ana));         // positive: Bo after
    return 0;
}
