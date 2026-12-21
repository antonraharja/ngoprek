# 23. Dictionaries

A list finds a value by its position: `fruits[0]`, `fruits[1]`. Often
a name is more useful than a number. A player has a name, a level and
HP, and the code is easier to read as `player["hp"]` than as
`player[2]`. A **dictionary** stores values under names, so you look
them up the way you look up a word in a real dictionary.

## Creating a dictionary

Write `key: value` pairs in curly braces, with commas between them:

```python
player = {
    "name": "Keiko",
    "level": 7,
    "hp": 95,
    "alive": True,
}
```

Each **key** (`"name"`, `"level"`, ...) is the name you look up. Each
key has one **value** (`"Keiko"`, `7`, ...). A key appears only once in
a dictionary. Writing one pair per line, with a comma after the last
one too, makes it easy to add a line later.

`{}` is an empty dictionary.

## Reading a value

Put the key in square brackets:

```python
print(player["name"])
print(player["level"])

field = "hp"
print(player[field])
```

Output:

```text
Keiko
7
95
```

The key can be held in a variable, as `field` is here. Note the
quotes: `player["name"]` uses the key `"name"`, while `player[name]`
would use whatever text the *variable* `name` holds.

Reading a key that is not in the dictionary stops the program.
`exercises/23/04-key-error.py` reads a key `"email"` that does not
exist:

```python
guest = {"name": "Keiko", "level": 7}
print(guest["email"])
```

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/23/04-key-error.py", line 8, in <module>
    print(guest["email"])
          ~~~~~^^^^^^^^^
KeyError: 'email'
```

On Windows the path starts with `C:\Workspace\Python\` instead, with
`\` between folders. The last line names the missing key. Keys are
case-sensitive: `"Name"` is a different key from `"name"`.

## Adding, changing and removing

Assigning to a key that does not exist adds it. Assigning to a key
that exists replaces its value. `del` removes a key and its value:

```python
player["mana"] = 30
player["hp"] = 100
del player["alive"]
print(player)
```

Output:

```text
{'name': 'Keiko', 'level': 7, 'hp': 100, 'mana': 30}
```

## Checking for a key: `in` and `.get`

`key in player` is `True` if the dictionary has that key. Check before
reading, and the `KeyError` cannot happen:

```python
if "email" in player:
    print(player["email"])
else:
    print("No email on file.")
```

Output:

```text
No email on file.
```

`.get(key)` does the check for you: it gives the value if the key
exists, and `None` if it does not. A second argument is the value to
give instead of `None`:

```python
print(player.get("name"))
print(player.get("email"))
print(player.get("email", "n/a"))
```

Output:

```text
Keiko
None
n/a
```

## Looping over a dictionary

A `for` loop over a dictionary gives its keys, in the order they were
added. `len` gives the number of keys:

```python
player = {"name": "Keiko", "level": 7, "hp": 100}

print(len(player))
for key in player:
    print(key, player[key])
```

Output:

```text
3
name Keiko
level 7
hp 100
```

Three methods give a dictionary's contents in other shapes:

- `player.keys()` gives the keys.
- `player.values()` gives the values, without the keys.
- `player.items()` gives each key with its value, as a pair. The loop
  unpacks each pair into two variables (unpacking is in Chapter 21a).

```python
for value in player.values():
    print(value)

for key, value in player.items():
    print(f"{key} = {value}")
```

Output:

```text
Keiko
7
100
name = Keiko
level = 7
hp = 100
```

::: warn
Do not add or remove keys while a loop goes over the same dictionary.
Python stops with `RuntimeError: dictionary changed size during
iteration`. Changing the value of an existing key is fine.
:::

::: try-this
Open `exercises/23/01-dict.py` and run it. Add a key `"gold"` with a
value of your choice, change the level, and run it again. Then change
the last loop so it prints only the values.

Then run `exercises/23/04-key-error.py` to see the error, and change
its last line to use `.get` with a default.
:::

## Keys that are numbers

Keys do not have to be strings. Numbers work too:

```python
rooms = {1: "Forest Path", 2: "Clearing", 3: "Cave Entrance"}
print(rooms[2])
```

Output:

```text
Clearing
```

`rooms[2]` here means "the value under the key `2`", not position 2.
The keys can be any whole numbers, in any order, with gaps. `1` and
`"1"` are different keys: `rooms["1"]` gives a `KeyError`.

## Dictionaries inside dictionaries

A value can be any value, including a list or another dictionary:

```python
player = {
    "name": "Keiko",
    "position": {"x": 0, "y": 5},
    "inventory": ["sword", "potion", "map"],
}

