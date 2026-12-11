// Homework 40, problem 5: the interface of the parse module from Chapter 39,
// unchanged: parse_int from Chapter 38 behind a header.

#ifndef PARSE_H
#define PARSE_H

#include <stdbool.h>

// Converts text to an int and stores it in *out. Returns false, and
// leaves *out unchanged, when text is not a whole number in base 10,
// has anything after the number, or does not fit in an int. Spaces
// before the number are allowed; spaces after it are not.
bool parse_int(const char *text, int *out);

#endif
