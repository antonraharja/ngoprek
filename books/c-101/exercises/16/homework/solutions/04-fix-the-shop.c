// Homework 16, problem 4 -- solution.
//
// Three fixes: strcmp(...) == 0 compares the text of two strings,
// == compares instead of = assigning, and a break ends case 'c'
// so it does not run on into case 'g'.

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

    if (strcmp(item, "potion") == 0) {
        price = 5;
    } else if (strcmp(item, "sword") == 0) {
        price = 15;
    }

    if (price == 0) {
        puts("Not for sale.");
    } else {
        printf("Price: %d\n", price);
        switch (method) {
        case 'c':
            puts("Paid with coins.");
            break;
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
