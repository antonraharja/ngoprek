// Part 7 mini-project: Monster Battle -- starter.
//
// Finish this file so that the player fights a monster, one round at a
// time, until one of them has no hit points left. See the chapter page
// (project-monster-battle.html) for the full spec.
//
// The struct, the enum, the two tables, read_in_range, fighter_print
// and fighter_take_hit are finished. As it is, the file reads the
// player's name, picks a monster, prints the menu once and stops.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o monster-battle projects/monster-battle/starter.c
// Run:     ./monster-battle

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct fighter {
    char name[50];
    int hp;
    int max_hp;
    int attack;         // the highest roll of an attack
    int defence;        // taken off every hit
    int potions;        // heals left
    bool defending;     // true for the round in which it chose defend
};

enum action { ACTION_ATTACK, ACTION_DEFEND, ACTION_HEAL, ACTION_COUNT };

static const char *const ACTION_NAMES[ACTION_COUNT] = {
    [ACTION_ATTACK] = "attack",
    [ACTION_DEFEND] = "defend",
    [ACTION_HEAL] = "heal",
};

static const struct fighter MONSTERS[] = {
    {.name = "Goblin", .hp = 20, .max_hp = 20, .attack = 6, .defence = 0, .potions = 1},
    {.name = "Skeleton", .hp = 24, .max_hp = 24, .attack = 7, .defence = 1, .potions = 0},
    {.name = "Troll", .hp = 30, .max_hp = 30, .attack = 8, .defence = 1, .potions = 1},
};

// Asks with prompt until a whole number from low to high is typed, and
// stores it in *result. Returns false at the end of input.
bool read_in_range(const char *prompt, int low, int high, int *result) {
    char line[50] = "";
    int number = 0;

    printf("%s", prompt);
    while (true) {
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            return false;
        }
        if (sscanf(line, "%d", &number) == 1 && number >= low && number <= high) {
            *result = number;
            return true;
        }
        printf("Enter a number from %d to %d: ", low, high);
    }
}

void fighter_print(const struct fighter *f) {
    printf("  %-10s HP %2d/%2d  potions %d\n", f->name, f->hp, f->max_hp, f->potions);
}

// Takes damage away from the hit points, but not below 0.
void fighter_take_hit(struct fighter *f, int damage) {
    f->hp -= damage;
    if (f->hp < 0) {
        f->hp = 0;
    }
}

// TODO: write
//   bool fighter_is_alive(const struct fighter *f)
// which is true while the hit points are above 0.

// TODO: write
//   int fighter_damage(const struct fighter *attacker, const struct fighter *defender)
// which returns rand() % attacker->attack + 1, minus defender->defence,
// halved when the defender is defending, and never below 1.

// TODO: write
//   void fighter_attack(const struct fighter *attacker, struct fighter *defender)
// which takes fighter_damage off the defender with fighter_take_hit and
// prints a line like "Keiko hits Goblin for 9.", with " (blocked half)"
// before the full stop when the defender was defending.

// TODO: write
//   void fighter_heal(struct fighter *f)
// which uses one potion, adds rand() % 6 + 5 hit points (not above
// max_hp), and prints how many hit points were actually gained.

// TODO: write
//   void fighter_act(struct fighter *self, struct fighter *other, enum action action)
// a switch over action with a case for every enumerator and no default:
// attack calls fighter_attack, defend prints "<name> defends.", heal
// calls fighter_heal, and ACTION_COUNT does nothing.

// TODO: write
//   enum action monster_choose(const struct fighter *monster)
// which returns ACTION_HEAL when the monster has a potion and less than
// a third of its max_hp, otherwise ACTION_DEFEND one time in four, and
// ACTION_ATTACK the rest of the time.

// TODO: write
//   bool read_action(const struct fighter *player, enum action *result)
// which prints the menu (the loop in main below), reads a number with
// read_in_range and turns it into an enum action. A heal with no
// potions left prints "You have no potions left." and asks again.
// Returns false at the end of input.

int main(void) {
    char line[50] = "";
    struct fighter player = {.hp = 30, .max_hp = 30, .attack = 10, .defence = 1, .potions = 2};

    srand(time(NULL));

    puts("Monster Battle");
    while (player.name[0] == '\0') {
        printf("Your name: ");
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            return 1;
        }
        line[strcspn(line, "\n")] = '\0';
        snprintf(player.name, sizeof(player.name), "%s", line);
    }

    size_t monster_count = sizeof(MONSTERS) / sizeof(MONSTERS[0]);
    struct fighter monster = MONSTERS[(size_t) rand() % monster_count];
    printf("A %s appears!\n", monster.name);

    // TODO: loop while both fighters are alive. Each round: count it,
    // print its number and both fighters, read the player's action
    // (at the end of input print "Battle abandoned." and return 1), let
    // the monster choose, set both defending members, then let the
    // player act, and the monster too if it is still alive.
    // After the loop, print who won in how many rounds, and both
    // fighters. Then remove the menu lines below.
    for (enum action a = ACTION_ATTACK; a < ACTION_COUNT; a++) {
        if (a > ACTION_ATTACK) {
            printf("  ");
        }
        printf("%d) %s", (int) a + 1, ACTION_NAMES[a]);
    }
    printf("\n");
    return 0;
}
