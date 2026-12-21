# 27. Attributes and instances

Chapter 26 built classes with `__init__`, `self`, methods and attributes.
This chapter looks at what happens when there are several instances: what
each one keeps for itself, what they share, and when two variables hold
the very same object.

## A method that uses two objects

A method can take another object of the same class as a parameter. Here
is a `Point` with a `distance` method. It uses `math.sqrt` from
Chapter 13:

```python
import math


class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y

    def distance(self, other):
        dx = self.x - other.x
        dy = self.y - other.y
        return math.sqrt(dx * dx + dy * dy)


a = Point(0, 0)
b = Point(3, 4)
print(a.distance(b))
```

Output:

```text
5.0
```

In `a.distance(b)`, Python sets `self` to `a`, and you pass `b` as
`other`. Inside the method, `self.x` is `a`'s x and `other.x` is `b`'s x.
Both points were made by the same class, but each has its own `x` and
`y`.

::: try-this
Open `exercises/27/01-point.py`. Add a method `describe(self)` that
prints the point as `Point at (x, y)`, with the real numbers. Call it on
`a` and on `b`.
:::

## Each instance has its own attributes

Every call to the class creates a new, separate object. Changing an
attribute on one instance does not touch the others:

```python
class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y


a = Point(1, 2)
b = Point(1, 2)
b.x = 99
print(a.x, b.x)
```

Output:

```text
1 99
```

`a` and `b` started with the same numbers, but they are two objects.
`b.x = 99` changes only `b`.

## `b = a` is not a copy

Chapter 22a showed that assigning a list to a second variable does not
copy it. Objects behave the same way. Continue the program above: `c = a`
makes `c` a second name for the object `a` already names:

```python
c = a
c.x = 50
print(a.x, c.x)
print(a is c)
print(a is b)
```

Output:

```text
50 50
True
False
```

Chapter 17 used `is` with `None`. In general, `is` asks whether two
names point to the very same object. `a is c` is `True`: one object, two names, so a change through `c` shows
through `a`. `a is b` is `False`: two objects that happen to look alike.
To get a second, separate point, call the class again: `Point(a.x, a.y)`.

The same happens when you pass an object to a function. The parameter is
another name for your object, so a change made inside the function stays.

These lines are in `exercises/27/03-same-object.py`.

## A second class: Character

Here is a class with three attributes and three methods. The methods keep
`hp` between `0` and `max_hp`:

```python
class Character:
    def __init__(self, name, hp):
        self.name = name
        self.hp = hp
        self.max_hp = hp

    def take_damage(self, amount):
        self.hp = self.hp - amount
        if self.hp < 0:
            self.hp = 0

    def heal(self, amount):
        self.hp = self.hp + amount
        if self.hp > self.max_hp:
            self.hp = self.max_hp

    def is_alive(self):
        return self.hp > 0


c = Character("Keiko", 100)
c.take_damage(30)
print(c.hp)
c.heal(50)
print(c.hp)
print(c.is_alive())
```

Output:

```text
70
100
True
```

`heal(50)` would bring `hp` to `120`, but the `if` stops it at `max_hp`.
Each `Character(...)` gets its own `name`, `hp` and `max_hp`. The methods
are written once, in the class, and every instance uses them.

::: try-this
Open `exercises/27/02-character.py`. Create a second character, `Bo`,
with `40` hp, and damage Bo by `50`. Print both characters' `hp` and
`is_alive()`. Check that Keiko did not change.
:::

## Class attributes: shared by every instance

So far every attribute was set on `self` in `__init__`. Those are
**instance attributes**: each object has its own.

A variable written directly in the class body, outside any method, is a
**class attribute**. It belongs to the class, and every instance can read
it:

```python
class Character:
    max_level = 99

    def __init__(self, name):
        self.name = name
        self.level = 1


a = Character("Ada")
b = Character("Ben")
print(a.max_level, b.max_level, Character.max_level)

a.max_level = 5
print(a.max_level, b.max_level, Character.max_level)
```

