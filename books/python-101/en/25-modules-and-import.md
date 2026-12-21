# 25. Modules and import

Every program so far has been one file. As a program grows, one file
gets long and hard to find your way around. Python lets you split a
program across several files. A **module** is a `.py` file whose
functions and variables other files can use.

You have used modules since Chapter 13: `import math` and
`import random` load modules that come with Python. This chapter shows
how to write your own.

## A module is a Python file

Any `.py` file can be a module. There is nothing extra to add. This is
`exercises/25/examples/greet.py`:

```python
# Chapter 25 example: a module with two functions.
#
# Run with: python exercises/25/examples/main.py
# main.py in this folder imports it.

def hello(name):
    print(f"Hello, {name}!")

def bye(name):
    print(f"Goodbye, {name}.")
```

The file only defines two functions. Running it on its own prints
nothing, because nothing calls them.

## Using a module with `import`

Another file in the same folder loads it with `import`, using the file
name without `.py`. This is `exercises/25/examples/main.py`:

```python
import greet

greet.hello("Keiko")
greet.bye("Keiko")
```

Run it from your working folder:

```bash
python exercises/25/examples/main.py
```

Output:

```text
Hello, Keiko!
Goodbye, Keiko.
```

`import greet` does three things:

1. Finds the file `greet.py`.
2. **Runs** it, from top to bottom. Here that only defines `hello` and
   `bye`.
3. Creates the name `greet` in `main.py`. Everything the module
   defined is reached with a dot: `greet.hello`, `greet.bye`.

This is the same dot as in `math.sqrt` and `random.randint`.

If several files import the same module, Python runs it only the first
time, and every file shares the result.

::: try-this
Run `exercises/25/examples/main.py`. Then add a function
`welcome_back(name)` to `greet.py` that prints
`Welcome back, <name>!`, and call it from `main.py`.
:::

## Where Python looks for a module

When you run `python exercises/25/examples/main.py`, Python looks for
`greet.py` first in the folder of the script you ran,
`exercises/25/examples/`. After that it looks in the folders where
Python keeps its own modules, such as `math` and `random`, and the
modules you install later, such as pygame.

So the rule is: **keep the module in the same folder as the script that
imports it.** Which folder the terminal is in does not matter; run
every command from your working folder, as in the rest of the book.

If Python cannot find the module, the program stops with
`ModuleNotFoundError: No module named 'greet'`. Check the spelling of
the file name, and that it is in the same folder as the script.

::: warn
Do not name your own file after a module you use: `random.py`,
`math.py` or `pygame.py`. Python looks in your script's folder first,
so `import random` would load *your* file instead of Python's. This
dice program is saved as `random.py`:

```python
# my dice game
import random

print(random.randint(1, 6))
```

It stops like this:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/random.py", line 2, in <module>
    import random
  File "/home/keiko/Workspace/Python/random.py", line 4, in <module>
    print(random.randint(1, 6))
          ^^^^^^^^^^^^^^
AttributeError: module 'random' has no attribute 'randint' (consider renaming '/home/keiko/Workspace/Python/random.py' since it has the same name as the standard library module named 'random' and prevents importing that standard library module)
```

The fix is to rename your file, for example to `dice_game.py`. On
Ubuntu the same error can be followed by a second, longer report
starting with `Error in sys.excepthook`; renaming the file fixes both.
:::

## `from module import name`

To use a function without the module name in front, import the name
itself:

```python
from greet import hello, bye

hello("Keiko")
bye("Keiko")
```

The call is shorter, but a reader no longer sees where `hello` came
from. In a small program either way is fine; in a bigger one,
`import greet` and `greet.hello` is easier to follow.

## `import module as name`

A module can be given another, usually shorter, name for this file:

```python
import random as r

print(r.randint(1, 6))
```

`r` is now another name for the module `random`, so `r.randint` is
`random.randint`. This prints a random number from 1 to 6.

## Running a module on its own: `__name__`

A module often has some test lines: calls that show the functions
work. Put them at the bottom of `dice.py` without any guard:

```python
import random

def roll():
    return random.randint(1, 6)

def roll_two():
    return roll() + roll()

print("Testing dice.py")
print("One die:", roll())
print("Two dice:", roll_two())
```

Then a game that imports it:

```python
import dice

