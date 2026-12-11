// Homework 25, problem 3: the greet module. See greet.h for the task.

#include "greet.h"

void greet(const char name[]) {
    greetings_made++;
    print_greeting(name);
}
