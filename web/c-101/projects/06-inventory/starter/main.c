// Inventory -- the command loop (starter; already finished).
//
// A small shop inventory. Each command is one line: a verb, and for some
// commands an item name. add asks for the rest with prompts. main.c uses
// the inventory only through inventory.h.
//
// This file, input.c, input.h and inventory.h are finished. The work is
// in inventory.c: four functions marked TODO. As it is, the program
// compiles and runs, and the unfinished commands print placeholder
// lines.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o inventory projects/06-inventory/starter/main.c projects/06-inventory/starter/inventory.c projects/06-inventory/starter/input.c
// Run:     ./inventory

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "input.h"
#include "inventory.h"

#define WORD_SIZE 20
#define NAME_SIZE 40

static void print_help(void) {
    puts("Commands:");
    puts("  add <name>       add a new item (asks for the details)");
    puts("  remove <name>    remove an item");
    puts("  find <name>      show one item");
    puts("  list             show every item");
    puts("  sort <order>     sort by name, category or value");
    puts("  total            show the number of items and their value");
    puts("  help             show this list");
    puts("  quit             stop");
}

// Prints one item as a row of the list.
static void print_row(size_t number, const struct item *item) {
    printf("%3zu  %-16s %-11s %6d %9d %11lld\n", number, item->name,
           category_name(item->category), item->quantity, item->price,
           item_value(item));
}

static void print_list(const struct inventory *inv) {
    size_t count = inventory_count(inv);
    if (count == 0) {
        puts("The inventory is empty.");
        return;
    }
    printf("%3s  %-16s %-11s %6s %9s %11s\n",
           "#", "Name", "Category", "Qty", "Price", "Value");
    for (size_t i = 0; i < count; i++) {
        print_row(i + 1, inventory_item(inv, i));
    }
}

static void print_total(const struct inventory *inv) {
    printf("%zu items, total value Rp%lld\n",
           inventory_count(inv), inventory_total_value(inv));
}

// Asks until the answer is a category name. Returns false when the input
// has ended.
static bool read_category(enum category *result) {
    char word[WORD_SIZE] = "";
    while (true) {
        if (!read_text("Category (food, drink, household, stationery): ",
                       word, sizeof word)) {
            return false;
        }
        if (category_from_name(word, result)) {
            return true;
        }
        printf("'%s' is not a category.\n", word);
    }
}

// Asks for the details of a new item called name and adds it. Returns
// false when the input has ended.
static bool add(struct inventory *inv, const char *name) {
    if (name[0] == '\0') {
        puts("Usage: add <name>");
        return true;
    }
    if (inventory_find(inv, name) != NULL) {
        printf("There is already an item called '%s'.\n", name);
        return true;
    }

    enum category category = CATEGORY_FOOD;
    int quantity = 0;
    int price = 0;
    if (!read_category(&category)
        || !read_number("Quantity: ", 0, 1000000, &quantity)
        || !read_number("Price per unit: ", 0, 100000000, &price)) {
        return false;
    }

    if (inventory_add(inv, name, category, quantity, price)) {
        printf("Added %s.\n", name);
    } else {
        puts("Not enough memory.");
    }
    return true;
}

static void remove_item(struct inventory *inv, const char *name) {
    if (inventory_remove(inv, name)) {
        printf("Removed %s.\n", name);
    } else {
        printf("No item called '%s'.\n", name);
    }
}

static void find(const struct inventory *inv, const char *name) {
    const struct item *item = inventory_find(inv, name);
    if (item == NULL) {
        printf("No item called '%s'.\n", name);
        return;
    }
    printf("%s: %s, %d at Rp%d, value Rp%lld\n", item->name,
           category_name(item->category), item->quantity, item->price,
           item_value(item));
}

static void sort(struct inventory *inv, const char *order_name) {
    enum sort_order order = SORT_BY_NAME;
    if (strcmp(order_name, "name") == 0) {
        order = SORT_BY_NAME;
    } else if (strcmp(order_name, "category") == 0) {
        order = SORT_BY_CATEGORY;
    } else if (strcmp(order_name, "value") == 0) {
        order = SORT_BY_VALUE;
    } else {
        puts("Usage: sort name, sort category or sort value");
        return;
    }
    inventory_sort(inv, order);
    printf("Sorted by %s.\n", order_name);
}

int main(void) {
    struct inventory *inv = inventory_new();
    if (inv == NULL) {
        puts("Not enough memory.");
        return 1;
    }

    puts("Inventory. Type help for the commands.");
    while (true) {
        char verb[WORD_SIZE] = "";
        char arg[NAME_SIZE] = "";

        printf("> ");
        if (!read_command(verb, sizeof verb, arg, sizeof arg)) {
            printf("\nGoodbye.\n");
            break;
        }

        if (verb[0] == '\0') {
            continue;
        } else if (strcmp(verb, "add") == 0) {
            if (!add(inv, arg)) {
                printf("\nGoodbye.\n");
                break;
            }
        } else if (strcmp(verb, "remove") == 0) {
            remove_item(inv, arg);
        } else if (strcmp(verb, "find") == 0) {
            find(inv, arg);
        } else if (strcmp(verb, "list") == 0) {
            print_list(inv);
        } else if (strcmp(verb, "sort") == 0) {
            sort(inv, arg);
        } else if (strcmp(verb, "total") == 0) {
            print_total(inv);
        } else if (strcmp(verb, "help") == 0) {
            print_help();
        } else if (strcmp(verb, "quit") == 0) {
            puts("Goodbye.");
            break;
        } else {
            printf("Unknown command '%s'. Type help for the commands.\n", verb);
        }
    }

    inventory_free(inv);
    return 0;
}
