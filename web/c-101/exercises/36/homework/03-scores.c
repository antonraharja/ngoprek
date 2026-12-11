// Homework 36, problem 3: A score list that remembers.
//
// The int_list of Chapter 32 is below. Write two functions:
//   bool list_load(struct int_list *list, const char *path)
//       appends every number in path, one per line, to list. A file
//       that does not exist yet is not an error: fopen fails with errno
//       ENOENT (from <errno.h>), and the list stays empty. For any
//       other fopen error, a line that is not a number, or not enough
//       memory, print a message to stderr and return false.
//   bool list_save(const struct int_list *list, const char *path)
//       replaces path with the numbers of the list, one per line.
// main is finished: it loads score-list.txt, reads one more score,
// appends it, saves the list and prints it. Three runs:
//   New score: 80
//   Scores: [80] (1 used, capacity 4)
//   Average: 80.0
//   New score: 92
//   Scores: [80, 92] (2 used, capacity 4)
//   Average: 86.0
//   New score: 71
//   Scores: [80, 92, 71] (3 used, capacity 4)
//   Average: 81.0
// Delete score-list.txt to start again. Then write "abc" into it with
// an editor and check the error message.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o scores exercises/36/homework/03-scores.c
// Run:     ./scores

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
    // TODO: open path for reading. If it fails, return true when errno
    // is ENOENT, otherwise perror and return false. Read each line with
    // fgets, convert it with sscanf, and list_append the number.
    (void) list;
    (void) path;
    return true;
}

// Writes the numbers in list to path, one per line. Returns false when
// the file cannot be written.
bool list_save(const struct int_list *list, const char *path) {
    // TODO: open path with "w", write every number, close and check.
    (void) list;
    (void) path;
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
