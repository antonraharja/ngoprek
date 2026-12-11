// Homework 38, problem 3 -- solution.
//
// print_stats owns two things: the open file and the list's memory.
// Both start empty (in is NULL, list_init), every failure jumps to
// cleanup, and cleanup frees both; list_free and a NULL check on in
// make that safe whatever step failed. The line number counts every
// line, empty ones too, so that it matches what an editor shows.

#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct int_list {
    int *data;
    size_t count;
    size_t capacity;
};

// Makes the list empty. Call once before the first list_append.
void list_init(struct int_list *list) {
    list->data = NULL;
    list->count = 0;
    list->capacity = 0;
}

// Adds value at the end, growing the block when it is full. Returns
// false, and changes nothing, when there is not enough memory.
bool list_append(struct int_list *list, int value) {
    if (list->count == list->capacity) {
        size_t new_capacity = 4;
        if (list->capacity > 0) {
            new_capacity = list->capacity * 2;
        }
        int *bigger = realloc(list->data, new_capacity * sizeof *bigger);
        if (bigger == NULL) {
            return false;
        }
        list->data = bigger;
        list->capacity = new_capacity;
    }
    list->data[list->count] = value;
    list->count++;
    return true;
}

// Frees the block and makes the list empty again.
void list_free(struct int_list *list) {
    free(list->data);
    list_init(list);
}

int compare_ints(const void *a, const void *b) {
    const int *left = a;
    const int *right = b;
    if (*left < *right) {
        return -1;
    }
    if (*left > *right) {
        return 1;
    }
    return 0;
}

// Converts text to an int and stores it in *out. Returns false, and
// leaves *out unchanged, when text is not a whole number in base 10,
// has anything after the number, or does not fit in an int. Spaces
// before the number are allowed (strtol skips them); spaces after it
// are not.
bool parse_int(const char *text, int *out) {
    char *end = NULL;
    errno = 0;
    long value = strtol(text, &end, 10);

    if (end == text) {                  // no digits at all
        return false;
    }
    if (*end != '\0') {                 // something after the number
        return false;
    }
    if (errno == ERANGE || value < INT_MIN || value > INT_MAX) {
        return false;                   // too large for long, or for int
    }
    *out = (int) value;
    return true;
}

// Prints the sorted scores in the file at path and their average.
// Returns false after printing a message to stderr when a step fails.
bool print_stats(const char *path) {
    bool ok = false;
    FILE *in = NULL;
    struct int_list scores;
    list_init(&scores);
    char line[100] = "";
    int line_number = 0;
    int score = 0;

    in = fopen(path, "r");
    if (in == NULL) {
        fprintf(stderr, "score-stats: %s: %s\n", path, strerror(errno));
        goto cleanup;
    }

    while (fgets(line, sizeof line, in) != NULL) {
        line_number++;
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') {
            continue;
        }
        if (!parse_int(line, &score)) {
            fprintf(stderr, "score-stats: %s:%d: not a whole number: [%s]\n",
                    path, line_number, line);
            goto cleanup;
        }
        if (!list_append(&scores, score)) {
            fprintf(stderr, "score-stats: not enough memory\n");
            goto cleanup;
        }
    }
    if (ferror(in)) {
        fprintf(stderr, "score-stats: %s: %s\n", path, strerror(errno));
        goto cleanup;
    }

    if (scores.count == 0) {
        printf("No scores in %s.\n", path);
    } else {
        qsort(scores.data, scores.count, sizeof scores.data[0], compare_ints);
        long long sum = 0;
        printf("%zu scores:", scores.count);
        for (size_t i = 0; i < scores.count; i++) {
            printf(" %d", scores.data[i]);
            sum += scores.data[i];
        }
        printf("\n");
        printf("Average: %.2f\n", (double) sum / scores.count);
    }
    ok = true;

cleanup:
    list_free(&scores);
    if (in != NULL) {
        fclose(in);
    }
    return ok;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "usage: %s FILE\n", argv[0]);
        return EXIT_FAILURE;
    }
    if (!print_stats(argv[1])) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
