// Text Adventure -- the input module's header (starter; already finished).

#ifndef INPUT_H
#define INPUT_H

#include <stdbool.h>
#include <stddef.h>

// Reads one line and splits it into a verb (the first word) and an
// argument (the rest of the line, which can be several words, such as
// "gold coin"). Both are stored in lower case, without extra spaces.
// Returns false when the input has ended.
bool read_command(char verb[], size_t verb_size, char arg[], size_t arg_size);

#endif
