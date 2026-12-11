// Inventory -- the inventory module (starter).
//
// The items are a growable array of structs (Chapter 32), so qsort can
// sort them in place. Each item owns a copy of its name. The struct,
// the category functions, inventory_new, inventory_free, find_index,
// inventory_find, inventory_count and inventory_item are finished.
// Write the four functions marked TODO, as described in inventory.h and
// on the project page (project-06-inventory.html).

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "inventory.h"

struct inventory {
    struct item *items;     // owned by the inventory
    size_t count;
    size_t capacity;
};

typedef int (*compare_fn)(const void *a, const void *b);

static const char *const CATEGORY_NAMES[CATEGORY_COUNT] = {
    [CATEGORY_FOOD] = "food",
    [CATEGORY_DRINK] = "drink",
    [CATEGORY_HOUSEHOLD] = "household",
    [CATEGORY_STATIONERY] = "stationery",
};

const char *category_name(enum category category) {
    if (category >= CATEGORY_COUNT) {
        return "unknown";
    }
    return CATEGORY_NAMES[category];
}

bool category_from_name(const char *name, enum category *result) {
    for (enum category c = CATEGORY_FOOD; c < CATEGORY_COUNT; c++) {
        if (strcmp(CATEGORY_NAMES[c], name) == 0) {
            *result = c;
            return true;
        }
    }
    return false;
}

long long item_value(const struct item *item) {
    return (long long) item->quantity * item->price;
}

struct inventory *inventory_new(void) {
    struct inventory *inv = malloc(sizeof *inv);
    if (inv == NULL) {
        return NULL;
    }
    inv->items = NULL;
    inv->count = 0;
    inv->capacity = 0;
    return inv;
}

void inventory_free(struct inventory *inv) {
    if (inv == NULL) {
        return;
    }
    for (size_t i = 0; i < inv->count; i++) {
        free(inv->items[i].name);
    }
    free(inv->items);
    free(inv);
}

// Returns the index of the item called name, or -1.
static int find_index(const struct inventory *inv, const char *name) {
    for (size_t i = 0; i < inv->count; i++) {
        if (strcmp(inv->items[i].name, name) == 0) {
            return (int) i;
        }
    }
    return -1;
}

const struct item *inventory_find(const struct inventory *inv, const char *name) {
    int index = find_index(inv, name);
    if (index == -1) {
        return NULL;
    }
    return &inv->items[index];
}

// TODO: refuse a name that is already there (find_index). Grow the
// array when it is full, with a static helper grow written above this
// function, like grow in the stack module of Chapter 35. Copy the name
// with copy_string (Chapter 29; write it above too), fill the next
// item and count it. Return false, and change nothing, on any failure.
bool inventory_add(struct inventory *inv, const char *name,
                   enum category category, int quantity, int price) {
    // Replace this placeholder line:
    printf("TODO: add '%s' (%s, %d at Rp%d) to %zu items\n", name,
           category_name(category), quantity, price, inv->count);
    return false;
}

// TODO: find the item, free its name, move every item after it one
// place down (Chapter 23), and count one item less.
bool inventory_remove(struct inventory *inv, const char *name) {
    // Replace this placeholder line:
    printf("TODO: remove '%s' from %zu items\n", name, inv->count);
    return false;
}

size_t inventory_count(const struct inventory *inv) {
    return inv->count;
}

const struct item *inventory_item(const struct inventory *inv, size_t index) {
    return &inv->items[index];
}

// TODO: three compare functions for qsort, compare_names,
// compare_categories and compare_values (Chapter 33's table of compare
// functions shows the pattern), a table
//   static const compare_fn COMPARERS[SORT_ORDER_COUNT]
// with one for each sort order, and inventory_sort, which calls qsort
// with the right one. Do nothing for an empty inventory.
void inventory_sort(struct inventory *inv, enum sort_order order) {
    // Replace this placeholder line:
    printf("TODO: sort %zu items in order %d\n", inv->count, order);
}

// TODO: add up item_value of every item.
long long inventory_total_value(const struct inventory *inv) {
    // Replace this placeholder line:
    printf("TODO: total value of %zu items\n", inv->count);
    return 0;
}
