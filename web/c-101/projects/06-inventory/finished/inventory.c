// Inventory -- the inventory module. The items are a growable array of
// structs (Chapter 32), so qsort can sort them in place. Each item owns
// a copy of its name.

#include <stdbool.h>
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

// Returns a new copy of text, or NULL. The caller must free it.
static char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;
    char *copy = malloc(size);
    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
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

// Makes room for one more item: 4 at first, then twice as many.
// Returns false, and changes nothing, when there is not enough memory.
static bool grow(struct inventory *inv) {
    size_t new_capacity = 4;
    if (inv->capacity > 0) {
        new_capacity = inv->capacity * 2;
    }
    struct item *bigger = realloc(inv->items, new_capacity * sizeof *bigger);
    if (bigger == NULL) {
        return false;
    }
    inv->items = bigger;
    inv->capacity = new_capacity;
    return true;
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

bool inventory_add(struct inventory *inv, const char *name,
                   enum category category, int quantity, int price) {
    if (find_index(inv, name) != -1) {
        return false;
    }
    if (inv->count == inv->capacity) {
        if (!grow(inv)) {
            return false;
        }
    }
    char *copy = copy_string(name);
    if (copy == NULL) {
        return false;
    }
    struct item *item = &inv->items[inv->count];
    item->name = copy;
    item->category = category;
    item->quantity = quantity;
    item->price = price;
    inv->count++;
    return true;
}

bool inventory_remove(struct inventory *inv, const char *name) {
    int index = find_index(inv, name);
    if (index == -1) {
        return false;
    }
    free(inv->items[index].name);
    for (size_t i = (size_t) index; i + 1 < inv->count; i++) {
        inv->items[i] = inv->items[i + 1];
    }
    inv->count--;
    return true;
}

size_t inventory_count(const struct inventory *inv) {
    return inv->count;
}

const struct item *inventory_item(const struct inventory *inv, size_t index) {
    return &inv->items[index];
}

static int compare_names(const void *a, const void *b) {
    const struct item *left = a;
    const struct item *right = b;
    return strcmp(left->name, right->name);
}

static int compare_categories(const void *a, const void *b) {
    const struct item *left = a;
    const struct item *right = b;
    if (left->category < right->category) {
        return -1;
    }
    if (left->category > right->category) {
        return 1;
    }
    return strcmp(left->name, right->name);
}

static int compare_values(const void *a, const void *b) {
    const struct item *left = a;
    const struct item *right = b;
    if (item_value(left) > item_value(right)) {
        return -1;
    }
    if (item_value(left) < item_value(right)) {
        return 1;
    }
    return strcmp(left->name, right->name);
}

static const compare_fn COMPARERS[SORT_ORDER_COUNT] = {
    [SORT_BY_NAME] = compare_names,
    [SORT_BY_CATEGORY] = compare_categories,
    [SORT_BY_VALUE] = compare_values,
};

void inventory_sort(struct inventory *inv, enum sort_order order) {
    if (order >= SORT_ORDER_COUNT || inv->count == 0) {
        return;
    }
    qsort(inv->items, inv->count, sizeof inv->items[0], COMPARERS[order]);
}

long long inventory_total_value(const struct inventory *inv) {
    long long total = 0;
    for (size_t i = 0; i < inv->count; i++) {
        total += item_value(&inv->items[i]);
    }
    return total;
}
