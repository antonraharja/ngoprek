# 26. Classes and objects — Homework solutions

The `.py` solution files are in `exercises/26/homework/solutions/`.

## Problem 1 — Counter object

**Problem.** A `Counter` class with `inc`, `get`, and `reset` methods.

**How to think about it.** The object keeps its state in one attribute,
`self.count`, which `__init__` sets to `0`. Each method either changes
that attribute (`inc`, `reset`) or returns it (`get`). Python passes the
object as `self` when you call a method on it, so every method starts
with `self`.

**Worked solution.**

```python
class Counter:
    def __init__(self):
        self.count = 0

    def inc(self):
        self.count = self.count + 1

    def get(self):
        return self.count

    def reset(self):
        self.count = 0


counter = Counter()
print(counter.get())
counter.inc()
print(counter.get())
counter.inc()
print(counter.get())
counter.inc()
print(counter.get())
counter.reset()
print(counter.get())
```

Output:

```text
0
1
2
3
0
```

**Common mistakes.**

- Forgetting `self` as the first parameter of a method. The call then
  fails with `TypeError: Counter.inc() takes 0 positional arguments but 1
  was given`.
- Writing `count = 0` in `__init__` instead of `self.count = 0`. That is
  a normal variable that disappears when `__init__` ends, so `get()`
  fails with an `AttributeError`.
- Writing `print(counter.get)` without brackets. That prints a
  description of the method instead of calling it.

## Problem 2 — Dog with bark

**Problem.** Two `Dog` objects with their own names, each with `bark()`
and `__str__()`.

**How to think about it.** Each `Dog(name)` call creates a separate
object with its own `self.name`. The method code is written once in the
class, but `self` is a different object on each call, so each dog prints
its own name. `__str__` builds the text from the same attribute and
returns it; `print()` calls it.

**Worked solution.**

```python
class Dog:
    def __init__(self, name):
        self.name = name

    def bark(self):
        print(f"{self.name}: Woof!")

    def __str__(self):
        return f"{self.name} the dog"


rex = Dog("Rex")
lassie = Dog("Lassie")

rex.bark()
lassie.bark()
print(rex)
print(lassie)
```

Output:

```text
Rex: Woof!
Lassie: Woof!
Rex the dog
Lassie the dog
```

**Common mistakes.**

- Using a global variable `name` inside `bark` instead of `self.name`.
  Both dogs would then print the same name.
- Printing inside `__str__` instead of returning the text. `print(rex)`
  then fails with `TypeError: __str__ returned non-string (type
  NoneType)`.

## Problem 3 — Calculator object

**Problem.** A `Calculator` object with arithmetic methods that change a
stored value.

**How to think about it.** The value must survive from one call to the
next, so it lives in an attribute, `self.value`, not in a local variable.
Each arithmetic method reads `self.value`, computes the new number, and
stores it back. `show` only reads it.

**Worked solution.**

```python
class Calculator:
    def __init__(self):
        self.value = 0

    def add(self, n):
        self.value = self.value + n

    def sub(self, n):
        self.value = self.value - n

    def mul(self, n):
        self.value = self.value * n

    def show(self):
        print(f"Value: {self.value}")


calc = Calculator()
calc.add(10)
calc.show()
calc.mul(3)
calc.show()
calc.sub(5)
calc.show()
```

Output:

```text
Value: 10
Value: 30
Value: 25
```

**Common mistakes.**

- Writing `value = self.value + n` without `self.` on the left. That
  makes a local variable; the stored value never changes and every
  `show()` prints `Value: 0`.
- Returning the new value from each method instead of storing it in
  `self.value`. The problem asks for the object to remember it.

## Challenge — Stack

**Problem.** A stack with `push`, `pop`, `peek`, and `size`.

**How to think about it.** A list already does most of the work. Pick
one end of the list as the top of the stack. The end is the easy choice:
`append(v)` adds there, and `pop()` without an index removes from there
and returns the value. `peek` reads the last item, `self.items[-1]`, but
must check first that there is one. `size` is `len(self.items)`.

**Worked solution.**

```python
class Stack:
    def __init__(self):
        self.items = []

    def push(self, v):
        self.items.append(v)

    def pop(self):
        return self.items.pop()

    def peek(self):
        if len(self.items) == 0:
            return None
        return self.items[-1]

    def size(self):
        return len(self.items)


stack = Stack()
stack.push("a")
stack.push("b")
stack.push("c")
print(stack.size())
print(stack.peek())
print(stack.pop())
print(stack.pop())
print(stack.size())
```

Output:

```text
3
c
c
b
1
```

`"c"` went on last, so it comes off first.

**Common mistakes.**

- Calling `self.items.pop(0)`. That removes from the *front*, so the
  first value in comes out first. That is a queue, not a stack.
- Not checking for an empty stack in `peek`. `self.items[-1]` on an empty
  list raises an `IndexError`. This `pop()` has the same problem;
  Chapter 30 fixes it.
- Forgetting `return` in `pop` or `peek`. A function without `return`
  gives back `None` (Chapter 21).

## Done?

The next chapter looks closer at attributes: what each instance keeps
for itself, what all instances of a class share, and when two names point
to the same object.
