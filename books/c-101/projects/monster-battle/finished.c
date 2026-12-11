// Part 7 mini-project: Monster Battle -- finished version.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o monster-battle projects/monster-battle/finished.c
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

bool fighter_is_alive(const struct fighter *f) {
    return f->hp > 0;
}

void fighter_print(const struct fighter *f) {
    printf("  %-10s HP %2d/%2d  potions %d\n", f->name, f->hp, f->max_hp, f->potions);
}

// The damage of one attack: a roll from 1 to attacker->attack, minus
// the defender's defence, halved when the defender defends. At least 1.
int fighter_damage(const struct fighter *attacker, const struct fighter *defender) {
    int damage = rand() % attacker->attack + 1 - defender->defence;
    if (defender->defending) {
        damage /= 2;
    }
    if (damage < 1) {
        damage = 1;
    }
    return damage;
}

// Takes damage away from the hit points, but not below 0.
void fighter_take_hit(struct fighter *f, int damage) {
    f->hp -= damage;
    if (f->hp < 0) {
        f->hp = 0;
    }
}

// One attack of attacker on defender, printed as a line of the log.
void fighter_attack(const struct fighter *attacker, struct fighter *defender) {
    int damage = fighter_damage(attacker, defender);
    fighter_take_hit(defender, damage);
    printf("%s hits %s for %d", attacker->name, defender->name, damage);
    if (defender->defending) {
        printf(" (blocked half)");
    }
    printf(".\n");
}

// Uses one potion: from 5 to 10 hit points, but not above max_hp.
// Prints the hit points actually gained.
void fighter_heal(struct fighter *f) {
    int before = f->hp;
    f->potions--;
    f->hp += rand() % 6 + 5;
    if (f->hp > f->max_hp) {
        f->hp = f->max_hp;
    }
    printf("%s drinks a potion and heals %d.\n", f->name, f->hp - before);
}

// Carries out one action of self against other.
void fighter_act(struct fighter *self, struct fighter *other, enum action action) {
    switch (action) {
    case ACTION_ATTACK:
        fighter_attack(self, other);
        break;
    case ACTION_DEFEND:
        printf("%s defends.\n", self->name);
        break;
    case ACTION_HEAL:
        fighter_heal(self);
        break;
    case ACTION_COUNT:
        break;
    }
}

// The monster's choice: heal when low on hit points and a potion is
// left, otherwise defend one time in four and attack the rest.
enum action monster_choose(const struct fighter *monster) {
    if (monster->potions > 0 && monster->hp < monster->max_hp / 3) {
        return ACTION_HEAL;
    }
    if (rand() % 4 == 0) {
        return ACTION_DEFEND;
    }
    return ACTION_ATTACK;
}

// Reads the player's action from the menu. A heal with no potions
// left is refused and asked again. Returns false at the end of input.
bool read_action(const struct fighter *player, enum action *result) {
    while (true) {
        for (enum action a = ACTION_ATTACK; a < ACTION_COUNT; a++) {
            if (a > ACTION_ATTACK) {
                printf("  ");
            }
            printf("%d) %s", (int) a + 1, ACTION_NAMES[a]);
        }
        printf("\n");

        int choice = 0;
        if (!read_in_range("Your action: ", 1, ACTION_COUNT, &choice)) {
            return false;
        }
        enum action action = (enum action) (choice - 1);
        if (action == ACTION_HEAL && player->potions == 0) {
            puts("You have no potions left.");
            continue;
        }
        *result = action;
        return true;
    }
}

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

    int round = 0;
    while (fighter_is_alive(&player) && fighter_is_alive(&monster)) {
        round++;
        printf("\n-- Round %d --\n", round);
        fighter_print(&player);
        fighter_print(&monster);

        enum action player_action = ACTION_ATTACK;
        if (!read_action(&player, &player_action)) {
            puts("Battle abandoned.");
            return 1;
        }
        enum action monster_action = monster_choose(&monster);

        // Defend counts for the whole round, so it is set before anyone acts.
        player.defending = player_action == ACTION_DEFEND;
        monster.defending = monster_action == ACTION_DEFEND;

        fighter_act(&player, &monster, player_action);
        if (fighter_is_alive(&monster)) {
            fighter_act(&monster, &player, monster_action);
        }
    }

    printf("\n");
    if (fighter_is_alive(&player)) {
        printf("%s defeats the %s in %d rounds.\n", player.name, monster.name, round);
    } else {
        printf("The %s defeats %s in %d rounds.\n", monster.name, player.name, round);
    }
    fighter_print(&player);
    fighter_print(&monster);
    return 0;
}
