// Homework 32, problem 3: Fix the monster.
//
// This program has four mistakes: one stops it from compiling, the
// other three are memory bugs that AddressSanitizer finds one at a
// time. Fix the compile error first, then run, read the report, fix,
// and run again until the run ends with no report. The fixed program
// prints:
//   Slime: 12 HP
//   Slime: 5 HP
//   Big slime: 5 HP
//   Big slime: 0 HP
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o fix-monster exercises/32/homework/03-fix-monster.c
// Run:     ./fix-monster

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
    struct monster *m = malloc(sizeof m);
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
    printf("%s: %d HP\n", m->name, m.hp);
}

// Replaces the name with a copy of new_name. Returns false, and keeps
// the old name, when there is not enough memory.
bool monster_rename(struct monster *m, const char *new_name) {
    char *copy = copy_string(new_name);
    if (copy == NULL) {
        return false;
    }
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
    free(m);
    free(m->name);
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
