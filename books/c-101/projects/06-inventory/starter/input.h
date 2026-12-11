// Inventory -- the input module's header (starter; already finished).

#ifndef INPUT_H
#define INPUT_H

#include <stdbool.h>
#include <stddef.h>

// Reads one line and splits it into a verb (the first word) and an
// argument (the rest of the line, which can be several words, such as
// "green tea"). Both are stored in lower case, without extra spaces; an
// empty line gives an empty verb. Returns false when the input has
// ended.
bool read_command(char *verb, size_t verb_size, char *arg, size_t arg_size);

// Prints prompt and reads one line into out, in lower case, without
// extra spaces. Asks again after an empty line. Returns false when the
// input has ended.
bool read_text(const char *prompt, char *out, size_t size);

// Prints prompt and reads a whole number from low to high into *result.
// Asks again until the number is valid. Returns false, and leaves
// *result unchanged, when the input has ended.
bool read_number(const char *prompt, int low, int high, int *result);

#endif
