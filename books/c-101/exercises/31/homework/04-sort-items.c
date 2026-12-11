// Homework 31, problem 4: Sort the inventory.
//
// Sort the array of items below with qsort, twice:
// 1. by price, cheapest first; items with the same price in
//    alphabetical order of name (compare function by_price);
// 2. by stock value, price * quantity, largest first (by_value).
// Print the list after each sort with print_items. Output:
//   By price:
//     Bread      25 x 30 =   750
//     Rope      150 x  4 =   600
//     Torch     150 x 10 =  1500
//     Map       300 x  1 =   300
//     Lamp      900 x  2 =  1800
//   By stock value:
//     Lamp      900 x  2 =  1800
//     Torch     150 x 10 =  1500
//     Bread      25 x 30 =   750
//     Rope      150 x  4 =   600
//     Map       300 x  1 =   300
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o sort-items exercises/31/homework/04-sort-items.c
// Run:     ./sort-items

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct item {
    char name[20];
    int price;
    int quantity;
};

// TODO: write by_price and by_value here.

void print_items(const char *title, const struct item items[], size_t count) {
    printf("%s:\n", title);
    for (size_t i = 0; i < count; i++) {
        printf("  %-8s %4d x %2d = %5d\n", items[i].name, items[i].price, items[i].quantity,
               items[i].price * items[i].quantity);
    }
}

int main(void) {
    struct item items[5] = {
        {"Rope", 150, 4},
        {"Lamp", 900, 2},
        {"Torch", 150, 10},
        {"Map", 300, 1},
        {"Bread", 25, 30},
    };
    size_t count = sizeof(items) / sizeof(items[0]);

    // TODO: sort by price and print, then sort by stock value and print.
    print_items("Unsorted", items, count);
    return 0;
}
