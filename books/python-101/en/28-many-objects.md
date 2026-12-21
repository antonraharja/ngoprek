# 28. Many objects together

Chapters 26 and 27 worked with one or two objects at a time. Games have
many: a party of characters, a swarm of enemies, a field of coins. This
chapter combines a class (Chapter 26) and a list (Chapter 22) into the
everyday pattern of *a list of objects*. It also shows how to remove
objects from a list safely, and how one object can hold others.

## A class to make many of

A small `Critter` class with two methods:

```python
class Critter:
    def __init__(self, name, energy):
        self.name = name
        self.energy = energy

    def play(self):
        self.energy = self.energy - 1
        print(f"{self.name} plays. Energy: {self.energy}")

    def is_tired(self):
        return self.energy <= 0
```

## Put the objects in a list

Each `Critter(...)` call returns a new instance. Store several in a list,
like any other value:

```python
critters = [
    Critter("Spark", 3),
    Critter("Bolt", 2),
    Critter("Nova", 1),
]
```

`critters` is a normal list. What is new is that each item is an object
with its own attributes and methods.

## Loop and call a method on each

Walk the list with a `for` loop and call a method on each object. Each
one works on its own data:

```python
for c in critters:
    c.play()
```

Output:

```text
Spark plays. Energy: 2
Bolt plays. Energy: 1
Nova plays. Energy: 0
```

One loop, three objects, three separate energies. Keep a collection, act
on it as a group, and let each object track itself.

::: try-this
Open `exercises/28/01-critters.py`. It builds the list and makes each
critter play once. Add a second loop so each plays again, and watch the
energies drop.
:::

## Counting objects

Every loop pattern from Chapter 20 works on a list of objects. Count how
many critters are tired after the one round above:

```python
tired = 0
for c in critters:
    if c.is_tired():
        tired = tired + 1
print(f"Tired critters: {tired}")
```

Output:

```text
Tired critters: 1
```

The `if` calls a method, `c.is_tired()`, instead of testing a plain
value, but the count pattern is the same.

## Adding objects

`append` (Chapter 22) adds an object to the list, just like a number:

```python
critters.append(Critter("Zip", 5))
print(len(critters))
```

Output:

```text
4
```

## Removing objects: the loop trap

In a game, objects leave all the time: an enemy is defeated, a coin is
collected. The obvious code looks right but is wrong. Here two tired
critters come first in the list:

```python
critters = [Critter("Spark", 0), Critter("Bolt", 0), Critter("Nova", 2)]
for c in critters:
    if c.is_tired():
        critters.remove(c)
print([c.name for c in critters])
```

Output:

```text
['Bolt', 'Nova']
```

The last line builds a list of the names with a list comprehension
(Chapter 24). Bolt is tired but still in the list. The loop walks the list by
position. In the first turn it looks at position 0, Spark, and removes
it. Everything moves up one place: Bolt is now at position 0, Nova at 1.
The second turn looks at position 1, which is Nova, so Bolt is skipped.
Python shows no error; the result is just wrong.

Rule: do not remove items from a list while a `for` loop walks that same
list. There are two safe ways.

**Build a new list** of the objects to keep, then use it in place of the
old one (Chapter 24):

```python
awake = []
for c in critters:
    if not c.is_tired():
        awake.append(c)
critters = awake
```

The same in one line, with a comprehension from Chapter 24:

```python
critters = [c for c in critters if not c.is_tired()]
```

**Loop over a copy.** `critters[:]` (Chapter 22a) is a copy of the list.
The loop walks the copy, so removing from the original does not disturb
it:

```python
for c in critters[:]:
    if c.is_tired():
        critters.remove(c)
```

Both give `['Nova']`. Building a new list is the usual choice in games.

::: try-this
Open `exercises/28/02-remove-tired.py` and run it. It runs the buggy loop
and both fixes. Add a fourth critter, `Zip`, with energy `0`, at the end
of `make_critters()`, and check which parts still give the right answer.
:::

## One object holding others

An object's attribute can be a list of other objects. A `Team` owns its
critters:

```python
class Team:
    def __init__(self, name):
        self.name = name
        self.critters = []

    def add(self, critter):
        self.critters.append(critter)

    def play_all(self):
        for c in self.critters:
            c.play()

    def remove_tired(self):
        awake = []
        for c in self.critters:
            if not c.is_tired():
                awake.append(c)
        self.critters = awake

    def size(self):
        return len(self.critters)


team = Team("Sparks")
team.add(Critter("Spark", 3))
team.add(Critter("Bolt", 2))
team.add(Critter("Nova", 1))

team.play_all()
team.remove_tired()
print(f"{team.name} has {team.size()} critters left.")
```

Output:

```text
Spark plays. Energy: 2
Bolt plays. Energy: 1
Nova plays. Energy: 0
Sparks has 2 critters left.
```

This is called **composition**: a big object is built from smaller ones.
A team *has* critters; an inventory *has* items; a game level *has*
enemies and coins. The rest of the program talks to the `Team`, and the
`Team` deals with its list. The list is created in `__init__`, so every
team gets its own (Chapter 27).

::: try-this
Open `exercises/28/03-team.py`. Add a method `rest_all(self)` that adds
`2` to every critter's energy. Call it before `remove_tired()` and check
how many critters are left.
:::

## Homework

Homework files are in `exercises/28/homework/`. Each starter has a small
`Hero` class with `name`, `hp` and `max_hp` at the top.

::: homework
### Problem 1 — A party of heroes

Open `exercises/28/homework/01-party.py`. Create a list of three heroes
with different names and hit points, then loop over the list and print
each one's name and HP on its own line.

### Problem 2 — Total HP

Open `exercises/28/homework/02-total-hp.py`. Create the same party, use
the accumulate pattern to add up everyone's HP, and print the team total.

### Problem 3 — Who is hurt?

Open `exercises/28/homework/03-who-is-hurt.py`. Create a party, lower one
hero's `hp` so that someone is hurt, then loop over the party and print
every hero whose `hp` is below `max_hp`.

### Problem 4 — Strongest hero

Open `exercises/28/homework/04-strongest.py`. Loop over the party and
print the name of the hero with the most HP. Remember the best hero so
far, and replace it when you find a stronger one.

### Challenge — A Party class

Open `exercises/28/homework/05-party-class.py`. Build a `Party` class
that owns a list of heroes, with `add(hero)`, `total_hp()`,
`remove_fallen()` (removes every hero whose `hp` is `0`) and `names()`.
Add four heroes, set the first two heroes in the list to `0` HP, then
remove the fallen and print the names and the total HP.
:::

Stuck or finished? Open the
[homework solutions page](28-many-objects-solutions.html).
