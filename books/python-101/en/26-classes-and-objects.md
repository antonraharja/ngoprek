# 26. Classes and objects

You have already used objects. A string is an object, and so is a list.
`"keiko".upper()` and `scores.append(10)` call **methods**: functions that
belong to the value before the dot. This chapter shows how to make your
own kind of object, with its own data and its own methods.

## Data and functions, the long way

Start with what you know. A dictionary (Chapter 23) can hold a counter,
and a function can change it:

```python
counter = {"count": 0}

def step(c):
    c["count"] = c["count"] + 1

step(counter)
step(counter)
step(counter)
print(counter["count"])
```

Output:

```text
3
```

This works, but the data and the function that changes it are separate.
Every call must hand the dictionary over: `step(counter)`. Nothing says
that `step` belongs to counters. A class puts the two together.

## Class and instance

A **class** is a description of a new kind of object: what data it holds
and what it can do. An **instance** is one object made from a class.
The word **object** means the same thing as instance.

One class can make many instances, the way one cookie cutter makes many
cookies. Here is the counter again, as a class:

```python
class Counter:
    def __init__(self):
        self.count = 0

    def step(self):
        self.count = self.count + 1


counter = Counter()
counter.step()
counter.step()
counter.step()
print(counter.count)
```

Output:

```text
3
```

`class Counter:` starts the class. Everything indented under it belongs to
it. Class names start with a capital letter by convention: `Counter`,
`Dog`, `Point`.

`counter = Counter()` calls the class like a function. That creates a new
instance and stores it in the variable `counter`.

The next three sections explain the parts inside the class.

## `__init__`: the setup method

`__init__` is the setup method Python runs right after creating the
object. You never call it yourself: `Counter()` creates the object and
then runs `__init__` on it. Its job is to give the new object its
starting data.

The name has two underscores before and two after `init`. Python uses
names of this shape for special methods that it calls for you. Type all
four underscores; `_init_` with one on each side is just an ordinary
method that Python never calls.

## `self`: the object itself

Every method's first parameter is `self`. When the method runs, `self`
is the object the method works on.

Inside `__init__`, `self` is the brand new counter, so
`self.count = 0` stores the value `0` *on that object* under the name
`count`.

`self` is only a convention, but every Python program uses it. Use it
too.

## Methods: functions inside a class

A **method** is a function defined inside a class. `step` is a method of
`Counter`.

When you write `counter.step()`, Python passes the object before the dot
as the first argument. So `counter.step()` does the same as
`Counter.step(counter)`: inside `step`, `self` is `counter`. That is why
the call has empty brackets while the definition has one parameter.

Compare with the dictionary version. `step(counter)` passed the data by
hand. `counter.step()` passes it for you, and `step` now lives inside the
class it belongs to.

::: try-this
Open `exercises/26/01-counter.py`. Add a `step_by(self, n)` method that
adds `n` to `self.count`. Call `counter.step_by(10)` at the bottom of the
file, then print `counter.count` again. It should print `13`.
:::

## Attributes: the data an object holds

`self.count` is an **attribute**: a named value stored on an object.
Read it with `object.name`, as in `print(counter.count)`. Change it with
`object.name = value`. Some other languages call these *fields*; Python's
word is attribute.

`__init__` can take more parameters, so each object starts with its own
values. Here is a dog with a name and a number of barks left:

```python
class Dog:
    def __init__(self, name, barks_left):
        self.name = name
        self.barks_left = barks_left

    def bark(self):
        if self.barks_left <= 0:
            print(f"{self.name} is hoarse.")
            return
        print(f"{self.name}: Woof!")
        self.barks_left = self.barks_left - 1


dog = Dog("Rex", 3)
dog.bark()
dog.bark()
dog.bark()
dog.bark()
```

Output:

```text
Rex: Woof!
Rex: Woof!
Rex: Woof!
Rex is hoarse.
```

`Dog("Rex", 3)` creates the object and runs `__init__` with
`name = "Rex"` and `barks_left = 3`. Python fills in `self` itself, so you
pass only the other two. The lines `self.name = name` copy the parameters
into attributes, so the values stay with the object after `__init__` ends.
The parameter `name` is gone once `__init__` returns; the attribute
`self.name` stays.

Each `bark()` reads and changes the dog's own `barks_left`. That is the
core idea of an object: data, plus the methods that work on it.

::: try-this
Open `exercises/26/03-dog.py`. Create a second dog with a different name
and `1` bark, and make it bark twice. Check that Rex's barks are not
affected.
:::

