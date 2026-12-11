// Homework 27, challenge: Sort words.
//
// The words below are a 2D char array: one word per row. Sort them
// twice with qsort:
//   1. alphabetically, with compare_alphabetical
//   2. by length, shortest first; words of the same length stay in
//      alphabetical order, with compare_by_length
// qsort moves whole rows, so the element size is sizeof(words[0]). Each
// const void pointer the comparison function receives points to the
// start of a row, which is a string. The program prints:
//   Alphabetical: apple fig kiwi lemon mango pear plum
//   By length: fig kiwi pear plum apple lemon mango
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o sort-words exercises/27/homework/05-sort-words.c
// Run:     ./sort-words

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_words(const char label[], char words[][12], size_t count) {
    printf("%s:", label);
    for (size_t i = 0; i < count; i++) {
        printf(" %s", words[i]);
    }
    printf("\n");
}

// TODO: write compare_alphabetical and compare_by_length here.

int main(void) {
    char words[7][12] = {"plum", "apple", "fig", "mango", "kiwi", "lemon", "pear"};
    size_t count = sizeof(words) / sizeof(words[0]);

    // TODO: sort alphabetically and print, then sort by length and print.
    print_words("Unsorted", words, count);
    return 0;
}
