# Part 5 mini-project: Text Adventure

The biggest project yet. It uses every Part 5 idea (functions, lists,
dictionaries, modules) to build a small text adventure: the player
walks through rooms by typing commands such as `go north` and
`take torch`.

## What to build

A program that, when run:

1. Puts the player in the first room and prints the room's name,
   description, items and exits.
2. Loops:
    - Asks for a command with the prompt `> `.
    - Carries out the command:
        - `look`: describe the current room again.
        - `go <direction>`: move through an exit (north, south, east,
          west, up, down) and describe the new room.
        - `take <item>`: pick up an item in the room. `take` with
          no item prints `Take what?`.
        - `inv` or `inventory`: show what the player is carrying.
        - `quit`: stop the game.
        - An empty line prints
          `Type a command: look, go, take, inv or quit.`
        - Any other word prints `I do not understand '<word>'.`
3. Ends with a win when the player picks up the `gold coin`: print
   `You found the treasure! You win!` and stop.

Commands work in any mix of capital and lower-case letters: `Go East`
is the same as `go east`.

A session that quits early:

Input:

```text
go north
take torch
go east
quit
```

Output:

```text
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
A cool, damp cave mouth leads down into the dark.
Items here: rope
Exits: west, down
> quit
Goodbye.
```

A session that wins:

Input:

```text
go north
take torch
Go East
go down
inv
take gold coin
```

Output:

```text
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
> Go East
-- Cave Entrance --
A cool, damp cave mouth leads down into the dark.
Items here: rope
Exits: west, down
> go down
-- Treasure Chamber --
Crystals glitter on the walls. A stone pedestal stands in the center.
Items here: gold coin
Exits: up
> inv
You are carrying: torch
> take gold coin
You pick up the gold coin.
You found the treasure! You win!
```

## Files

The project has two Python files that sit in the same folder:

- `world.py` defines the rooms: a dictionary from room number to room
  (Chapter 23). Each room is a dictionary with `"name"`,
  `"description"`, `"exits"` and `"items"`.
- `main.py` has the functions and the game loop. It reads the rooms
  with `import world` and `world.rooms` (Chapter 25).

There are two versions, each with both files:

```text
projects/04-text-adventure/
    starter/
        world.py
        main.py
    finished/
        world.py
        main.py
```

Work in the starter. Run it from your working folder:

```bash
python projects/04-text-adventure/starter/main.py
```

To play the finished version:

```bash
python projects/04-text-adventure/finished/main.py
```

## The starter

`starter/world.py` is complete. `starter/main.py` runs as it is: it
has the `parse` function, the game loop, and a working `quit` command
as a model:

```python
    if verb == "quit":
        print("Goodbye.")
        break
```

The four functions `describe`, `go`, `show_inventory` and `take` only
print a line saying they are not written yet. Each one has a comment
above it that says what it must do.

## Build order

Write one function at a time, and run the game after each step.

1. **`describe(room)`**, then add `elif verb == "look":` to the loop.
   The game now shows the first room at the start, and `look` works.
   Add `elif verb == "":` too, for an empty line, which prints
   `Type a command: look, go, take, inv or quit.`
2. **`go(direction)`**, then the `go` command. If the player typed
   `go` with no direction, `arg` is `""`: print `Go where?`.
3. **`show_inventory()`**, then the `inv` command. Accept
   `inventory` as well: `verb == "inv" or verb == "inventory"`. Test
   it now: it should say you are carrying nothing.
4. **`take(item_name)`**, then the `take` command. With no item, `arg`
   is `""`: print `Take what?`. Test `take torch` in the clearing,
   then `inv`. Last, the win: when the item is the gold coin, `take`
   prints `You found the treasure! You win!` and returns `True`, and
   the loop then ends with `break`.

## Hints

- **Room numbers.** `world.rooms[current_room_id]` is the current
  room. A room's `"exits"` maps a direction to a room number:
  `{"south": 1, "east": 3}`. Moving means storing the new number in
  `current_room_id`.
- **`global`.** `go` assigns to `current_room_id`, so its first line
  must be `global current_room_id` (Chapter 21a). Without it, the
  first `go` stops with `UnboundLocalError`. `take` only changes lists,
  with `.remove` and `.append`, so it needs no `global` line.
- **Exit names.** A `for` loop over `room["exits"]` gives the
  directions. Append each to a list, then `join` the list with `", "`.
- **Taking an item.** Check with `item_name in room["items"]`, then
  `room["items"].remove(item_name)` and `inventory.append(item_name)`.
- **Two-word items.** `parse` turns `take gold coin` into the verb
  `"take"` and the argument `"gold coin"`, so two-word items arrive
  whole. It also turns the line into lower case, so `Take Torch` works.
- **Stopping.** Ctrl + C stops the game at any time (Chapter 15).

## What you cannot use yet

- Classes and objects (Chapters 26 and 27). Plain functions and
  global variables for the current room and the inventory are enough:
  `take(item_name)`, not `player.take(item)`.
- Inheritance (Chapter 29) is not needed either.

## A stretch (optional)

- Add a `read` command that prints the text of a sign or letter.
  Store the text in the room's dictionary, for example under a
  `"sign"` key.
- Lock one exit until the player carries a certain item: for example,
  `go down` from the cave works only when `"torch"` is in the
  inventory, and otherwise prints `It is too dark to go down.`
- Add a `sword` to the Forest Path's items, and a troll that blocks
  the way down from the cave until the player types `use sword`.

None of these are required to finish the project.

## Done?

When you can walk through every room, pick up the items, and win by
taking the gold coin, the project is complete. Move on to
[Chapter 26 — Classes and objects](26-classes-and-objects.html), the
first chapter about Python classes.
