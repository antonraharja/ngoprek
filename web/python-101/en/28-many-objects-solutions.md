# 28. Many objects together — Homework solutions

Solution files are in `exercises/28/homework/solutions/`. Every file
starts with the provided `Hero` class:

```python
class Hero:
    def __init__(self, name, hp):
        self.name = name
        self.hp = hp
        self.max_hp = hp
```

Each code block below goes under that class.

## Problem 1 — A party of heroes

**Problem.** Build a list of three heroes and print each one.

**How to think about it.** Each `Hero(...)` call makes one object, and a
list can hold objects like any other value. A `for` loop then gives you
one hero at a time in the loop variable, and you read its attributes with
a dot.

**Worked solution.**

```python
party = [
    Hero("Ada", 100),
    Hero("Ben", 80),
    Hero("Cara", 120),
]

for h in party:
    print(f"{h.name}: {h.hp} HP")
```

Output:

```text
Ada: 100 HP
Ben: 80 HP
Cara: 120 HP
```

**Common mistakes.**

- Printing `h` instead of `h.name` and `h.hp`. `Hero` has no `__str__`,
  so that prints `<__main__.Hero object at 0x...>` (Chapter 26).
- Writing `Hero` instead of `h` inside the loop. `Hero.name` asks the
  class, which has no `name`; each object has its own.

## Problem 2 — Total HP

**Problem.** Add up everyone's HP.

**How to think about it.** This is the accumulate pattern from
Chapter 20: start a total at `0`, and add one value per turn of the loop.
The value is an attribute, `h.hp`, instead of a plain number.

**Worked solution.**

```python
party = [Hero("Ada", 100), Hero("Ben", 80), Hero("Cara", 120)]

total = 0
for h in party:
    total = total + h.hp
print(f"Team HP: {total}")
```

Output:

```text
Team HP: 300
```

**Common mistakes.**

- Setting `total = 0` inside the loop. It is reset on every turn, and the
  result is only the last hero's HP.
- Writing `sum(party)`. `sum` adds numbers, and the list holds heroes,
  so Python raises a `TypeError`.

## Problem 3 — Who is hurt?

**Problem.** Print every hero whose `hp` is below their `max_hp`.

**How to think about it.** At the start every hero has `hp == max_hp`, so
first change one. `party[1]` is the second hero object, and
`party[1].hp = 30` changes its attribute. Then the loop compares two
attributes of the same object.

**Worked solution.**

```python
party = [Hero("Ada", 100), Hero("Ben", 80), Hero("Cara", 120)]
party[1].hp = 30

for h in party:
    if h.hp < h.max_hp:
        print(f"{h.name} is hurt.")
```

Output:

```text
Ben is hurt.
```

**Common mistakes.**

- Writing `party[1] = 30`. That replaces the whole hero in the list with
  the number `30`, and the loop then fails with
  `AttributeError: 'int' object has no attribute 'hp'`.

## Problem 4 — Strongest hero

**Problem.** Find the hero with the most HP.

**How to think about it.** Accumulate a maximum: keep the best hero so
far in a variable, and replace it whenever a stronger one appears. Start
with the first hero, so there is always something to compare with.
Remember the whole hero, not only its HP, so you can print its name.

**Worked solution.**

```python
party = [Hero("Ada", 100), Hero("Ben", 80), Hero("Cara", 120)]

strongest = party[0]
for h in party:
    if h.hp > strongest.hp:
        strongest = h
print(f"Strongest: {strongest.name}")
```

Output:

```text
Strongest: Cara
```

**Common mistakes.**

- Starting `strongest` at `None` but leaving out the
  `strongest is None or` test from Chapter 20. On the first turn
  `strongest.hp` raises
  `AttributeError: 'NoneType' object has no attribute 'hp'`.
- Keeping only the highest number, `best = h.hp`. Then you know the HP
  but not whose it is.

## Challenge — A Party class

**Problem.** A `Party` class that owns its heroes and can remove the
fallen.

**How to think about it.** This is composition: a `Party` has a list of
heroes, created in `__init__` so every party has its own. Each method is
one of the loops you already wrote, now working on `self.heroes`.
`remove_fallen` must not remove while looping, so it builds a new list of
the heroes still standing and stores that in `self.heroes`.

**Worked solution.**

```python
class Party:
    def __init__(self):
        self.heroes = []

    def add(self, hero):
        self.heroes.append(hero)

    def total_hp(self):
        total = 0
        for h in self.heroes:
            total = total + h.hp
        return total

    def remove_fallen(self):
        standing = []
        for h in self.heroes:
            if h.hp > 0:
                standing.append(h)
        self.heroes = standing

    def names(self):
        result = []
        for h in self.heroes:
            result.append(h.name)
        return result


party = Party()
party.add(Hero("Ada", 100))
party.add(Hero("Ben", 80))
party.add(Hero("Cara", 120))
party.add(Hero("Dev", 60))

party.heroes[0].hp = 0
party.heroes[1].hp = 0

party.remove_fallen()
print(party.names())
print(party.total_hp())
```

Output:

```text
['Cara', 'Dev']
180
```

**Common mistakes.**

- Using `self.heroes.remove(h)` inside `for h in self.heroes`. With Ada
  and Ben both at `0` and next to each other, Ben is skipped and stays in
  the party (Chapter 28, "Removing objects: the loop trap").
- Building `standing` but forgetting `self.heroes = standing`. The new
  list is thrown away when the method ends.
- Writing `heroes = []` in the class body instead of `self.heroes = []`
  in `__init__`. Every party would then share one list (Chapter 27).

## Done?

You can manage a whole collection of objects, remove some safely, and
build an object out of others. Next, **Inheritance** lets one class build
on another, so shared code is written once.
