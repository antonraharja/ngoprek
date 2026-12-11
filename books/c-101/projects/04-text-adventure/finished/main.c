// Text Adventure -- main loop (finished).
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o adventure projects/04-text-adventure/finished/main.c projects/04-text-adventure/finished/world.c projects/04-text-adventure/finished/input.c
// Run:     ./adventure

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "input.h"
#include "world.h"

// Moves through the exit in the named direction. Returns the new room,
// or the same room when the player cannot go that way.
static int go_to(int room, const char direction_name[]) {
    int direction = world_find_direction(direction_name);
    if (direction == -1) {
        printf("'%s' is not a direction.\n", direction_name);
        return room;
    }

    int next_room = world_exit(room, direction);
    if (next_room == NO_ROOM) {
        puts("You cannot go that way.");
        return room;
    }

    world_describe(next_room);
    return next_room;
}

// Picks up the named item in this room. Returns true when the player
// just picked up the treasure, so that the main loop can end.
static bool take(int room, const char item_name[]) {
    int item = world_find_item(room, item_name);
    if (item == -1) {
        printf("There is no %s here.\n", item_name);
        return false;
    }

    world_pick_up(item);
    printf("You pick up the %s.\n", item_name);

    if (world_is_treasure(item)) {
        puts("You found the treasure! You win!");
        return true;
    }
    return false;
}

int main(void) {
    char verb[50] = "";
    char arg[50] = "";
    int room = START_ROOM;

    world_describe(room);

    while (true) {
        printf("> ");
        if (!read_command(verb, sizeof verb, arg, sizeof arg)) {
            printf("\nGoodbye.\n");
            break;
        }

        if (verb[0] == '\0') {
            continue;               // an empty line: ask again
        }

        if (strcmp(verb, "look") == 0) {
            world_describe(room);
        } else if (strcmp(verb, "go") == 0) {
            if (arg[0] == '\0') {
                puts("Go where?");
            } else {
                room = go_to(room, arg);
            }
        } else if (strcmp(verb, "take") == 0) {
            if (arg[0] == '\0') {
                puts("Take what?");
            } else if (take(room, arg)) {
                break;
            }
        } else if (strcmp(verb, "inv") == 0 || strcmp(verb, "inventory") == 0) {
            world_print_inventory();
        } else if (strcmp(verb, "quit") == 0) {
            puts("Goodbye.");
            break;
        } else {
            printf("I do not understand '%s'.\n", verb);
        }
    }
    return 0;
}
