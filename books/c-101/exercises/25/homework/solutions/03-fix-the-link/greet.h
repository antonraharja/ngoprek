// Homework 25, problem 3 -- solution.
//
// The header now only declares. The definition of print_greeting and
// the counter moved to greet.c, so each exists once in the whole
// program. print_greeting is only used inside greet.c, so it is static
// there and not in the header at all. The counter is reached through
// greeting_count().

#ifndef GREET_H
#define GREET_H

void greet(const char name[]);
int greeting_count(void);

#endif
