# 30. Designing a small class — Homework solutions

The `.py` solution files are in `exercises/30/homework/solutions/`.

## Problem 1 — Locked door

**Problem.** A `Door` that can never be open while locked.

**How to think about it.** Answer the three questions first. The door
*knows* its code, whether it is locked and whether it is open: three
attributes. It *can* unlock, lock, open, close and report. The rule is
"locked means closed". Two methods could break it: `open` (opening a
locked door) and `lock` (locking an open door). So those two check first
and return `False` when they refuse. Everything starts closed and locked,
which already follows the rule.

**Worked solution.**

```python
class Door:
    def __init__(self, code):
        self._code = code
        self._locked = True
        self._open = False

    def unlock(self, code):
        if code == self._code:
            self._locked = False
            return True
        return False

    def lock(self):
        if self._open:
            return False
        self._locked = True
        return True

    def open(self):
        if self._locked:
            return False
        self._open = True
        return True

    def close(self):
        self._open = False

    def is_open(self):
        return self._open


door = Door("1234")
print(door.open())
print(door.unlock("0000"))
print(door.unlock("1234"))
print(door.open())
print(door.lock())
door.close()
print(door.lock())
print(door.is_open())
```

Output:

```text
False
False
True
True
False
True
False
```

Line by line: opening while locked is refused, the wrong code is
refused, the right code works, the door opens, locking it while open is
refused, and after closing it, locking works, and the door is still
closed.

**Common mistakes.**

- Letting `lock()` lock an open door. The object then says it is both
  locked and open, which the rule forbids.
- Storing the open/closed state in an attribute named `open`. The
  attribute `self.open` then hides the `open` method on that object, and
  `door.open()` fails with `TypeError: 'bool' object is not callable`.
  Use `_open` for the attribute.

## Problem 2 — Clamped health

**Problem.** Health that always stays between `0` and `max_hp`.

**How to think about it.** Every change goes through `heal` or `damage`,
so each of them checks the limit after it changes the value. Both ignore
a negative `n`: `heal(-500)` would otherwise lower health below `0`
without ever reaching the check in `damage`. The parameter is called
`max_hp`, not `max`, so the built-in `max()` stays usable.

**Worked solution.**

```python
class Health:
    def __init__(self, max_hp):
        self.max_hp = max_hp
        self._hp = max_hp

    def heal(self, n):
        if n < 0:
            return
        self._hp = self._hp + n
        if self._hp > self.max_hp:
            self._hp = self.max_hp

    def damage(self, n):
        if n < 0:
            return
        self._hp = self._hp - n
        if self._hp < 0:
            self._hp = 0

    def get(self):
        return self._hp


h = Health(100)
h.damage(30)
print(h.get())
h.heal(1000)
print(h.get())
h.damage(9999)
print(h.get())
```

Output:

```text
70
100
0
```

**Common mistakes.**

- Checking the limit before changing the value instead of after. The
  check then tests the old value, and health can still pass `max_hp`.
- Naming the parameter `max`. It works here, but inside `__init__` the
  name `max` no longer means the built-in function.

## Problem 3 — Light switch

**Problem.** A switch that `toggle()` flips between on and off.

**How to think about it.** The switch knows one thing, whether it is on:
a boolean. Flipping a boolean is `not` (Chapter 17): `not False` is
`True`, and `not True` is `False`. So `toggle` is one line, and no `if` is
needed.

**Worked solution.**

```python
class Switch:
    def __init__(self):
        self._on = False

    def toggle(self):
        self._on = not self._on

    def is_on(self):
        return self._on


s = Switch()
print(s.is_on())
s.toggle()
print(s.is_on())
s.toggle()
print(s.is_on())
```

Output:

```text
False
True
False
```

**Common mistakes.**

- Writing `self._on = True` in `toggle`. The switch then turns on but
  never off again.
- Writing `not self._on` alone, without `self._on =` in front. That
  computes the flipped value and throws it away.

## Challenge — Stack with a guard

**Problem.** The Chapter 26 `Stack`, redesigned so `pop()` and `peek()`
never crash.

**How to think about it.** `list.pop()` on an empty list raises an
`IndexError`, and so does `self._items[-1]`. The rule to protect is "never
crash", so both methods check for an empty stack first and return `None`.
That check is needed twice, so it becomes its own method, `is_empty()`,
which outside code can use too.

**Worked solution.**

```python
class Stack:
    def __init__(self):
        self._items = []

    def push(self, v):
        self._items.append(v)

    def is_empty(self):
        return len(self._items) == 0

    def pop(self):
        if self.is_empty():
            return None
        return self._items.pop()

    def peek(self):
        if self.is_empty():
            return None
        return self._items[-1]

    def size(self):
        return len(self._items)


s = Stack()
s.push("a")
s.push("b")
print(s.pop())
print(s.pop())
print(s.pop())
print(s.peek())
print(s.size())
```

Output:

```text
b
a
None
None
0
```

**Common mistakes.**

- Guarding `pop` but forgetting `peek`. `peek()` on an empty stack still
  raises `IndexError: list index out of range`.
- Writing `if self.is_empty:` without brackets. A method without brackets
  is not called; the method itself counts as true, so `pop` always
  returns `None`.

## Done?

That is the end of Part 6. You can build classes, make many instances,
inherit, override, and design a class that protects its own data. Part 6
has two mini-projects: Inventory and Monster Battle, both
built from cooperating objects.
