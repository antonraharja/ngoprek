// Chapter 15 example: read lines with fgets, convert with atoi and atof.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o line-number exercises/15/05-line-to-number.c
// Run:     .\line-number.exe

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";

    printf("Quantity: ");
    fgets(line, sizeof line, stdin);
    int quantity = atoi(line);

    printf("Price:    ");
    fgets(line, sizeof line, stdin);
    double price = atof(line);

    printf("%d x %.2f = %.2f\n", quantity, price, quantity * price);
    return 0;
}
