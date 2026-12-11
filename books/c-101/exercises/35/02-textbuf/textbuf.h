// Chapter 35 example: the interface of the textbuf module, a piece of
// text that grows as you append to it. struct textbuf is defined in
// textbuf.c.

#ifndef TEXTBUF_H
#define TEXTBUF_H

#include <stdbool.h>
#include <stddef.h>

struct textbuf;

// Returns a new, empty text buffer, or NULL when there is not enough
// memory. The caller must free it with textbuf_free.
struct textbuf *textbuf_new(void);

// Frees the buffer and its text. Accepts NULL.
void textbuf_free(struct textbuf *b);

// Adds a copy of text at the end. Returns false, and changes nothing,
// when there is not enough memory.
bool textbuf_append(struct textbuf *b, const char *text);

// Adds one character at the end. Returns false, and changes nothing,
// when there is not enough memory.
bool textbuf_append_char(struct textbuf *b, char c);

// Returns the text so far, "" when it is empty; never NULL. The text
// belongs to the buffer: do not free it, and do not use the pointer
// after the next call that changes or frees the buffer.
const char *textbuf_text(const struct textbuf *b);

// Returns the length of the text, without the '\0'.
size_t textbuf_length(const struct textbuf *b);

// Makes the text empty again. Keeps the memory for the next appends.
void textbuf_clear(struct textbuf *b);

#endif
