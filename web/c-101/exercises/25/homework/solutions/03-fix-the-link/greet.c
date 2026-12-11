// Homework 25, problem 3 -- solution: the greet module.
//
// greetings_made and print_greeting are static: private to this file.

#include <stdio.h>

#include "greet.h"

static int greetings_made = 0;

static void print_greeting(const char name[]) {
    printf("Hello, %s!\n", name);
}

void greet(const char name[]) {
    greetings_made++;
    print_greeting(name);
}

int greeting_count(void) {
    return greetings_made;
}
