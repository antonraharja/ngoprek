# 22. Lists — Homework solutions

The `.py` solution files are in `exercises/22/homework/solutions/`.

## Problem 1 — Favorite games

**Problem.** Print a numbered list of five games using `enumerate`.

**How to think about it.** `enumerate(games, 1)` gives a number,
starting at 1, and the game in each round of the loop. Unpack them
into two loop variables and print them in the shape `1. Minecraft`.

**Worked solution.**

```python
games = ["Minecraft", "Roblox", "Terraria", "Stardew Valley", "Hades"]

for number, name in enumerate(games, 1):
    print(f"{number}. {name}")
```

Output:

```text
1. Minecraft
2. Roblox
3. Terraria
4. Stardew Valley
5. Hades
```

**Common mistakes.**

- Leaving out the `1` and getting `0. Minecraft`. `enumerate` counts
  from 0 unless you give it a start.
- Swapping the loop variables: `for name, number in ...` prints
  `Minecraft. 1`. `enumerate` gives the number first.

## Problem 2 — Insert and remove

**Problem.** Five list changes, printing the list at the start and after
each one.

**How to think about it.** Each step is one method call or one `del`.
Pick the tool by what you know: the end of the list (`append`, `pop()`),
a position (`insert`, `pop(i)`), or a value (`remove`). Print after
every step so you can see each change.

**Worked solution.**

```python
fruits = ["apple", "banana", "cherry"]
print("Start:          ", fruits)

fruits.append("date")
print("After append:   ", fruits)

fruits.insert(0, "apricot")
print("After insert 0: ", fruits)

fruits.pop()
print("After pop:      ", fruits)

fruits.pop(1)
print("After pop 1:    ", fruits)

fruits.remove("cherry")
print("After remove:   ", fruits)
```

Output:

```text
Start:           ['apple', 'banana', 'cherry']
After append:    ['apple', 'banana', 'cherry', 'date']
After insert 0:  ['apricot', 'apple', 'banana', 'cherry', 'date']
After pop:       ['apricot', 'apple', 'banana', 'cherry']
After pop 1:     ['apricot', 'banana', 'cherry']
After remove:    ['apricot', 'banana']
```

Step 4 removes `apple`, not `banana`: after the insert, `apple` is at
position 1.

**Common mistakes.**

- Counting positions from the starting list. Every insert or removal
  moves the items after it, so read the positions from the list as it
  is *now*.
- Writing `fruits.remove(1)` to remove position 1. `remove` takes a
  value, so this looks for an item equal to the number `1` and stops
  with a `ValueError`. Use `pop(1)` or `del fruits[1]`.

## Challenge — Guest list

**Problem.** Build a list of guests with no repeats and no
not-invited names, then remove one guest.

**How to think about it.** Start with `guests = []`. For each name in
the requests there are two questions: is it already in `guests`, and
is it in `not_invited`? Append only when both answers are no, which is
`name not in guests and name not in not_invited`. The second time
`Keiko` comes, she is already in `guests`, so she is skipped.

**Worked solution.**

```python
requests = ["Keiko", "Budi", "Sari", "Keiko", "Rina", "Budi", "Tono"]
not_invited = ["Rina"]

guests = []
for name in requests:
    if name not in guests and name not in not_invited:
        guests.append(name)

print(guests)

guests.remove("Budi")
print(guests)
print("Guests:", len(guests))
```

Output:

```text
['Keiko', 'Budi', 'Sari', 'Tono']
['Keiko', 'Sari', 'Tono']
Guests: 3
```

**Common mistakes.**

- Using `or` instead of `and`. `name not in guests or name not in
  not_invited` is true for `Rina` the first time (she is not in
  `guests` yet), so she is added.
- Creating `guests = []` inside the loop. The list is emptied on every
  round, and only the last name is left.

## Done?

Continue with [Chapter 22a — More about lists](22a-more-about-lists.html).
