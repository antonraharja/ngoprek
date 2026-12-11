// Word Frequency (finished).
//
// Reads text from standard input, splits it into words (letters only,
// lower case), counts how often each different word appears, and prints
// the most frequent ones: highest count first, words with the same
// count in alphabetical order. Every block taken with malloc or realloc
// is freed before the program ends.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o word-frequency projects/05-word-frequency/finished.c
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

// Returns a new lower-case copy of the length characters at start, or
// NULL. The caller must free it.
char *lower_copy(const char *start, size_t length) {
    char *word = malloc(length + 1);
    if (word == NULL) {
        return NULL;
    }
    for (size_t i = 0; i < length; i++) {
        word[i] = (char) tolower(start[i]);
    }
    word[length] = '\0';
    return word;
}

// Returns the index of word in words, or -1.
int find_word(char *const words[], size_t count, const char *word) {
    for (size_t i = 0; i < count; i++) {
        if (strcmp(words[i], word) == 0) {
            return (int) i;
        }
    }
    return -1;
}

// True when entry a belongs before entry b: a higher count first, and
// for the same count, alphabetical order.
bool comes_before(char *const words[], const int counts[], size_t a, size_t b) {
    if (counts[a] != counts[b]) {
        return counts[a] > counts[b];
    }
    return strcmp(words[a], words[b]) < 0;
}

// Selection sort on the two parallel arrays. Every swap moves a word and
// its count together, so index i still pairs them afterwards.
void sort_entries(char *words[], int counts[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        size_t best = i;
        for (size_t j = i + 1; j < count; j++) {
            if (comes_before(words, counts, j, best)) {
                best = j;
            }
        }
        if (best != i) {
            char *word = words[i];
            words[i] = words[best];
            words[best] = word;

            int number = counts[i];
            counts[i] = counts[best];
            counts[best] = number;
        }
    }
}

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
    size_t capacity = 0;                // room in both arrays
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
            char *word = lower_copy(start, length);
            if (word == NULL) {
                puts("Not enough memory.");
                free(line);
                free_entries(words, counts, count);
                return 1;
            }

            int index = find_word(words, count, word);
            if (index != -1) {
                counts[index]++;
                free(word);             // the list already has this word
            } else {
                if (count == capacity) {
                    size_t new_capacity = 16;
                    if (capacity > 0) {
                        new_capacity = capacity * 2;
                    }
                    char **bigger_words = realloc(words, new_capacity * sizeof *words);
                    if (bigger_words != NULL) {
                        words = bigger_words;
                    }
                    int *bigger_counts = realloc(counts, new_capacity * sizeof *counts);
                    if (bigger_counts != NULL) {
                        counts = bigger_counts;
                    }
                    if (bigger_words == NULL || bigger_counts == NULL) {
                        puts("Not enough memory.");
                        free(word);
                        free(line);
                        free_entries(words, counts, count);
                        return 1;
                    }
                    capacity = new_capacity;
                }
                words[count] = word;    // the list owns the copy now
                counts[count] = 1;
                count++;
            }
            start = next_word(start + length, &length);
        }
        free(line);
    }

    sort_entries(words, counts, count);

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
