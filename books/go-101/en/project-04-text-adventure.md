# Part 5 mini-project: Text Adventure

The biggest project yet. It uses every Part 5 idea (functions, slices, maps,
packages) to build a small text adventure: a player walks through rooms typing
commands like `go north` and `take torch`.

## What to build

A program that, when run:

1. Drops the player into a starting room.
2. Loops:
    - Prints the current room's description and any items in it, when the player
      arrives or looks.
    - Prompts for a command.
    - Carries out the command:
        - `look` describes the current room again.
        - `go <direction>` moves through an exit (north, south, east, west, up,
          down).
        - `take <item>` picks an item up off the floor.
        - `inv` shows what the player is carrying.
        - `quit` stops the game.
3. Wins when the player picks up the `gold coin`: prints a victory message and
   exits.

A sample session.

Input:

```text
go north
take torch
go east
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
    Exits: east, south
    > take torch
    You pick up the torch.
    > go east
    -- Cave Entrance --
    A cool, damp cave mouth opens below you.
    Items here: rope
    Exits: down, west
    > quit
    Goodbye.

A win, continuing from the Cave Entrance.

Input:

```text
go down
take gold coin
```

Output:

    > go down
    -- Treasure Chamber --
    Crystals glitter on the walls. In the centre stands a stone pedestal.
    Items here: gold coin
    Exits: up
    > take gold coin
    You pick up the gold coin.
    You found the treasure! You win!

## File layout

This project is a module with two packages. `world` holds the rooms, and `main`
holds the game. Both versions live under `projects/04-text-adventure/`:

    starter/
        go.mod
        main.go
        world/
            world.go
    finished/
        go.mod
        main.go
        world/
            world.go

To play the finished version, go into its folder and use `go run .`:

```bash
cd projects/04-text-adventure/finished
go run .
```

To work on the starter:

```bash
cd projects/04-text-adventure/starter
go run .
```

The starter runs as it is. It prints placeholder lines, and `quit` stops it. Its
`world/world.go` is already finished, and the TODOs are all in `main.go`. Run
`go vet ./...` in the same folder to check both packages.

## Hints

- A room has a name, a description, exits and items, which are different types,
  and one map holds one value type. So `world.go` has four maps, each using the
  room id (an int) as its key: `world.Names`, `world.Descriptions`,
  `world.Exits` and `world.Items`. Their names start with a capital letter, or
  `main` could not use them.
- `world.Exits` is a `map[int]map[string]int`: for each room, a map from a
  direction to the id of the room it leads to. `world.Items` is a
  `map[int][]string`.
- The player has two pieces of state: `currentRoom` (an int) and `inventory` (a
  slice of strings). They are declared with `var` outside `main`, as in Chapter
  21, because several functions need them.
- `parse` is written for you. `strings.Fields` splits the line into words, the
  first word is the verb, and `strings.Join` puts the rest back together,
  because `gold coin` is two words.
- `go` is a Go keyword, so the function for that command cannot be called `go`.
  The starter calls it `goTo`.
- For `goTo`, use the `v, ok` form from Chapter 23 on
  `world.Exits[currentRoom][direction]`. Room ids start at 1, but do not rely on
  a `0` to mean "no exit": `ok` is the clear way to say it.
- The exits are a map, and a map has no order. Collect their names into a slice
  and sort it before printing, as in Chapter 23, or the exits will change order
  from one look to the next.
- For `take`, `slices.Index` finds the item, and
  `append(items[:i], items[i+1:]...)` removes it, as in Chapter 24. Assign the
  result back to `world.Items[currentRoom]`, and `append` the item to
  `inventory`.
- Use an `if` chain for the verbs. Inside a `switch`, `break` would not leave
  the loop, as Chapter 18 warned.
- The win check after a successful `take` is one `if`: was it the `gold coin`?
  If so, print the win message and return `true`, so that the main loop can
  `break`.
- `readLine` from Chapter 21a is written for you, so the game stops properly when
  the input runs out.

## What you cannot use yet

- Structs and methods (Chapter 26). Four maps keyed by room id do the job, and
  functions work on the shared data. You will see in Chapter 26 how a struct
  puts one room's name, description, exits and items in one value.
- Pointers (Chapter 27).

## A stretch (optional)

- Add a `read` command for signs or letters.
- Lock one exit until a specific item is carried (for example, the Treasure
  Chamber can only be entered with the `torch`).
- Add an enemy that blocks an exit until the player has a `sword`.

None of these are required to finish the project.

## Done?

When you can walk through every room, pick up the items in order, and trigger
the win on the gold coin, the project is complete. Part 5 is finished. Move on
to [Chapter 26 — Structs and methods](26-structs-and-methods.html), which starts
Part 6.
