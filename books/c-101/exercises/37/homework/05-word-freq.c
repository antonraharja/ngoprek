// Homework 37, challenge: Word frequency with arguments.
//
// Project 5 read its text through < and printed TOP_COUNT words. The
// counting is finished below, with the structs of Chapter 32 and
// read_line taking a FILE *. Change main so that it runs as
//   usage: word-freq [-n COUNT] [FILE]
// -n sets how many words to print (10 when it is not given; at least 1).
// FILE is read instead of stdin when it is given. More than one FILE,
// an unknown option or a bad COUNT prints the usage line on stderr and
// fails; a file that cannot be opened prints "word-freq: NAME: REASON"
// and fails. Free everything on every path, and check with
// -g -fsanitize=address. With the sample text of project 5:
//   $ ./word-freq -n 5 projects/05-word-frequency/sample.txt
//   182 words, 105 different
//    1. the          29
//    2. and          9
//    3. in           5
//    4. river        5
//    5. a            4
// and ./word-freq < projects/05-word-frequency/sample.txt prints the
// top 10, as project 5 did.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o word-freq exercises/37/homework/05-word-freq.c
// Run:     ./word-freq -n 5 projects/05-word-frequency/sample.txt

#include <ctype.h>
#include <errno.h>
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

// Converts text to an int in result. Returns false, and leaves result
// unchanged, when text is not a whole number with nothing after it.
bool parse_int(const char *text, int *result) {
    int value = 0;
    char extra = '\0';
    if (sscanf(text, "%d %c", &value, &extra) != 1) {
        return false;
    }
    *result = value;
    return true;
}

// Returns the next line from in without its "\n" or "\r\n", in a new
// block the caller must free. Returns NULL at the end of input (when no
// character was read) and when memory runs out.
char *read_line(FILE *in) {
    size_t capacity = 16;
    size_t length = 0;
    char *text = malloc(capacity);
    if (text == NULL) {
        return NULL;
    }

    int c = fgetc(in);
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
        c = fgetc(in);
    }
    if (length > 0 && text[length - 1] == '\r') {
        length--;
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

// Reads in to the end and counts every word (a run of letters) into
// list; total counts all words read. Returns false when memory runs out.
bool count_words(FILE *in, struct word_list *list, int *total) {
    while (true) {
        char *line = read_line(in);
        if (line == NULL) {
            return true;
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
            if (word == NULL || !word_list_add(list, word)) {
                free(line);
                return false;
            }
            (*total)++;
        }
        free(line);
    }
}

// Sorts the list and prints the totals and the first top entries.
void print_report(struct word_list *list, int total, int top) {
    qsort(list->entries, list->count, sizeof(list->entries[0]), compare_word_counts);
    printf("%d words, %zu different\n", total, list->count);
    for (size_t i = 0; i < list->count && i < (size_t) top; i++) {
        printf("%2zu. %-12s %d\n", i + 1, list->entries[i].word, list->entries[i].count);
    }
}

int main(void) {
    // TODO: take int argc, char *argv[]; read -n COUNT and FILE; open
    // the file, and close it after count_words.
    int top = 10;
    struct word_list words;
    word_list_init(&words);
    int total = 0;

    if (!count_words(stdin, &words, &total)) {
        fprintf(stderr, "Not enough memory.\n");
        word_list_free(&words);
        return EXIT_FAILURE;
    }
    print_report(&words, total, top);
    word_list_free(&words);
    return EXIT_SUCCESS;
}
