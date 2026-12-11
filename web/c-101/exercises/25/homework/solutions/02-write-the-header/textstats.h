// Homework 25, problem 2 -- solution.
//
// One prototype per function that textstats.c defines, copied from its
// first line with a ; at the end. bool is not built into C17: it comes
// from <stdbool.h>, so the header includes it itself. Every file that
// includes textstats.h then has bool, without knowing where it came from.

#ifndef TEXTSTATS_H
#define TEXTSTATS_H

#include <stdbool.h>

int count_vowels(const char text[]);
int count_words(const char text[]);
bool is_palindrome(const char text[]);

#endif