Output:

```text
99 99 99
5 99 99
```

When Python looks up `a.max_level`, it checks the object first, then the
class. The assignment `a.max_level = 5` does not change the class
attribute. It creates a new instance attribute on `a` only, which hides
the class one for `a`. `b` still reads `99` from the class.

A class attribute is fine for a value that is the same for every object
and never changes, like `max_level`.

### The shared list trap

A list in the class body is a real problem. Changing a list with
`append` does not assign anything, so no instance attribute is created.
Every instance changes the one list that belongs to the class:

```python
class Team:
    members = []

    def __init__(self, name):
        self.name = name

    def add(self, person):
        self.members.append(person)


red = Team("Red")
blue = Team("Blue")
red.add("Ada")
blue.add("Ben")
print(red.members)
print(blue.members)
```

Output:

```text
['Ada', 'Ben']
['Ada', 'Ben']
```

Both teams show both people, because `red.members` and `blue.members`
are the same list. The fix is to create the list in `__init__`, so each
team gets its own:

```python
    def __init__(self, name):
        self.name = name
        self.members = []
```

With that change, and `members = []` removed from the class body, the
program prints `['Ada']` and then `['Ben']`. Rule: anything that belongs
to one object, and lists most of all, is set on `self` in `__init__`.

::: try-this
Open `exercises/27/04-shared-list.py` and run it. Fix the bug as
described above and run it again.
:::

## Dictionary or class?

A dictionary can hold the same data as a simple object:

```python
hero = {"name": "Keiko", "hp": 100}
```

```python
class Hero:
    def __init__(self, name, hp):
        self.name = name
        self.hp = hp


hero = Hero("Keiko", 100)
```

| | Dictionary | Class |
|---|---|---|
| Read a value | `hero["hp"]` | `hero.hp` |
| Functions that work on it | Separate, the data is passed in | Methods, inside the class |
| A misspelled name when reading | `KeyError: 'hpp'` | `AttributeError: 'Hero' object has no attribute 'hpp'. Did you mean: 'hp'?` |
| Making many alike | Write each dictionary out | Call `Hero(...)` |
| Good for | Looking things up by key: prices, scores per name | Things with the same attributes and their own behavior: heroes, enemies, coins |

Both are fine tools. When you find yourself writing several functions
that all take the same kind of dictionary, a class is usually the better
fit.

## Homework

::: homework
### Problem 1 — Point class with move

Open `exercises/27/homework/01-point.py`. Build a `Point` class with
`distance(other)` as above, plus a `move(dx, dy)` method that adds `dx`
to `x` and `dy` to `y`. Create `Point(0, 0)` and `Point(3, 4)`, print
the distance, move the first point by `(1, 1)`, print its position, then
print the distance again.

### Problem 2 — Character class

Open `exercises/27/homework/02-character.py`. Build the `Character`
class with `__init__(name, hp)`, `take_damage(amount)`, `heal(amount)`,
and `is_alive()`. Add a `report()` method that prints the name, current
HP, maximum HP and whether the character is alive. Walk through a small
fight: report, damage 30, report, damage 80, report, heal 20, report.

### Problem 3 — Rectangle class

Open `exercises/27/homework/03-rectangle.py`. Build a `Rectangle`
class with `__init__(w, h)`, `area()`, and `perimeter()`. Test it with
two rectangles of different sizes.

### Challenge — A copy, not a second name

Open `exercises/27/homework/04-copy-point.py`. Build a `Point` with a
`copy()` method that returns a new `Point` with the same `x` and `y`.
Show the difference between `q = p` and `r = p.copy()`: change `x`
through each name and print what happens to `p`. Print `p is q` and
`p is r`, and explain the results in a comment.
:::

Stuck or finished? Open the
[homework solutions page](27-attributes-and-instances-solutions.html).