print(player["position"]["x"])
print(player["inventory"][0])
```

Output:

```text
0
sword
```

Read `player["position"]["x"]` from left to right:
`player["position"]` is the dictionary `{"x": 0, "y": 5}`, and `["x"]`
reads `0` from it.

::: try-this
Open `exercises/23/02-nested.py` and run it. Add a key `"z"` to the
position, and print the last item of the inventory.
:::

## A list of dictionaries

A list can hold dictionaries: one dictionary per player, per enemy, or
per item. This is the usual shape for a leaderboard:

```python
leaderboard = [
    {"name": "Keiko", "score": 120},
    {"name": "Budi", "score": 95},
    {"name": "Sari", "score": 140},
]

for number, entry in enumerate(leaderboard, 1):
    print(f"{number}. {entry['name']}: {entry['score']}")
```

Output:

```text
1. Keiko: 120
2. Budi: 95
3. Sari: 140
```

Each round, `entry` is one dictionary. Inside the f-string the keys
use single quotes, because the f-string itself uses double quotes.

::: try-this
Open `exercises/23/03-mixed.py` and run it. Add a fourth player, and
add a loop that prints only the players with a score above 100.
:::

## A dictionary of dictionaries

The Part 5 project stores a game world as a dictionary of rooms. The
key is a room number, and each value is a dictionary that describes
the room. A room's `"exits"` is again a dictionary, from a direction
to the number of the room it leads to:

```python
rooms = {
    1: {"name": "Forest Path", "exits": {"north": 2}},
    2: {"name": "Clearing", "exits": {"south": 1, "east": 3}},
    3: {"name": "Cave Entrance", "exits": {"west": 2}},
}

current = 1
print("You are at:", rooms[current]["name"])

current = rooms[current]["exits"]["north"]
print("You go north to:", rooms[current]["name"])
```

Output:

```text
You are at: Forest Path
You go north to: Clearing
```

`rooms[current]["exits"]["north"]` reads three levels: the room, its
exits, and the exit north, which is `2`. Storing `2` in `current`
moves the player.

::: try-this
Open `exercises/23/05-rooms.py` and run it. Add a room 4, `"Hidden
Lake"`, with an exit `"south"` back to room 3, and give room 3 an exit
`"north"` to room 4. Then add lines that walk from the clearing to the
lake.
:::

## Homework

::: homework
### Problem 1 — Player record

Open `exercises/23/homework/01-player-record.py`. Build a player
dictionary with at least these four keys: `"name"` (string), `"class"`
(string), `"level"` (number), `"alive"` (`True` or `False`). Print the
number of keys, then print every key and value, one pair per line.

### Problem 2 — Inventory weights

Open `exercises/23/homework/02-inventory-weights.py`. A dictionary
maps item names to weights. Print the total weight with two decimals,
then the name of every item that weighs more than 1.

### Problem 3 — Safe lookup

Open `exercises/23/homework/03-safe-lookup.py`. Write a function
`lookup(d, key)` that returns the value if the key exists, else the
string `"(not found)"`. Test it with three calls: one that finds the
key, one that does not, and one where the key is held in a variable.

### Challenge — Word count

Open `exercises/23/homework/04-word-frequency.py`. Given a list of
words, some repeated, build a dictionary that maps each different word
to the number of times it appears. Print one word and its count per
line.
:::

Stuck or finished? Open the
[homework solutions page](23-dictionaries-solutions.html).
