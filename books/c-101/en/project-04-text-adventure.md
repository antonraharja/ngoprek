# Part 5 mini-project: Text Adventure

The biggest project yet. It uses every Part 5 idea (functions, arrays,
2D arrays, `static`, and a program split into modules) to build a small
text adventure: the player walks through rooms typing commands like
`go north` and `take torch`.

## What to build

A program that, when run:

1. Puts the player in a starting room and describes it.
2. Loops:
    - Prompts with `> ` and reads a command.
    - Carries out the command:
        - `look` describes the current room again.
        - `go <direction>` moves through an exit (north, south, east,
          west, up, down) and describes the new room.
        - `take <item>` picks up an item lying in the room.
        - `inv` (or `inventory`) shows what the player is carrying.
        - `quit` stops the game.
3. Wins when the player picks up the `gold coin`: prints a victory
   message and stops.
4. Stops with `Goodbye.` when the input ends (Ctrl+D).

A room description is the name, the description, the items lying there
(only if there are any), and the exits:

Input:

```text
go north
take torch
go east
inv
quit
```

Output:

    -- Forest Path --
    You are on a moss covered forest path. Birdsong drifts on the air.
    Exits: north
    > go north
    -- Clearing --
    A small clearing of wildflowers.
    Items here: torch
    Exits: south, east
    > take torch
    You pick up the torch.
    > go east
    -- Cave Entrance --
    A cool, damp cave mouth opens below you.
    Items here: rope
    Exits: west, down
    > inv
    You are carrying: torch
    > quit
    Goodbye.

A win, from the start:

    > go north
    ...
    > go east
    ...
    > go down
    -- Treasure Chamber --
    Crystals glitter on the walls. In the centre stands a stone pedestal.
    Items here: gold coin
    Exits: up
    > take gold coin
    You pick up the gold coin.
    You found the treasure! You win!

Commands that do not work:

    > go west
    You cannot go that way.
    > go sideways
    'sideways' is not a direction.
    > take rope
    There is no rope here.
    > dance
    I do not understand 'dance'.

Commands are read in lower case, so `GO North` works too, and extra
spaces are ignored. An empty line just prompts again.

## File layout

The program has three parts, each with its own job:

- **`world.h` / `world.c`**: the world. Room names, descriptions, exits
  and items, all in arrays that are `static` in `world.c`. Other files
  reach them only through the functions in `world.h`.
- **`input.h` / `input.c`**: reading a command and splitting it into a
  verb and an argument.
- **`main.c`**: the game loop, which decides what each command does.

Both versions are in `projects/04-text-adventure/`:

    starter/
        input.c
        input.h
        main.c
        world.c
        world.h
    finished/
        input.c
        input.h
        main.c
        world.c
        world.h

In your `~/c-work` folder, compile and run the starter with:

    gcc -std=c17 -Wall -Wextra -pedantic -o adventure projects/04-text-adventure/starter/main.c projects/04-text-adventure/starter/world.c projects/04-text-adventure/starter/input.c
    ./adventure

The starter compiles and runs as it is. It prints the room name and
description, then placeholder lines, and `quit` stops it. `input.c`,
`input.h` and `world.h` are finished. The work is in four places:

- `world.c`: the rest of `world_describe` (the items and exits lines)
  and `world_print_inventory`.
- `main.c`: `go_to` and `take`.

The command loop in `main` is written for you. Read it first: it shows
how the functions are meant to be used. To play the finished version,
use the same command with `finished` in place of `starter`.

## How the world is stored

There are no structs yet (Chapter 31), so a room is not one value.
Instead, each kind of information is its own array, and the **room
number is the index** into all of them: room `1` is the Clearing,
`ROOM_NAMES[1]` is its name, and `ROOM_TEXTS[1]` its description. The
rooms are numbered from 0, so the start room is `0`.

The exits are a 2D array with one row per room and one column per
direction:

