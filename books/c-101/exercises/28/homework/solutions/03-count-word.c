// Homework 28, problem 3 -- solution.
//
// from is where the next search starts. After a match at found, the
// search continues at found + strlen(word), so matches do not overlap.
// strstr finds an empty word at once, without moving, so an empty word
// would loop forever: the function returns 0 before the loop.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

size_t count_occurrences(const char *text, const char *word) {
    size_t word_length = strlen(word);
    if (word_length == 0) {
        return 0;
    }

    size_t count = 0;
    const char *from = text;
    while (true) {
        const char *found = strstr(from, word);
        if (found == NULL) {
            break;
        }
        count++;
        from = found + word_length;
    }
    return count;
}

int main(void) {
    const char *text = "the cat and the hat sat on the mat";
    const char *words[] = {"the", "at", "dog", ""};

    for (size_t i = 0; i < 4; i++) {
        printf("\"%s\": %zu\n", words[i], count_occurrences(text, words[i]));
    }
    printf("\"aa\" in \"aaaaa\": %zu\n", count_occurrences("aaaaa", "aa"));
    return 0;
}
