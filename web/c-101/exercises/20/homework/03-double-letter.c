// Homework 20, problem 3: Double letter.
//
// Read one word. Find the first place where the same character
// appears twice in a row, and print:
//   Double 'o' at position 1
// or, if there is none:
//   No double letter.
// Use a found flag and stop the loop with break.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o double-letter exercises/20/homework/03-double-letter.c
// Run:     ./double-letter

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char word[50] = "";

    printf("Word: ");
    fgets(word, sizeof word, stdin);
    word[strcspn(word, "\n")] = '\0';

    // TODO: search word for the first character that equals the one
    // after it, then print the result in place of this placeholder line:
    puts("TODO: replace this line");
    return 0;
}
