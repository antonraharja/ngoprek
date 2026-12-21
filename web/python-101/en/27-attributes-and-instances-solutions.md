# 27. Attributes and instances — Homework solutions

The `.py` solution files are in `exercises/27/homework/solutions/`.

## Problem 1 — Point class with move

**Problem.** A `Point` class with `__init__`, `distance`, and `move`.

**How to think about it.** Start from the chapter's `Point` class. `move`
changes the object, so it assigns to `self.x` and `self.y` and returns
nothing. After the move, `distance` reads the new values, because it
always reads the attributes at the moment it is called.

**Worked solution.**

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

    def move(self, dx, dy):
        self.x = self.x + dx
        self.y = self.y + dy


a = Point(0, 0)
b = Point(3, 4)
print(a.distance(b))

a.move(1, 1)
print(a.x, a.y)
print(a.distance(b))
```

Output:

```text
5.0
1 1
3.605551275463989
```

After the move, the gaps are `2` and `3`, and the square root of
`2 * 2 + 3 * 3 = 13` is about `3.6056`. Use `round(a.distance(b), 2)`
(Chapter 13) if you want fewer digits.

**Common mistakes.**

- Forgetting `self` on `move`. The call fails with
  `TypeError: Point.move() takes 2 positional arguments but 3 were given`:
  Python passed the object plus your two numbers.
- Writing `x = x + dx` instead of `self.x = self.x + dx`. That changes a
  local variable inside `move`, and the point does not move.

## Problem 2 — Character class

**Problem.** A `Character` with damage, healing and a `report` method.

**How to think about it.** Every change to `hp` goes through a method, so
the limits are checked in one place: `take_damage` stops at `0`, `heal`
stops at `max_hp`. `max_hp` is saved in `__init__` from the starting
`hp`, because `hp` itself changes later. `report` only reads the
attributes and can call another method, `self.is_alive()`.

**Worked solution.**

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

    def report(self):
        print(f"{self.name}: {self.hp} / {self.max_hp} HP (alive: {self.is_alive()})")


c = Character("Keiko", 100)
c.report()
c.take_damage(30)
c.report()
c.take_damage(80)
c.report()
c.heal(20)
c.report()
```

Output:

```text
Keiko: 100 / 100 HP (alive: True)
Keiko: 70 / 100 HP (alive: True)
Keiko: 0 / 100 HP (alive: False)
Keiko: 20 / 100 HP (alive: True)
```

**Common mistakes.**

- Leaving out the two `if` checks. `hp` then goes to `-10` after the
  second hit.
- Writing `is_alive()` instead of `self.is_alive()` inside `report`.
  `is_alive` is a method, not a normal function, so Python raises
  `NameError: name 'is_alive' is not defined. Did you mean: 'self.is_alive'?`
  The hint at the end of the message is the fix.

## Problem 3 — Rectangle class

**Problem.** A `Rectangle` with `area` and `perimeter`.

**How to think about it.** A rectangle needs only its width and height;
everything else is computed from them. So `__init__` stores two
attributes, and the two methods return a calculation instead of storing
more data. The perimeter is the four sides added up:
`w + h + w + h`, which is `2 * (w + h)`.

**Worked solution.**

```python
class Rectangle:
    def __init__(self, w, h):
        self.w = w
        self.h = h

    def area(self):
        return self.w * self.h

    def perimeter(self):
        return 2 * (self.w + self.h)


r1 = Rectangle(3, 4)
r2 = Rectangle(10, 2)

print(r1.area())
print(r1.perimeter())
print(r2.area())
print(r2.perimeter())
```

Output:

```text
12
14
20
24
```

**Common mistakes.**

- Writing `2 * self.w + self.h`. Multiplication goes first
  (Chapter 13), so this is not the perimeter; the brackets are needed.
- Printing inside `area` instead of returning. Then
  `print(r1.area())` prints the number and then `None`.

## Challenge — A copy, not a second name

**Problem.** Show the difference between `q = p` and `r = p.copy()`.

**How to think about it.** Only calling the class creates a new object.
`q = p` calls nothing, so `q` is just another name for the same point.
`copy()` must therefore call `Point(...)` with the current values and
return the result. `is` then tells you which names share an object.

**Worked solution.**

```python
class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y

    def copy(self):
        return Point(self.x, self.y)


p = Point(1, 2)
q = p
q.x = 10
print(p.x, q.x)

r = p.copy()
r.x = 20
print(p.x, r.x)

print(p is q)
print(p is r)

# q = p creates no object: p and q are two names for one Point.
# copy() calls Point(...), which creates a second, separate Point.
```

Output:

```text
10 10
10 20
True
False
```

Changing `q.x` changed `p.x`, because they are one object. Changing
`r.x` left `p` at `10`, because `r` is a new object.

**Common mistakes.**

- Writing `return self` in `copy`. That hands back the same object, so
  `r` behaves exactly like `q`.
- Expecting the copy to follow later changes: `p.copy()` copies the
  values at that moment; changes to `p` afterwards do not reach `r`.

## A related mistake: a list in the class body

A list written in the class body is a class attribute, so every instance
shares it (Chapter 27, "The shared list trap"):

```python
class Bag:
    items = []

    def add(self, item):
        self.items.append(item)


mine = Bag()
yours = Bag()
mine.add("sword")
print(yours.items)
```

Output:

```text
['sword']
```

Create the list in `__init__` with `self.items = []` so each bag has its
own.

## Done?

You know how instances keep their own attributes, what a class attribute
is, and that `b = a` gives a second name, not a copy. The next chapter,
**Many objects together**, puts many instances in a list and lets one
object hold others.
