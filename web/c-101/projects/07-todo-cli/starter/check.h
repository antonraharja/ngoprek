// To-do Tool -- the check module's header (Chapter 39, unchanged): a
// minimal test runner. A test program includes this file and is
// compiled with check.c.

#ifndef CHECK_H
#define CHECK_H

#include <stdbool.h>

// Records whether cond is true. A failed check prints the file, the
// line and the text of the condition to stderr.
#define CHECK(cond) check_record((cond), #cond, __FILE__, __LINE__)

// Counts one check. Prints a message to stderr when ok is false. Called
// through CHECK, not directly.
void check_record(bool ok, const char *text, const char *file, int line);

// Prints how many checks ran and how many failed. Returns EXIT_SUCCESS
// when none failed, EXIT_FAILURE otherwise, for main to return.
int check_summary(void);

#endif