```c
// EXITS[room][direction] is the room that exit leads to.
static const int EXITS[ROOM_COUNT][DIRECTION_COUNT] = {
    //  north    south    east     west     up       down
    {   1,       NO_ROOM, NO_ROOM, NO_ROOM, NO_ROOM, NO_ROOM },  // Forest Path
    {   NO_ROOM, 0,       2,       NO_ROOM, NO_ROOM, NO_ROOM },  // Clearing
    {   NO_ROOM, NO_ROOM, NO_ROOM, 1,       NO_ROOM, 3       },  // Cave Entrance
    {   NO_ROOM, NO_ROOM, NO_ROOM, NO_ROOM, 2,       NO_ROOM },  // Treasure Chamber
};
```

Going east from the Clearing is `EXITS[1][2]`, which is `2`, the Cave
Entrance. `NO_ROOM` is `-1`, a number that is never a room.

The items have names in `ITEM_NAMES` and a place in `item_room`: the
number of the room the item lies in. Picking an item up sets its place
to `NO_ROOM`, which means "the player carries it". So the inventory is
not a separate list: it is every item whose place is `NO_ROOM`.

`item_room` is the only array that changes, so it is the only one
without `const`.

## Hints

- **The sizes are `#define`s** at the top of `world.c`: `ROOM_COUNT`,
  `DIRECTION_COUNT`, `ITEM_COUNT`. They size arrays outside a function,
  where a `const int` cannot (Chapter 25). They are in `world.c`, not in
  the header, because no other file needs them. `START_ROOM` and
  `NO_ROOM` are in `world.h`, because `main.c` uses them.
- **Items here.** Loop over all items and print those with
  `item_room[item] == room`. To get commas *between* names, count how
  many you printed: before the first, print `Items here: `; before every
  other one, print `, `. If the count is still `0` after the loop, print
  nothing at all, otherwise end the line.
- **Exits.** The same pattern, over the directions, with
  `EXITS[room][direction] != NO_ROOM`. Every room has at least one exit,
  so `Exits:` is always printed. The directions come out in the order of
  `DIRECTION_NAMES`.
- **Inventory.** The same pattern again, with
  `item_room[item] == NO_ROOM`, and `You are carrying nothing.` when the
  count stays `0`.
- **`go_to`** gets the room the player is in and the typed direction,
  and **returns** the room the player is in afterwards: the new one, or
  the same one when the move fails. `main` stores it with
  `room = go_to(room, arg);`. A function cannot change `main`'s `room`
  variable itself (pass by value, Chapter 21), so returning it is the
  way.
- **`take`** returns a `bool`: `true` only when the player has just
  picked up the treasure. `main` then leaves the loop with `break`.
- `world_find_direction` and `world_find_item` return `-1` for "not
  found", the search pattern from Chapter 23.
- The `if` chain in `main` compares strings with `strcmp(...) == 0`.
  It is a chain and not a `switch`: a `switch` cannot compare strings.

## What you cannot use yet

- Structs (Chapter 31). One struct per room would hold its name,
  description and exits together; for now, parallel arrays do the job.
- Pointers and strings (Chapters 26 and 28). Functions do not return text; `world.c` prints
  the names itself, and `main.c` works with numbers.

## A stretch (optional)

- Add a `drop <item>` command: the opposite of `take`. It needs a new
  function in `world.c` and its prototype in `world.h`.
- Accept `n`, `s`, `e`, `w`, `u`, `d` alone as short forms of
  `go north` and so on.
- Lock the way down from the Cave Entrance until the player carries
  the `torch`, with the message `It is too dark to go down.`
- Add a fifth room. Count how many places in `world.c` you have to
  change, and notice that `main.c` needs no change at all.

None of these is required to finish the project.

## Done?

When you can walk through every room, see the items and exits listed
correctly, pick items up, list them with `inv`, and win with the gold
coin, the project is complete, and so is Part 5. Move on to
[Chapter 26 — Pointers](26-pointers.html), which starts Part 6.
