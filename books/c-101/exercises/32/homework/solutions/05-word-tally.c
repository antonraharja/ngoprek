// Homework 32, challenge -- solution.
//
// One struct word_count per different word, in one growable array
// inside struct word_list. word_list_add receives a pointer to the
// list, so it can grow the array itself; no char *** is needed. The
// list owns every word: word_list_add stores the copy it is given only
// for a new word, and frees it otherwise. qsort sorts the structs, so a
// word and its count always move together.

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct word_count {
    char *word;         // owned by the list
    int count;
};

struct word_list {
    struct word_count *entries;
    size_t count;
    size_t capacity;
};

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

void word_list_init(struct word_list *list) {
    list->entries = NULL;
    list->count = 0;
    list->capacity = 0;
}

// Counts word. If it is already in the list, its count goes up and word
// is freed; otherwise the list takes word over with count 1. Returns
// false when there is not enough memory; word is freed then too.
bool word_list_add(struct word_list *list, char *word) {
    for (size_t i = 0; i < list->count; i++) {
        if (strcmp(list->entries[i].word, word) == 0) {
            list->entries[i].count++;
            free(word);
            return true;
        }
    }

    if (list->count == list->capacity) {
        size_t new_capacity = 8;
        if (list->capacity > 0) {
            new_capacity = list->capacity * 2;
        }
        struct word_count *bigger = realloc(list->entries, new_capacity * sizeof *bigger);
        if (bigger == NULL) {
            free(word);
            return false;
        }
        list->entries = bigger;
        list->capacity = new_capacity;
    }
    list->entries[list->count].word = word;
    list->entries[list->count].count = 1;
    list->count++;
    return true;
}

// Frees every word, then the array, and makes the list empty again.
void word_list_free(struct word_list *list) {
    for (size_t i = 0; i < list->count; i++) {
        free(list->entries[i].word);
    }
    free(list->entries);
    word_list_init(list);
}

// Highest count first; equal counts in alphabetical order.
int compare_word_counts(const void *a, const void *b) {
    const struct word_count *left = a;
    const struct word_count *right = b;
    if (left->count > right->count) {
        return -1;
    }
    if (left->count < right->count) {
        return 1;
    }
    return strcmp(left->word, right->word);
}

int main(void) {
    struct word_list words;
    word_list_init(&words);

    while (true) {
        char *line = read_line();
        if (line == NULL) {
            break;
        }
        const char *p = line;
        while (*p != '\0') {
            bool is_letter = isalpha(*p);
            if (!is_letter) {
                p++;
                continue;
            }
            const char *start = p;
            while (isalpha(*p)) {
                p++;
            }
            char *word = lower_copy(start, (size_t) (p - start));
            if (word == NULL || !word_list_add(&words, word)) {
                puts("Not enough memory.");
                free(line);
                word_list_free(&words);
                return 1;
            }
        }
        free(line);
    }

    qsort(words.entries, words.count, sizeof(words.entries[0]), compare_word_counts);
    for (size_t i = 0; i < words.count; i++) {
        printf("%-8s %d\n", words.entries[i].word, words.entries[i].count);
    }
    printf("%zu different words\n", words.count);

    word_list_free(&words);
    return 0;
}
