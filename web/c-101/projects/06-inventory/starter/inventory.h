// Inventory -- the inventory module's header (starter; already
// finished). An inventory is a list of items with unique names. struct
// inventory is defined in inventory.c; struct item is defined here, so
// callers can read an item's members.

#ifndef INVENTORY_H
#define INVENTORY_H

#include <stdbool.h>
#include <stddef.h>

enum category {
    CATEGORY_FOOD,
    CATEGORY_DRINK,
    CATEGORY_HOUSEHOLD,
    CATEGORY_STATIONERY,
    CATEGORY_COUNT
};

enum sort_order { SORT_BY_NAME, SORT_BY_CATEGORY, SORT_BY_VALUE, SORT_ORDER_COUNT };

// One kind of item. The inventory owns every item and its name: callers
// only read items, through the const pointers the functions return.
struct item {
    char *name;
    enum category category;
    int quantity;
    int price;              // per unit, in rupiah
};

struct inventory;

// Returns the name of a category, such as "food", or "unknown" for a
// value that is not a category.
const char *category_name(enum category category);

// Finds the category called name and stores it in *result. Returns
// false, and changes nothing, when there is no such category.
bool category_from_name(const char *name, enum category *result);

// Returns quantity times price, the value of all units of the item.
long long item_value(const struct item *item);

// Returns a new, empty inventory, or NULL when there is not enough
// memory. The caller must free it with inventory_free.
struct inventory *inventory_new(void);

// Frees the inventory, its items and their names. Accepts NULL.
void inventory_free(struct inventory *inv);

// Adds an item with a copy of name at the end. Returns false, and
// changes nothing, when an item with that name exists already or when
// there is not enough memory.
bool inventory_add(struct inventory *inv, const char *name,
                   enum category category, int quantity, int price);

// Removes the item called name and frees it. The other items keep their
// order. Returns false when there is no such item.
bool inventory_remove(struct inventory *inv, const char *name);

// Returns the item called name, or NULL when there is none. The pointer
// is valid until the next call that changes or frees the inventory.
const struct item *inventory_find(const struct inventory *inv, const char *name);

// Returns the number of items.
size_t inventory_count(const struct inventory *inv);

// Returns item number index, counting from 0; index must be below
// inventory_count. Valid until the next call that changes or frees the
// inventory.
const struct item *inventory_item(const struct inventory *inv, size_t index);

// Sorts the items: by name, by category and then name, or by value
// (highest first) and then name.
void inventory_sort(struct inventory *inv, enum sort_order order);

// Returns the sum of item_value over all items.
long long inventory_total_value(const struct inventory *inv);

#endif
