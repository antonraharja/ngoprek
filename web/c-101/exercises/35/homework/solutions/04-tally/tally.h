// Homework 35, challenge -- solution: the header of the tally module. A
// tally counts how often each different key (a piece of text) was added.
// struct tally is defined in tally.c.

#ifndef TALLY_H
#define TALLY_H

#include <stdbool.h>
#include <stddef.h>

struct tally;

// Returns a new, empty tally, or NULL when there is not enough memory.
// The caller must free it with tally_free.
struct tally *tally_new(void);

// Frees the tally and its copies of the keys. Accepts NULL.
void tally_free(struct tally *t);

// Counts key once more. A new key is stored as a copy, so the caller may
// change or free its own text afterwards. Returns false, and changes
// nothing, when there is not enough memory.
bool tally_add(struct tally *t, const char *key);

// Returns how often key was added; 0 for a key never added. Keys are
// compared exactly, so "Ana" and "ana" are different keys.
size_t tally_get(const struct tally *t, const char *key);

// Returns the number of different keys.
size_t tally_size(const struct tally *t);

// Returns key number index, counting from 0 in the order the keys were
// first added; index must be below tally_size. The text belongs to the
// tally: do not free it, and do not use it after tally_free.
const char *tally_key(const struct tally *t, size_t index);

// Returns the number of tally_add calls that succeeded.
size_t tally_total(const struct tally *t);

#endif