## Built-in types work the same way

Strings, lists and dictionaries are classes too, and their methods use
the same mechanism. `name.upper()` passes `name` to the string's `upper`
method as `self`:

```python
name = "keiko"

print(name.upper())
print(name.count("k"))
```

Output:

```text
KEIKO
2
```

`exercises/26/02-string-methods.py` holds this example.

## Printing an object

Print an object of your own class, and Python does not know what to show:

```python
class Dog:
    def __init__(self, name, barks_left):
        self.name = name
        self.barks_left = barks_left


rex = Dog("Rex", 3)
print(rex)
```

Output:

```text
<__main__.Dog object at 0x77ed39e90d70>
```

`__main__` is the file you ran (Chapter 25), `Dog` is the class, and the
hexadecimal number is where the object sits in memory. The number is
different on every run.

To choose the text yourself, add a `__str__` method that returns a
string. It is another special method: `print()` calls it for you.

```python
class Dog:
    def __init__(self, name, barks_left):
        self.name = name
        self.barks_left = barks_left

    def __str__(self):
        return f"{self.name} ({self.barks_left} barks left)"


rex = Dog("Rex", 3)
print(rex)
print("My dog: " + str(rex))
```

Output:

```text
Rex (3 barks left)
My dog: Rex (3 barks left)
```

`str(rex)` (Chapter 9) uses `__str__` too. `__str__` must `return` the
text, not print it.

::: try-this
Open `exercises/26/04-print-object.py` and run it. Add the `__str__`
method above and run it again.
:::

## Common mistake: forgetting `self`

Leave `self` out of a method definition and the call fails:

```python
class Counter:
    def __init__(self):
        self.count = 0

    def step():
        self.count = self.count + 1


counter = Counter()
counter.step()
```

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/26/05-missing-self.py", line 14, in <module>
    counter.step()
    ~~~~~~~~~~~~^^
TypeError: Counter.step() takes 0 positional arguments but 1 was given
```

`counter.step()` has empty brackets, yet the message says one argument
was given. That one argument is the object itself, which Python passes
every time. `step` has no parameter to receive it. The fix is to put
`self` first in every method: `def step(self):`. The file is
`exercises/26/05-missing-self.py`. On Windows the path in the message
starts with `C:\Workspace\Python\`.

A related mistake: writing `count = 0` instead of `self.count = 0` in
`__init__`. That makes a normal variable that disappears when `__init__`
ends, and `counter.count` later fails with an `AttributeError`.

## Homework

::: homework
### Problem 1 — Counter object

Open `exercises/26/homework/01-counter-object.py`. Build a `Counter`
class with this attribute and these methods:

- `self.count`: starts at `0`.
- `inc()`: adds `1`.
- `get()`: returns the current count.
- `reset()`: sets `count` back to `0`.

Call them in sequence and print the value at each step.

### Problem 2 — Dog with bark

Open `exercises/26/homework/02-dog.py`. Build a `Dog` class with a
`name` attribute, a `bark()` method that prints `<name>: Woof!`, and a
`__str__` method that returns `<name> the dog`. Make two dogs with
different names. Call `bark()` on both, then print both.

### Problem 3 — Calculator object

Open `exercises/26/homework/03-calculator.py`. Build a `Calculator` class
with:

- `self.value`: starts at `0`.
- `add(n)`: adds `n` to `self.value`.
- `sub(n)`: subtracts `n`.
- `mul(n)`: multiplies by `n`.
- `show()`: prints `Value: ` and the current value.

Make a few calls in a row and check that the value changes as expected.

### Challenge — Stack

A **stack** is a pile of values where you add and remove only at the
top, like a stack of plates. The last value you put on is the first one
you take off. Putting a value on is called *push*; taking the top one off
is called *pop*.

Open `exercises/26/homework/04-stack.py`. Build a `Stack` class with:

- `self.items`: a list, empty at the start.
- `push(v)`: puts `v` on top.
- `pop()`: removes the top value and returns it.
- `peek()`: returns the top value without removing it, or `None` if the
  stack is empty.
- `size()`: returns how many values are stored.

Use the end of the list as the top: `self.items.append(v)` and
`self.items.pop()` without an index both work there (Chapter 22).

Push three values, then print the results of `size()`, `peek()`,
`pop()`, `pop()` and `size()`, in that order.
:::

Stuck or finished? Open the
[homework solutions page](26-classes-and-objects-solutions.html).
