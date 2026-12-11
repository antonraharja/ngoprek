// Homework 25, problem 2: Write the header. This file is finished;
// write the prototypes in textstats.h.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o textstats exercises/25/homework/02-write-the-header/main.c exercises/25/homework/02-write-the-header/textstats.c
// Run:     ./textstats

#include <stdio.h>

#include "textstats.h"

int main(void) {
    const char TEXT[] = "Was it a rat I saw";

    printf("vowels: %d\n", count_vowels(TEXT));
    printf("words: %d\n", count_words(TEXT));
    bool palindrome = is_palindrome(TEXT);
    printf("palindrome: %d\n", palindrome);
    return 0;
}
