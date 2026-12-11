// Homework 25, problem 1: Temperature module. This file is finished;
// write the functions in convert.c.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o convert exercises/25/homework/01-temperature/main.c exercises/25/homework/01-temperature/convert.c
// Run:     ./convert

#include <stdio.h>

#include "convert.h"

int main(void) {
    printf("100.0 C = %.1f F\n", celsius_to_fahrenheit(100.0));
    printf("-40.0 C = %.1f F\n", celsius_to_fahrenheit(-40.0));
    printf("98.6 F = %.1f C\n", fahrenheit_to_celsius(98.6));
    return 0;
}
