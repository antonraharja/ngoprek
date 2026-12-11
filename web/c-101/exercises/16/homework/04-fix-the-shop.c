// Homework 16, problem 4: Fix the shop.
//
// This file compiles, but with four warnings from three kinds of
// mistake, and it never sells anything. Fix them, so that it compiles
// with no warnings.
// Typing sword and g must print:
//   Price: 15
//   Paid with gems.
// Typing potion and c must print:
//   Price: 5
//   Paid with coins.
// Typing apple (and anything for the payment) must print:
//   Not for sale.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o shop exercises/16/homework/04-fix-the-shop.c
// Run:     ./shop

#include <stdio.h>
#include <string.h>

int main(void) {
    char item[50] = "";
    char line[50] = "";
    int price = 0;

    printf("Item (potion, sword): ");
    fgets(item, sizeof item, stdin);
    item[strcspn(item, "\n")] = '\0';

    printf("Pay with (c)oins or (g)ems: ");
    fgets(line, sizeof line, stdin);
    char method = line[0];

    if (item == "potion") {
        price = 5;
    } else if (item == "sword") {
        price = 15;
    }

    if (price = 0) {
        puts("Not for sale.");
    } else {
        printf("Price: %d\n", price);
        switch (method) {
        case 'c':
            puts("Paid with coins.");
        case 'g':
            puts("Paid with gems.");
            break;
        default:
            puts("Unknown payment.");
            break;
        }
    }
    return 0;
}
