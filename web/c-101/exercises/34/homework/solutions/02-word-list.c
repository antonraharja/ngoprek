// Homework 34, problem 2 -- solution.
//
// Each node owns a copy of its word, made with copy_string, because line
// is reused for the next word. A node is only linked in when both of its
// blocks exist; if the copy fails, the node is freed before returning.
// Freeing goes in the opposite order of building: first the word inside
// a node, then the node, and next is saved before either.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct word_node {
    char *word;
    struct word_node *next;
};

struct word_list {
    struct word_node *head;
    struct word_node *tail;
};

// Returns a new copy of text, or NULL. The caller must free it.
char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;
    char *copy = malloc(size);
    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
}

// Adds a copy of word at the end. Returns false, and changes nothing,
// when there is not enough memory.
bool word_list_append(struct word_list *list, const char *word) {
    struct word_node *n = malloc(sizeof *n);
    if (n == NULL) {
        return false;
    }
    n->word = copy_string(word);
    if (n->word == NULL) {
        free(n);
        return false;
    }
    n->next = NULL;

    if (list->tail == NULL) {
        list->head = n;
    } else {
        list->tail->next = n;
    }
    list->tail = n;
    return true;
}

void word_list_free(struct word_list *list) {
    struct word_node *n = list->head;
    while (n != NULL) {
        struct word_node *next = n->next;
        free(n->word);
        free(n);
        n = next;
    }
    list->head = NULL;
    list->tail = NULL;
}

int main(void) {
    struct word_list words = {.head = NULL, .tail = NULL};
    char line[50] = "";

    while (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        if (line[0] == '\0') {
            continue;
        }
        if (!word_list_append(&words, line)) {
            puts("Not enough memory.");
            word_list_free(&words);
            return 1;
        }
    }

    size_t number = 1;
    for (const struct word_node *n = words.head; n != NULL; n = n->next) {
        printf("%zu. %s\n", number, n->word);
        number++;
    }

    word_list_free(&words);
    return 0;
}
