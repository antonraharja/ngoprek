// Homework 09, challenge -- solution.
//
// Every line uses the same format, so the prices line up. The total
// is computed from the three prices, not typed in.

#include <stdio.h>

int main(void) {
    printf("%-10s %6.2f\n", "apple", 3.50);
    printf("%-10s %6.2f\n", "bread", 2.25);
    printf("%-10s %6.2f\n", "milk", 4.00);
    puts("-----------------");
    printf("%-10s %6.2f\n", "Total", 3.50 + 2.25 + 4.00);
    return 0;
}
