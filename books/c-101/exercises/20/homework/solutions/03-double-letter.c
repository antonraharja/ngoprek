// Homework 20, problem 3 -- solution.
//
// Compare each character with the next one. word[i + 1] is safe to
// read: word[i] is not '\0', so word[i + 1] is at most the '\0' at the
// end, and a letter never equals '\0'.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char word[50] = "";
    bool found = false;
    size_t position = 0;

    printf("Word: ");
    fgets(word, sizeof word, stdin);
    word[strcspn(word, "\n")] = '\0';

    for (size_t i = 0; word[i] != '\0'; i++) {
        if (word[i] == word[i + 1]) {
            found = true;
            position = i;
            break;
        }
    }

    if (found) {
        printf("Double '%c' at position %zu\n", word[position], position);
    } else {
        puts("No double letter.");
    }
    return 0;
}
