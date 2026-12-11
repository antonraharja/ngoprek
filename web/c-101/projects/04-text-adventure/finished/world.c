// Text Adventure -- the world module (finished).
//
// A room has a name, a description and exits. Each kind of information
// is its own array, and the room number is the index into all of them.
// An item has a name and a place: the room it lies in, or NO_ROOM when
// the player carries it.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "world.h"

#define ROOM_COUNT 4
#define DIRECTION_COUNT 6
#define ITEM_COUNT 3
#define NAME_SIZE 20
#define TEXT_SIZE 80
#define TREASURE 2

static const char ROOM_NAMES[ROOM_COUNT][NAME_SIZE] = {
    "Forest Path",
    "Clearing",
    "Cave Entrance",
    "Treasure Chamber",
};

static const char ROOM_TEXTS[ROOM_COUNT][TEXT_SIZE] = {
    "You are on a moss covered forest path. Birdsong drifts on the air.",
    "A small clearing of wildflowers.",
    "A cool, damp cave mouth opens below you.",
    "Crystals glitter on the walls. In the centre stands a stone pedestal.",
};

static const char DIRECTION_NAMES[DIRECTION_COUNT][NAME_SIZE] = {
    "north", "south", "east", "west", "up", "down",
};

// EXITS[room][direction] is the room that exit leads to.
static const int EXITS[ROOM_COUNT][DIRECTION_COUNT] = {
    //  north    south    east     west     up       down
    {   1,       NO_ROOM, NO_ROOM, NO_ROOM, NO_ROOM, NO_ROOM },  // Forest Path
    {   NO_ROOM, 0,       2,       NO_ROOM, NO_ROOM, NO_ROOM },  // Clearing
    {   NO_ROOM, NO_ROOM, NO_ROOM, 1,       NO_ROOM, 3       },  // Cave Entrance
    {   NO_ROOM, NO_ROOM, NO_ROOM, NO_ROOM, 2,       NO_ROOM },  // Treasure Chamber
};

static const char ITEM_NAMES[ITEM_COUNT][NAME_SIZE] = {
    "torch", "rope", "gold coin",
};

// item_room[item] is the room the item lies in. It changes during the
// game, so it is not const.
static int item_room[ITEM_COUNT] = { 1, 2, 3 };

void world_describe(int room) {
    printf("-- %s --\n", ROOM_NAMES[room]);
    printf("%s\n", ROOM_TEXTS[room]);

    int shown = 0;
    for (int item = 0; item < ITEM_COUNT; item++) {
        if (item_room[item] == room) {
            if (shown == 0) {
                printf("Items here: ");
            } else {
                printf(", ");
            }
            printf("%s", ITEM_NAMES[item]);
            shown++;
        }
    }
    if (shown > 0) {
        printf("\n");
    }

    printf("Exits:");
    shown = 0;
    for (int direction = 0; direction < DIRECTION_COUNT; direction++) {
        if (EXITS[room][direction] != NO_ROOM) {
            if (shown > 0) {
                printf(",");
            }
            printf(" %s", DIRECTION_NAMES[direction]);
            shown++;
        }
    }
    printf("\n");
}

int world_find_direction(const char name[]) {
    for (int direction = 0; direction < DIRECTION_COUNT; direction++) {
        if (strcmp(DIRECTION_NAMES[direction], name) == 0) {
            return direction;
        }
    }
    return -1;
}

int world_exit(int room, int direction) {
    return EXITS[room][direction];
}

int world_find_item(int room, const char name[]) {
    for (int item = 0; item < ITEM_COUNT; item++) {
        if (item_room[item] == room && strcmp(ITEM_NAMES[item], name) == 0) {
            return item;
        }
    }
    return -1;
}

void world_pick_up(int item) {
    item_room[item] = NO_ROOM;
}

bool world_is_treasure(int item) {
    return item == TREASURE;
}

void world_print_inventory(void) {
    int shown = 0;
    for (int item = 0; item < ITEM_COUNT; item++) {
        if (item_room[item] == NO_ROOM) {
            if (shown == 0) {
                printf("You are carrying: ");
            } else {
                printf(", ");
            }
            printf("%s", ITEM_NAMES[item]);
            shown++;
        }
    }
    if (shown == 0) {
        puts("You are carrying nothing.");
    } else {
        printf("\n");
    }
}
