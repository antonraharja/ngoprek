// Homework 32, problem 3 -- solution.
//
// 1. m is a pointer, so its members are reached with ->: m->hp.
// 2. malloc(sizeof m) took the size of the pointer, 8 bytes, for a
//    16-byte struct. sizeof *m is the size of what m points to.
// 3. monster_rename lost the old name. It frees the old string after
//    the copy succeeded, then stores the new one.
// 4. monster_free read m->name after free(m). The strings go first,
//    then the struct that holds their addresses.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct monster {
    char *name;         // owned by the monster
    int hp;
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

// Returns a new monster, or NULL. The caller must free it with
// monster_free.
struct monster *monster_new(const char *name, int hp) {
    struct monster *m = malloc(sizeof *m);
    if (m == NULL) {
        return NULL;
    }
    m->name = copy_string(name);
    if (m->name == NULL) {
        free(m);
        return NULL;
    }
    m->hp = hp;
    return m;
}

void monster_print(const struct monster *m) {
    printf("%s: %d HP\n", m->name, m->hp);
}

// Replaces the name with a copy of new_name. Returns false, and keeps
// the old name, when there is not enough memory.
bool monster_rename(struct monster *m, const char *new_name) {
    char *copy = copy_string(new_name);
    if (copy == NULL) {
        return false;
    }
    free(m->name);
    m->name = copy;
    return true;
}

// Takes damage away from the hit points, but not below 0.
void monster_hit(struct monster *m, int damage) {
    m->hp -= damage;
    if (m->hp < 0) {
        m->hp = 0;
    }
}

void monster_free(struct monster *m) {
    free(m->name);
    free(m);
}

int main(void) {
    struct monster *slime = monster_new("Slime", 12);
    if (slime == NULL) {
        puts("Not enough memory.");
        return 1;
    }

    monster_print(slime);
    monster_hit(slime, 7);
    monster_print(slime);
    if (!monster_rename(slime, "Big slime")) {
        puts("Not enough memory.");
    }
    monster_print(slime);
    monster_hit(slime, 7);
    monster_print(slime);

    monster_free(slime);
    return 0;
}
