// Homework 37, challenge -- solution.
//
// main reads the arguments first and opens nothing until they are all
// known to be good. -n can only come first; after it, at most one file
// name may follow. in starts as stdin and becomes the opened file when
// a name is given; it is closed only in that case, since stdin belongs
// to the program's caller. The word list is freed on every path after
// it was used, also when count_words ran out of memory.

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

int main(int argc, char *argv[]) {
    int top = 10;
    int first = 1;      // index of FILE, if there is one
    if (argc > 1 && strcmp(argv[1], "-n") == 0) {
        if (argc == 2 || !parse_int(argv[2], &top) || top < 1) {
            fprintf(stderr, "usage: %s [-n COUNT] [FILE]\n", argv[0]);
            return EXIT_FAILURE;
        }
        first = 3;
    }
    if (argc - first > 1 || (first < argc && argv[first][0] == '-')) {
        fprintf(stderr, "usage: %s [-n COUNT] [FILE]\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *in = stdin;
    if (first < argc) {
        in = fopen(argv[first], "r");
        if (in == NULL) {
            fprintf(stderr, "word-freq: %s: %s\n", argv[first], strerror(errno));
            return EXIT_FAILURE;
        }
    }

    struct word_list words;
    word_list_init(&words);
    int total = 0;
    bool counted = count_words(in, &words, &total);
    if (in != stdin) {
        fclose(in);
    }
    if (!counted) {
        fprintf(stderr, "Not enough memory.\n");
        word_list_free(&words);
        return EXIT_FAILURE;
    }

    print_report(&words, total, top);
    word_list_free(&words);
    return EXIT_SUCCESS;
}
