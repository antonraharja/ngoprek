// Homework 31, problem 3 -- solution.
//
// 1. A struct definition ends with a semicolon after the closing brace.
// 2. The type is struct item, with the keyword, not item.
// 3. An array member cannot be assigned; the name is copied with
//    snprintf into rope.name.
// 4. Structs have no ==. Two items are the same when every member is
//    equal, compared one at a time in same_item.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

struct item {
    char name[20];
    int quantity;
};

void print_item(struct item it) {
    printf("%s: %d in stock\n", it.name, it.quantity);
}

bool same_item(struct item a, struct item b) {
    return strcmp(a.name, b.name) == 0 && a.quantity == b.quantity;
}

int main(void) {
    struct item lamp = {.name = "Lamp", .quantity = 12};
    struct item rope = lamp;
    snprintf(rope.name, sizeof(rope.name), "%s", "Rope");

    print_item(lamp);
    print_item(rope);

    if (same_item(lamp, rope)) {
        puts("Same item");
    } else {
        printf("%s and %s are different items\n", lamp.name, rope.name);
    }
    return 0;
}
