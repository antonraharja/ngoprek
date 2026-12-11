// Homework 28, problem 3: Count a word.
//
// Write
//   size_t count_occurrences(const char *text, const char *word)
// that counts how many times word appears in text with strstr. Matches
// do not overlap: after a match, go on searching after its end. An
// empty word counts 0. Output:
//   "the": 3
//   "at": 4
//   "dog": 0
//   "": 0
//   "aa" in "aaaaa": 2
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o count-word exercises/28/homework/03-count-word.c
// Run:     ./count-word

#include <stdio.h>
#include <string.h>

// TODO: write count_occurrences here.

int main(void) {
    const char *text = "the cat and the hat sat on the mat";
    const char *words[] = {"the", "at", "dog", ""};

    for (size_t i = 0; i < 4; i++) {
        // TODO: print the count instead of TODO.
        printf("\"%s\": TODO\n", words[i]);
    }
    // TODO: print the count of "aa" in "aaaaa".
    printf("TODO: count in %s\n", text);
    return 0;
}
