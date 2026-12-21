# 23. Dictionaries — Homework solutions

The `.py` solution files are in `exercises/23/homework/solutions/`.

## Problem 1 — Player record

**Problem.** Build a player dictionary, print the number of keys, then
every key and value.

**How to think about it.** Write the dictionary with one `key: value`
pair per line. `len(player)` counts the keys. A loop over
`player.items()` gives each key with its value; unpack them into two
loop variables and print both.

**Worked solution.**

```python
player = {
    "name": "Keiko",
    "class": "Mage",
    "level": 7,
    "alive": True,
}

print("Keys:", len(player))
for key, value in player.items():
    print(key, value)
```

Output:

```text
Keys: 4
name Keiko
class Mage
level 7
alive True
```

The pairs print in the order they were written.

**Common mistakes.**

- Writing `player.name` instead of `player["name"]`. A dictionary is
  read with square brackets; the dot form is for attributes of
  objects (Chapter 26), and here it stops with an `AttributeError`.
- Writing `player[name]` without quotes. Python then looks for a
  *variable* called `name`, and stops with a `NameError` if there is
  none.
- Forgetting a comma between two pairs. Python stops with a
  `SyntaxError` and points at the line after the missing comma.

## Problem 2 — Inventory weights

**Problem.** Add up the values of a dictionary, then list the heavy
items.

**How to think about it.** The total needs only the weights, so loop
over `inventory.values()` with a running total. The second part needs
both the name (to print it) and the weight (to compare it), so loop
over `inventory.items()`.

**Worked solution.**

```python
inventory = {
    "sword": 3.5,
    "shield": 5.0,
    "potion": 0.2,
    "map": 0.1,
    "coins": 0.05,
}

total = 0
for weight in inventory.values():
    total = total + weight

print(f"Total weight: {total:.2f}")

for item, weight in inventory.items():
    if weight > 1:
        print(item)
```

Output:

```text
Total weight: 8.85
sword
shield
```

`sum(inventory.values())` gives the same total in one call. The `:.2f`
format (Chapter 12) prints the total with exactly two decimals. With
other weights a sum of floats can end in a long tail, as `0.1 + 0.2`
gives `0.30000000000000004` (Chapter 13), and the format hides it.

**Common mistakes.**

- Looping `for weight in inventory:`. A loop over a dictionary gives
  the keys, so `weight` is `"sword"`, and `total + "sword"` stops with
  a `TypeError`.
- Looping `for i, weight in enumerate(inventory):`. `enumerate` gives a
  position and a key, so `weight` is again the item name, not its
  weight. Use `.values()` or `.items()`.

## Problem 3 — Safe lookup

**Problem.** `lookup(d, key)` returns the value, or `"(not found)"` if
the key is missing.

**How to think about it.** Check with `key in d` first. If the key is
there, return its value. If the function gets past that `if`, the key
is missing, so return the placeholder.

**Worked solution.**

```python
def lookup(d, key):
    if key in d:
        return d[key]
    return "(not found)"

player = {"name": "Keiko", "level": 7}

print(lookup(player, "name"))
print(lookup(player, "email"))

key = "level"
print(lookup(player, key))
```

Output:

```text
Keiko
(not found)
7
```

`.get` with a default does the same in one line:
`return d.get(key, "(not found)")`.

**Common mistakes.**

- Writing `if d[key]:` to check whether the key exists. When the key is
  missing, `d[key]` stops with a `KeyError` before the `if` can decide
  anything.
- Writing `if d.get(key):`. That is false for a missing key, but also
  for a key whose value is `0`, `False` or `""` (Chapter 17). A player
  with `"level": 0` would be reported as not found. `key in d` checks
  only whether the key exists.

## Challenge — Word count

**Problem.** Count how many times each word appears in a list.

**How to think about it.** Walk the list once, with an empty
dictionary `counts`. For each word there are two cases. If the word is
already a key, add 1 to its count. If not, this is the first time it
appears, so store it with the count 1.

**Worked solution.**

```python
words = ["apple", "banana", "apple", "cherry", "apple", "banana"]

counts = {}
for word in words:
    if word in counts:
        counts[word] = counts[word] + 1
    else:
        counts[word] = 1

for word, count in counts.items():
    print(word, count)
```

Output:

```text
apple 3
banana 2
cherry 1
```

`.get` with a default makes the two cases one line:
`counts[word] = counts.get(word, 0) + 1`. A word that is not a key yet
gives `0`, and `0 + 1` stores `1`.

**Common mistakes.**

- Writing only `counts[word] = counts[word] + 1`. The first time a
  word appears, `counts[word]` stops with a `KeyError`, because the key
  does not exist yet.
- Creating `counts = {}` inside the loop. The dictionary is emptied for
  every word, so at the end it holds only the last word, with the
  count 1.

## Done?

Next, [Chapter 24 — Working with lists](24-working-with-lists.html)
covers sorting, building lists from other lists, and removing items
safely. Chapter 25 splits a program across files with modules. After
that, the Part 5 project, a text adventure, uses functions, lists,
dictionaries and modules together.
