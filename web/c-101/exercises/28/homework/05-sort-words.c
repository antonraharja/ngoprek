// Homework 28, challenge: Sort the words of a line.
//
// Read one line (up to 99 characters). Split it into words in place:
// walk through the line, write '\0' over every space, and store a
// pointer to the start of each word in char *words[20]. Several spaces
// in a row give no empty words. Stop with "Too many words." if a 21st
// word starts. Then sort the pointers with qsort and strcmp, and print
// the words. For "the quick brown fox jumps over the lazy dog":
//   9 words: brown dog fox jumps lazy over quick the the
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o sort-words exercises/28/homework/05-sort-words.c
// Run:     ./sort-words

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// TODO: write a compare function for qsort on an array of char *.

int main(void) {
    char line[100] = "";
    // TODO: add char *words[20] = {NULL};
    size_t count = 0;

    printf("Line: ");
    if (fgets(line, sizeof line, stdin) == NULL) {
        printf("\n");
        return 1;
    }
    line[strcspn(line, "\n")] = '\0';

    // TODO: split line into words, sort them, print them.
    printf("TODO: %zu words\n", count);
    return 0;
}
