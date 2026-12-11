// Homework 30, problem 2 -- solution.
//
// LeakSanitizer listed two groups of direct leaks: 3 blocks from
// make_tag (one per tag printed) and 3 blocks from copy_part (the
// words). Each tag is freed right after it is printed, and every word
// is freed at the end, by main, which owns them. The early returns on
// "Not enough memory." free what was taken so far, too.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns a new string with the first length characters of start, or
// NULL. The caller must free it.
char *copy_part(const char *start, size_t length) {
    char *copy = malloc(length + 1);
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, start, length);
    copy[length] = '\0';
    return copy;
}

// Returns a new string "#" followed by word, or NULL. The caller must
// free it.
char *make_tag(const char *word) {
    size_t size = strlen(word) + 2;     // '#', the word, '\0'
    char *tag = malloc(size);
    if (tag == NULL) {
        return NULL;
    }
    snprintf(tag, size, "#%s", word);
    return tag;
}

void free_words(char *words[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        free(words[i]);
    }
}

int main(void) {
    const char *line = "red,green,blue";
    char *words[10] = {NULL};
    size_t count = 0;

    const char *start = line;
    while (count < 10) {
        const char *comma = strchr(start, ',');
        size_t length = 0;
        if (comma != NULL) {
            length = comma - start;
        } else {
            length = strlen(start);
        }
        words[count] = copy_part(start, length);
        if (words[count] == NULL) {
            puts("Not enough memory.");
            free_words(words, count);
            return 1;
        }
        count++;
        if (comma == NULL) {
            break;
        }
        start = comma + 1;
    }

    for (size_t i = 0; i < count; i++) {
        char *tag = make_tag(words[i]);
        if (tag == NULL) {
            puts("Not enough memory.");
            free_words(words, count);
            return 1;
        }
        if (i > 0) {
            printf(" ");
        }
        printf("%s", tag);
        free(tag);
    }
    printf("\n%zu tags\n", count);

    free_words(words, count);
    return 0;
}
