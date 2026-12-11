// Chapter 35 example: the textbuf module. The text is kept in a heap
// block that always ends with '\0', so textbuf_text can hand it out as
// a string at any time.

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "textbuf.h"

struct textbuf {
    char *text;         // owned by the buffer; always ends with '\0'
    size_t length;      // characters before the '\0'
    size_t capacity;    // size of the block, '\0' included
};

struct textbuf *textbuf_new(void) {
    struct textbuf *b = malloc(sizeof *b);
    if (b == NULL) {
        return NULL;
    }
    b->capacity = 16;
    b->text = malloc(b->capacity);
    if (b->text == NULL) {
        free(b);
        return NULL;
    }
    b->text[0] = '\0';
    b->length = 0;
    return b;
}

void textbuf_free(struct textbuf *b) {
    if (b == NULL) {
        return;
    }
    free(b->text);
    free(b);
}

// Makes sure the block has room for extra more characters and the
// '\0', doubling the capacity until it fits. Returns false, and changes
// nothing, when there is not enough memory.
static bool make_room(struct textbuf *b, size_t extra) {
    size_t needed = b->length + extra + 1;
    if (needed <= b->capacity) {
        return true;
    }
    size_t new_capacity = b->capacity;
    while (new_capacity < needed) {
        new_capacity *= 2;
    }
    char *bigger = realloc(b->text, new_capacity);
    if (bigger == NULL) {
        return false;
    }
    b->text = bigger;
    b->capacity = new_capacity;
    return true;
}

bool textbuf_append(struct textbuf *b, const char *text) {
    size_t extra = strlen(text);
    if (!make_room(b, extra)) {
        return false;
    }
    memcpy(b->text + b->length, text, extra + 1);
    b->length += extra;
    return true;
}

bool textbuf_append_char(struct textbuf *b, char c) {
    if (!make_room(b, 1)) {
        return false;
    }
    b->text[b->length] = c;
    b->length++;
    b->text[b->length] = '\0';
    return true;
}

const char *textbuf_text(const struct textbuf *b) {
    return b->text;
}

size_t textbuf_length(const struct textbuf *b) {
    return b->length;
}

void textbuf_clear(struct textbuf *b) {
    b->length = 0;
    b->text[0] = '\0';
}
