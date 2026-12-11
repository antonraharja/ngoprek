// Text Adventure -- main loop (starter).
//
// Finish the TODOs in go_to and take here, and the two in world.c, so
// that the game plays as described on the project page
// (project-04-text-adventure.html). input.c, input.h and world.h are
// finished. As it is, the program compiles and runs: it prints
// placeholder lines, and quit stops it.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o adventure projects/04-text-adventure/starter/main.c projects/04-text-adventure/starter/world.c projects/04-text-adventure/starter/input.c
// Run:     ./adventure

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "input.h"
#include "world.h"

// TODO: find the direction with world_find_direction. If there is no
// such direction, print "'<name>' is not a direction." If there is, ask
// world_exit where it leads. For NO_ROOM, print "You cannot go that
// way." Otherwise describe the new room. Return the room the player is
// in afterwards.
static int go_to(int room, const char direction_name[]) {
    // Replace this placeholder line:
    printf("TODO: go %s from room %d\n", direction_name, room);
    return room;
}

// TODO: find the item in this room with world_find_item. If it is not
// there, print "There is no <item> here." and return false. If it is,
// pick it up with world_pick_up and print "You pick up the <item>."
// When world_is_treasure says it was the treasure, also print "You
// found the treasure! You win!" and return true, so that the main loop
// can end. Otherwise return false.
static bool take(int room, const char item_name[]) {
    // Replace this placeholder line:
    printf("TODO: take %s in room %d\n", item_name, room);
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
