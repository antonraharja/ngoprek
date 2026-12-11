// Homework 31, problem 4 -- solution.
//
// Two compare functions for the same array. Each copies the two
// elements out of the const void pointers, as compare_ints does with
// int in Chapter 27. by_price breaks ties with strcmp on the names;
// by_value computes price * quantity for both and puts the larger
// first.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct item {
    char name[20];
    int price;
    int quantity;
};

int by_price(const void *a, const void *b) {
    struct item left = *(const struct item *) a;
    struct item right = *(const struct item *) b;
    if (left.price < right.price) {
        return -1;
    }
    if (left.price > right.price) {
        return 1;
    }
    return strcmp(left.name, right.name);
}

int by_value(const void *a, const void *b) {
    struct item left = *(const struct item *) a;
    struct item right = *(const struct item *) b;
    int left_value = left.price * left.quantity;
    int right_value = right.price * right.quantity;
    if (left_value > right_value) {
        return -1;
    }
    if (left_value < right_value) {
        return 1;
    }
    return 0;
}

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

    qsort(items, count, sizeof(items[0]), by_price);
    print_items("By price", items, count);

    qsort(items, count, sizeof(items[0]), by_value);
    print_items("By stock value", items, count);
    return 0;
}
