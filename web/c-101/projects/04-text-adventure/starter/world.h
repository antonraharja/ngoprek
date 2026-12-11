// Text Adventure -- the world module's header (starter; already finished).
//
// Rooms, directions and items are numbered from 0, as array indexes.
// The data itself is in world.c and private to it; other files use it
// through these functions.

#ifndef WORLD_H
#define WORLD_H

#include <stdbool.h>

#define START_ROOM 0
#define NO_ROOM -1

// Prints the room's name, description, the items lying there and the
// exits.
void world_describe(int room);

// Returns the number of the direction with this name ("north", ...), or
// -1 when there is none.
int world_find_direction(const char name[]);

// Returns the room that the exit in this direction leads to, or NO_ROOM.
int world_exit(int room, int direction);

// Returns the number of the item with this name lying in this room, or
// -1 when it is not there.
int world_find_item(int room, const char name[]);

// Moves the item from its room to the player.
void world_pick_up(int item);

// Returns true for the item that wins the game.
bool world_is_treasure(int item);

// Prints what the player is carrying.
void world_print_inventory(void);

#endif