print("You roll", dice.roll_two())
```

The game prints the test lines too.

Output:

```text
Testing dice.py
One die: 6
Two dice: 10
You roll 6
```

Your numbers will differ: they are random. The test lines ran inside
the game, because `import` runs the whole module.

Python gives every file a variable `__name__` (two underscores on each
side). In the file you ran, `__name__` is the text `"__main__"`. In a
file that is imported, it is the module name, here `"dice"`. So this
`if` is true only when the file is run directly:

```python
if __name__ == "__main__":
    print("Testing dice.py")
    print("One die:", roll())
    print("Two dice:", roll_two())
```

This is how `exercises/25/examples/dice.py` ends. Run on its own, it
prints its tests. Imported by `exercises/25/examples/game.py`, it only
provides `roll` and `roll_two`, and the game prints one line:

```text
You roll 5
```

::: try-this
Run `exercises/25/examples/dice.py`, then
`exercises/25/examples/game.py`. Then move the three test lines in
`dice.py` out of the `if` block (remove their indentation and the `if`
line), and run `game.py` again to see the tests run inside the game.
:::

## The `__pycache__` folder

After you run a script that imports your module, a folder
`__pycache__` appears next to the module, with a file such as
`greet.cpython-314.pyc` (the number is your Python version). Python
stores a prepared copy of the module
there, so the next import is faster. You do not need to open or edit
it, and it is safe to delete; Python makes it again when needed.

## Names for internal use: `_name`

A module may have helper functions that only its own functions are
meant to call. The convention is to start their names with an
underscore. A module `stats.py` could have:

```python
def _clamp(x, lo, hi):
    if x < lo:
        return lo
    if x > hi:
        return hi
    return x

def heal(hp, amount):
    return _clamp(hp + amount, 0, 100)
```

`_clamp` tells a reader: "used inside this module, do not call it from
outside". Another file calls `stats.heal(95, 20)`, which gives `100`.
Python does not stop it from calling `stats._clamp` as well; the underscore is an agreement between
programmers, not a lock.

## This chapter's homework

Each problem has its own folder with two files: a module and a
`main.py` that uses it. `main.py` is given; you write the module. Run
each problem from your working folder, for example:

```bash
python exercises/25/homework/01-greet-module/main.py
```

Until the module defines the functions, running `main.py` stops with
an error like `AttributeError: module 'greet' has no attribute
'welcome'`. That is expected: the error goes away once the module has a
function with that name.

## Homework

::: homework
### Problem 1 — Greet module

Folder: `exercises/25/homework/01-greet-module/`.

Finish `greet.py` so it has two functions:

- `welcome(name)` prints `Welcome, <name>!`.
- `farewell(name, place)` prints
  `Goodbye, <name>. See you at the <place>.`

The `main.py` file is given and already calls both functions.

### Problem 2 — Math helpers

Folder: `exercises/25/homework/02-math-helpers/`.

Write `math_helpers.py` with two functions:

- `double(x)` returns `x * 2`.
- `triple(x)` returns `x * 3`.

`main.py` calls both and prints the results.

### Problem 3 — Counter

Folder: `exercises/25/homework/03-counter/`.

Write `counter.py` with a variable `_count` at the top, starting at
`0`, and three functions:

- `increment()` adds 1 to the counter.
- `get()` returns the current value.
- `reset()` sets the counter back to 0.

Give a `global` line only to the functions that assign to `_count`
(Chapter 21a).

### Challenge — String utilities

Folder: `exercises/25/homework/04-string-utils/`.

Write `string_utils.py` with these three functions, using exactly
these names, because `main.py` calls them:

- `shout(s)` returns `s` in upper case with `!` added at the end.
- `echo(s, n)` returns `s` written `n` times with a space between
  each, for example `echo("hi", 3)` gives `"hi hi hi"`. Build a list in
  a loop, then `join` it.
- `reverse_words(s)` returns the words of `s` in reverse order:
  `"one two three"` gives `"three two one"`.

Add a `__name__ == "__main__"` test block at the bottom of
`string_utils.py` that tries each function.
:::

Stuck or finished? Open the
[homework solutions page](25-modules-and-import-solutions.html).
