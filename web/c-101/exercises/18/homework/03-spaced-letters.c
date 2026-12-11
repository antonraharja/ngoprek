// Homework 18, problem 3: Spaced letters.
//
// Read one word with fgets and remove the newline. Then print the
// word in capital letters with one space between the letters, and no
// space after the last one. Typing Keiko prints:
//   K E I K O
// Go through the word with a for loop, one character per round.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o spaced exercises/18/homework/03-spaced-letters.c
// Run:     ./spaced

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char word[50] = "";

    printf("Word: ");
    fgets(word, sizeof word, stdin);
    word[strcspn(word, "\n")] = '\0';

    // TODO: write the loop here, in place of this placeholder line:
    printf("TODO: %s\n", word);
    return 0;
}
