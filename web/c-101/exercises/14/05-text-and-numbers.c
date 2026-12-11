// Chapter 14 example: text to numbers with atoi and atof, numbers to
// text with snprintf.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o textnum exercises/14/05-text-and-numbers.c
// Run:     .\textnum.exe

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    char age_text[] = "42";
    char price_text[] = "3.75";

    int age = atoi(age_text);
    double price = atof(price_text);
    printf("next year: %d\n", age + 1);
    printf("two of them: %.2f\n", price * 2);

    // atoi stops at the first character that is not part of a number,
    // and gives 0 when there is no number at all.
    printf("%d %d %d\n", atoi("12abc"), atoi("abc"), atoi("0"));

    char year_text[8];
    snprintf(year_text, sizeof(year_text), "%d", 2026);
    printf("\"%s\" has %zu digits\n", year_text, strlen(year_text));
    return 0;
}
