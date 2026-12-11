// Homework 36, problem 3 -- solution.
//
// list_load tells a missing file apart from other errors with errno:
// ENOENT means "no such file or directory", which for this program only
// means that no score was saved yet. errno is read right after fopen,
// before any other call can change it. Every line must hold a number;
// sscanf checks it, and the line number goes into the message. The
// file is closed on every path out of the loop. list_save writes with
// "w", so the old file is replaced by the whole list.

#include <errno.h>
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

void list_print(const struct int_list *list) {
    printf("[");
    for (size_t i = 0; i < list->count; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("%d", list->data[i]);
    }
    printf("] (%zu used, capacity %zu)\n", list->count, list->capacity);
}

// Frees the block and makes the list empty again.
void list_free(struct int_list *list) {
    free(list->data);
    list_init(list);
}

// Appends the numbers in path to list. A missing file adds nothing.
// Returns false on any other problem.
bool list_load(struct int_list *list, const char *path) {
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        if (errno == ENOENT) {
            return true;        // nothing saved yet
        }
        perror(path);
        return false;
    }

    char line[50] = "";
    int number = 0;
    while (fgets(line, sizeof line, in) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        number++;
        int value = 0;
        if (sscanf(line, "%d", &value) != 1) {
            fprintf(stderr, "%s:%d: not a number: %s\n", path, number, line);
            fclose(in);
            return false;
        }
        if (!list_append(list, value)) {
            fprintf(stderr, "Not enough memory.\n");
            fclose(in);
            return false;
        }
    }

    fclose(in);
    return true;
}

// Writes the numbers in list to path, one per line. Returns false when
// the file cannot be written.
bool list_save(const struct int_list *list, const char *path) {
    FILE *out = fopen(path, "w");
    if (out == NULL) {
        perror(path);
        return false;
    }
    for (size_t i = 0; i < list->count; i++) {
        fprintf(out, "%d\n", list->data[i]);
    }
    if (fclose(out) == EOF) {
        perror(path);
        return false;
    }
    return true;
}

int main(void) {
    const char *path = "score-list.txt";
    struct int_list scores;
    list_init(&scores);

    if (!list_load(&scores, path)) {
        list_free(&scores);
        return 1;
    }

    char line[50] = "";
    int score = 0;
    printf("New score: ");
    if (fgets(line, sizeof line, stdin) == NULL || sscanf(line, "%d", &score) != 1) {
        fprintf(stderr, "\nNo score given; nothing saved.\n");
        list_free(&scores);
        return 1;
    }
    if (!list_append(&scores, score)) {
        fprintf(stderr, "Not enough memory.\n");
        list_free(&scores);
        return 1;
    }
    if (!list_save(&scores, path)) {
        list_free(&scores);
        return 1;
    }

    long long total = 0;
    for (size_t i = 0; i < scores.count; i++) {
        total += scores.data[i];
    }
    printf("Scores: ");
    list_print(&scores);
    printf("Average: %.1f\n", (double) total / (double) scores.count);

    list_free(&scores);
    return 0;
}
