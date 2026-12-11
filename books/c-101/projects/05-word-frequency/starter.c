// Word Frequency (starter).
//
// Finish the TODOs so that the program works as described on the project
// page (project-05-word-frequency.html): it reads text from standard
// input, counts how often each different word appears, and prints the
// ten most frequent words. read_line, next_word and free_entries are
// finished. As it is, the program compiles and runs: it counts the words
// but keeps none of them, so it prints only the first line.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o word-frequency projects/05-word-frequency/starter.c
// Run:     ./word-frequency < projects/05-word-frequency/sample.txt

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOP_COUNT 10

// Returns the next line from stdin without its '\n', in a new block the
// caller must free. Returns NULL at the end of input (when no character
// was read) and when memory runs out.
char *read_line(void) {
    size_t capacity = 16;
    size_t length = 0;
    char *text = malloc(capacity);
    if (text == NULL) {
        return NULL;
    }

    int c = getchar();
    if (c == EOF) {
        free(text);
        return NULL;
    }
    while (c != '\n' && c != EOF) {
        if (length + 1 == capacity) {   // keep room for the '\0'
            char *bigger = realloc(text, capacity * 2);
            if (bigger == NULL) {
                free(text);
                return NULL;
            }
            text = bigger;
            capacity *= 2;
        }
        text[length] = (char) c;
        length++;
        c = getchar();
    }
    text[length] = '\0';
    return text;
}

// Finds the next word in text: a run of letters. Returns a pointer to
// its first letter and stores its length in *length, or returns NULL
// when there are no more letters.
const char *next_word(const char *text, size_t *length) {
    const char *start = text;
    while (*start != '\0' && !isalpha(*start)) {
        start++;
    }
    if (*start == '\0') {
        return NULL;
    }

    const char *end = start;
    while (isalpha(*end)) {
        end++;
    }
    *length = end - start;
    return start;
}

// TODO: write
//   char *lower_copy(const char *start, size_t length)
// which returns a new block with the length characters at start, in
// lower case and with a '\0' at the end, or NULL. The caller must free it.

// TODO: write
//   int find_word(char *const words[], size_t count, const char *word)
// which returns the index of word in words, or -1.

// TODO: write
//   bool comes_before(char *const words[], const int counts[], size_t a, size_t b)
// which is true when entry a belongs before entry b: a higher count
// first, and for the same count, alphabetical order (strcmp).

// TODO: write
//   void sort_entries(char *words[], int counts[], size_t count)
// a selection sort (Chapter 23) that uses comes_before, and swaps a word
// and its count together.

// Frees every word, then the two arrays.
void free_entries(char *words[], int counts[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        free(words[i]);
    }
    free(words);
    free(counts);
}

int main(void) {
    char **words = NULL;                // the different words, each a heap copy
    int *counts = NULL;                 // counts[i] is how often words[i] appears
    size_t count = 0;                   // used in both arrays
    int total = 0;                      // every word read, repeats included

    while (true) {
        char *line = read_line();
        if (line == NULL) {
            break;
        }

        size_t length = 0;
        const char *start = next_word(line, &length);
        while (start != NULL) {
            total++;
            // TODO: make a lower-case copy of the word with lower_copy
            // (check it for NULL). Look it up with find_word. If the
            // list has it, add 1 to its count and free the copy.
            // Otherwise grow both arrays when they are full (start with
            // 16, then double; a size_t capacity next to count), and
            // store the copy with count 1. The list then owns the copy.
            start = next_word(start + length, &length);
        }
        free(line);
    }

    // TODO: sort the entries with sort_entries.

    printf("%d words, %zu different\n", total, count);
    size_t shown = TOP_COUNT;
    if (count < shown) {
        shown = count;
    }
    for (size_t i = 0; i < shown; i++) {
        printf("%2zu. %-12s %d\n", i + 1, words[i], counts[i]);
    }

    free_entries(words, counts, count);
    return 0;
}
