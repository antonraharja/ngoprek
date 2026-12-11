// Chapter 32 example: a struct with pointer members that own heap
// strings. contact_new makes the struct and a copy of each string;
// contact_free frees the strings first, then the struct that holds
// their addresses.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o owned-name exercises/32/04-owned-name.c
// Run:     ./owned-name

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct contact {
    char *name;         // owned by the contact
    char *email;        // owned by the contact
};

// Returns a new copy of text, or NULL. The caller must free it.
char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;
    char *copy = malloc(size);
    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
}

// Frees the strings, then the contact. Accepts NULL.
void contact_free(struct contact *c) {
    if (c == NULL) {
        return;
    }
    free(c->name);
    free(c->email);
    free(c);
}

// Returns a new contact with its own copies of name and email, or NULL.
// The caller must free it with contact_free.
struct contact *contact_new(const char *name, const char *email) {
    struct contact *c = malloc(sizeof *c);
    if (c == NULL) {
        return NULL;
    }
    c->name = copy_string(name);
    c->email = copy_string(email);
    if (c->name == NULL || c->email == NULL) {
        contact_free(c);
        return NULL;
    }
    return c;
}

// Replaces the email with a copy of new_email. Returns false, and keeps
// the old email, when there is not enough memory.
bool contact_set_email(struct contact *c, const char *new_email) {
    char *copy = copy_string(new_email);
    if (copy == NULL) {
        return false;
    }
    free(c->email);
    c->email = copy;
    return true;
}

int main(void) {
    char line[50] = "keiko@example.com";
    struct contact *keiko = contact_new("Keiko", line);
    if (keiko == NULL) {
        puts("Not enough memory.");
        return 1;
    }

    snprintf(line, sizeof line, "%s", "something else");
    printf("%s <%s>\n", keiko->name, keiko->email);

    if (!contact_set_email(keiko, "keiko@example.org")) {
        puts("Not enough memory.");
    }
    printf("%s <%s>\n", keiko->name, keiko->email);

    contact_free(keiko);
    return 0;
}
