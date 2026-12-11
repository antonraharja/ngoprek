// Homework 35, challenge -- solution: the tally module. The entries are a
// growable array of structs (Chapter 32), searched from the start, so
// the keys stay in the order they were first added. Each entry owns a
// copy of its key, and tally_free frees the copies before the array.

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "tally.h"

struct entry {
    char *key;          // owned by the tally
    size_t count;
};

struct tally {
    struct entry *entries;
    size_t size;        // entries in use
    size_t capacity;
    size_t total;       // sum of all counts
};

// Returns a new copy of text, or NULL. The caller must free it.
static char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;
    char *copy = malloc(size);
    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
}

// Returns the entry for key, or NULL when key was never added.
static struct entry *find_entry(const struct tally *t, const char *key) {
    for (size_t i = 0; i < t->size; i++) {
        if (strcmp(t->entries[i].key, key) == 0) {
            return &t->entries[i];
        }
    }
    return NULL;
}

// Makes room for one more entry: 4 at first, then twice as many.
// Returns false, and changes nothing, when there is not enough memory.
static bool grow(struct tally *t) {
    size_t new_capacity = 4;
    if (t->capacity > 0) {
        new_capacity = t->capacity * 2;
    }
    struct entry *bigger = realloc(t->entries, new_capacity * sizeof *bigger);
    if (bigger == NULL) {
        return false;
    }
    t->entries = bigger;
    t->capacity = new_capacity;
    return true;
}

struct tally *tally_new(void) {
    struct tally *t = malloc(sizeof *t);
    if (t == NULL) {
        return NULL;
    }
    t->entries = NULL;
    t->size = 0;
    t->capacity = 0;
    t->total = 0;
    return t;
}

void tally_free(struct tally *t) {
    if (t == NULL) {
        return;
    }
    for (size_t i = 0; i < t->size; i++) {
        free(t->entries[i].key);
    }
    free(t->entries);
    free(t);
}

bool tally_add(struct tally *t, const char *key) {
    struct entry *e = find_entry(t, key);
    if (e != NULL) {
        e->count++;
        t->total++;
        return true;
    }

    if (t->size == t->capacity) {
        if (!grow(t)) {
            return false;
        }
    }
    char *copy = copy_string(key);
    if (copy == NULL) {
        return false;
    }
    t->entries[t->size].key = copy;
    t->entries[t->size].count = 1;
    t->size++;
    t->total++;
    return true;
}

size_t tally_get(const struct tally *t, const char *key) {
    const struct entry *e = find_entry(t, key);
    if (e == NULL) {
        return 0;
    }
    return e->count;
}

size_t tally_size(const struct tally *t) {
    return t->size;
}

const char *tally_key(const struct tally *t, size_t index) {
    return t->entries[index].key;
}

size_t tally_total(const struct tally *t) {
    return t->total;
}
