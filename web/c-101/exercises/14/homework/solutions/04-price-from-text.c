// Homework 14, problem 4 -- solution.
//
// atoi turns "4" into the int 4, atof turns "3.50" into the double
// 3.5. After that they are ordinary numbers.

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char qty_text[] = "4";
    char price_text[] = "3.50";

    int qty = atoi(qty_text);
    double price = atof(price_text);

    printf("%d x %.2f = %.2f\n", qty, price, qty * price);
    return 0;
}
