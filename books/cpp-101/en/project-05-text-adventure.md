# Part 6 mini-project: Text Adventure

Build a small game in which the player walks through rooms and collects
items. The rooms point at each other, so this is a project about
pointers and ownership.

## What to build


    Hall
    Dust lies on the floor. A clock has stopped at four.
    Exits: down north
    > go down
    The door is locked.
    > go north

    Kitchen
    It smells of old soup.
    Exits: east south
    There is a spoon here.
    > go east

    Garden
    The grass is as high as your knees.
    Exits: west
    There is a key here.
    > take key
    You take the key.
    > bag
    key
    1 items
    > go west

    Kitchen
    It smells of old soup.
    Exits: east south
    There is a spoon here.
    > go south

    Hall
    Dust lies on the floor. A clock has stopped at four.
    Exits: down north
    > go down

    Vault
    Gold everywhere.
    Exits: up
    You win.

Requirements:

- At least four rooms, connected in both directions.
- The commands `go DIRECTION`, `take ITEM`, `bag`, `look` and `quit`.
- One door that only opens with an item, and a way to win.
- No message from the sanitizers.

## Files

`starter/` and `finished/` in `projects/05-text-adventure/` hold
`world.h`, `world.cpp` and `main.cpp`. In the starter, `world.h` and
`add_room` are complete.

    $ cd projects/05-text-adventure/starter
    $ g++ -std=c++20 -Wall -Wextra -pedantic -g -fsanitize=address,undefined -o adventure main.cpp world.cpp
    $ ./adventure

## Who owns the rooms?

```cpp
struct Room {
    std::string name;
    std::string description;
    std::map<std::string, Room*> exits;  // direction to room, not owned
    std::vector<std::string> items;
};
```

The kitchen has the hall as an exit, and the hall has the kitchen. They
cannot own each other. So the `World` owns all rooms, and the exits are
plain pointers that only look.

Why a `std::vector<std::unique_ptr<Room>>`, and not a
`std::vector<Room>`? A growing vector moves its elements, and then all
the exits would dangle. With `unique_ptr`, only the small pointers
move. The rooms stay where they are.

The exits are valid as long as the world exists, and in `main` the world
is created first and destroyed last.

## Build it in steps

1. `connect`, and `describe` with the exits.
2. `go`. The current room is a `Room*`, because it changes.
3. `take` and `bag`.
4. The locked door and the end of the game.

## Hints

- `room.exits.find(direction)` returns an iterator to a pair.
  `exit->first` is the direction and `exit->second` the `Room*`. Compare
  with `room.exits.end()` first.
- Do not use `room.exits[direction]` to look something up. It adds an
  exit that leads to `nullptr`.

## Ideas to extend it

- `drop ITEM`.
- Rooms that describe themselves differently on the second visit.
- A command `map` that lists the rooms visited so far.

Next is [Chapter 25, Inheritance](25-inheritance.html).
