// Homework 31, problem 3: Fix the struct errors.
//
// This program does not compile. Read the compiler messages, find the
// four mistakes and fix them, without removing any feature. The fixed
// program prints:
//   Lamp: 12 in stock
//   Rope: 12 in stock
//   Lamp and Rope are different items
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o fix-structs exercises/31/homework/03-fix-structs.c
// Run:     ./fix-structs

#include <stdio.h>
#include <string.h>

struct item {
    char name[20];
    int quantity;
}

void print_item(struct item it) {
    printf("%s: %d in stock\n", it.name, it.quantity);
}

int main(void) {
    struct item lamp = {.name = "Lamp", .quantity = 12};
    item rope = lamp;
    rope.name = "Rope";

    print_item(lamp);
    print_item(rope);

    if (lamp == rope) {
        puts("Same item");
    } else {
        printf("%s and %s are different items\n", lamp.name, rope.name);
    }
    return 0;
}
