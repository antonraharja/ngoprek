# Part 6 mini-project: Text Adventure

Build a small game in which the player walks through rooms and collects
items. The rooms point at each other, so this is a project about
pointers and ownership.

## What to build

`describe` prints an empty line before each room, to separate it from
the command before. The blocks below leave out the empty first line of
the screen.

Input:

```text
go down
go north
go east
take key
bag
go west
go south
go down
```

Output:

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
    1 item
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

The map of the finished version:

```
   Kitchen ---east/west--- Garden
      |                    (key)
 north/south
      |
    Hall
      |
   down/up
      |
    Vault (locked, needs the key)
```

## Files

`starter/` and `finished/` in `projects/05-text-adventure/` hold
`world.h`, `world.cpp` and `main.cpp`. In the starter, `world.h` and
`add_room` are complete.

```bash
cd projects/05-text-adventure/starter
g++ -std=c++20 -Wall -Wextra -pedantic -g -fsanitize=address,undefined -o adventure main.cpp world.cpp
./adventure
```

The starter compiles and runs. It shows the first room and knows one
command:

Input:

```text
look
quit
```

Output:

    Hall
    Dust lies on the floor. A clock has stopped at four.
    > look
    I do not understand "look".
    > quit

The project is split in two parts on purpose. `world.h` and `world.cpp`
know about rooms and doors, and nothing about players or commands.
`main.cpp` holds the game: the player, the commands and the rules. You
can change the rules without touching the world, and the compile line
names both `.cpp` files, as in Chapter 20.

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

Each piece of the design answers a question:

| Question | Choice | Why |
|---|---|---|
| who owns a room? | the `World`, through `unique_ptr` | one owner, and the rooms never move |
| how does a room name its neighbours? | `Room*` in the exits | they only look, and an exit could be changed later |
| how are exits found? | `std::map` from direction to room | lookup by name, and `describe` lists them in a fixed order |
| what does `add_room` return? | `Room&` | the room always exists, so there is no `nullptr` case |
| what does `connect` take? | two `Room&` | a door needs two real rooms |
| where is the player? | `Room* here` in the player | it changes with every `go` |
| what does the player carry? | `std::vector<std::string>` | items are only names, and the order of taking is kept |

`add_room` can return a reference only because of the `unique_ptr`. The
reference points at the `Room` object on the heap, not at the element
of the vector, and that object stays where it is while the vector
grows.

::: try-this
Prove the last point. In a copy of the finished version, change
`rooms_` in `world.h` to `std::vector<Room>`, and in `add_room` push a
`Room{}` and take `rooms_.back()` directly. Compile with the sanitizers
and start the game. AddressSanitizer reports `heap-use-after-free` in
`connect`, before the first room is shown: the references in `main`
were taken before the vector moved its rooms.
:::

## Build it in steps

Compile and play after each step, with the sanitizers on. A step is
done when the game behaves as described and no sanitizer message
appears.

1. `connect`, and `describe` with the exits.
2. `go`. The current room is a `Room*`, because it changes.
3. `take` and `bag`.
4. The locked door and the end of the game.

### Step 1: doors

`connect` stores two pointers: `&b` in the exits of `a` under
`direction`, and `&a` in the exits of `b` under `back`. Then extend
`describe` with a line that lists the exits, and one line per item.
Loop over the map with a structured binding, as Chapter 15 did.

Test: start the game. The hall must show `Exits: north`. Add a second
`connect` from the hall in `main` and check that both directions appear,
in alphabetical order. Then add the other rooms you want.

### Step 2: walking

Make a `Player` struct with `Room* here` and set it to the hall. `go`
looks up the direction in the exits of `here`. If it is there, `here`
becomes the room behind the door, and the new room is described. If
not, say so and stay.

Commands with a word after them, such as `go north`, read the first
word into `command` and the second with one more `std::cin >> word`.

Test: walk to every room and back. Try a direction that does not exist,
such as `go west` in the hall, and check that you stay where you are.
Then `look` must describe the room you are in, not the hall.

### Step 3: items

Put items in some rooms in `main`. `take` searches the items of `here`
with `std::ranges::find`. If the item is there, push it into the bag and
erase it from the room. `bag` lists what you carry.

Test: take an item, `look`, and check that it is gone from the room.
`take` it again: the game must say that it is not here. Take an item
that never existed. Then `bag` must list exactly what you took.

### Step 4: a goal

Choose one room as the goal and one item as its key. In `go`, before
moving, check whether the target is the locked room and the player
lacks the key. The main loop ends when the player reaches the goal.

Test: try the locked door without the key, then fetch the key and try
again. Also test `quit` and Ctrl + D at the prompt. Both must end the
game cleanly, without a sanitizer message. Ctrl + D ends the input
without a newline, so after the loop print one if `std::cin` has
failed. Otherwise the shell prompt appears on the `> ` line.

## Hints

- `room.exits.find(direction)` returns an iterator to a pair.
  `exit->first` is the direction and `exit->second` the `Room*`. Compare
  with `room.exits.end()` first.
- Do not use `room.exits[direction]` to look something up. It adds an
  exit that leads to `nullptr`.
- Erase an item from the room only after copying it into the bag.
  `erase` destroys the element, and the iterator `find` returned is
  invalid afterwards.
- `Room*` and `Room&` can both refer to the current room. Use the
  pointer where it has to change, and pass `*here` to functions that
  only describe it, so they take a `const Room&`.

## Common mistakes

| Symptom | Likely cause |
|---|---|
| a `go` crashes with a segmentation fault, or the sanitizer reports a `SEGV` | an exit leads to `nullptr`: `connect` is incomplete, or `[]` was used for a lookup |
| `describe` lists an exit you never made | a lookup with `exits[direction]` added it |
| a door works one way only | `connect` stores only one of the two pointers |
| `heap-use-after-free` at the start | rooms kept in a `std::vector<Room>`: a room reference taken before more rooms were added dangles once the vector grows |

## Ideas to extend it

- `drop ITEM`.
- Rooms that describe themselves differently on the second visit.
- A command `map` that lists the rooms visited so far.

Next is [Chapter 25, Inheritance](25-inheritance.html).
