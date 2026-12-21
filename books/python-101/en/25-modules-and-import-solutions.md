# 25. Modules and import — Homework solutions

Each problem has its own folder under
`exercises/25/homework/solutions/`. Run a solution from your working
folder, for example:

```bash
python exercises/25/homework/solutions/01-greet-module/main.py
```

## Problem 1 — Greet module

**Problem.** Finish a `greet.py` module with `hello` and `bye`.

**How to think about it.** Read `main.py` first: it calls
`greet.hello("Keiko")` and `greet.bye("Keiko")`. So `greet.py` needs
two functions with exactly those names, each taking one argument. The
module itself is an ordinary Python file with two `def`s.

**Worked solution.** `greet.py`:

```python
def hello(name):
    print(f"Hello, {name}!")

def bye(name):
    print(f"Goodbye, {name}.")
```

`main.py`:

```python
import greet

greet.hello("Keiko")
greet.bye("Keiko")
```

Output:

```text
Hello, Keiko!
Goodbye, Keiko.
```

**Common mistakes.**

- Saving `greet.py` in a different folder from `main.py`. Python looks
  in the folder of the script you ran, and stops with
  `ModuleNotFoundError: No module named 'greet'`.
- Spelling a function differently from the call, for example `Hello`
  or `greeting`. `main.py` then stops with `AttributeError: module
  'greet' has no attribute 'hello'`.

## Problem 2 — Math helpers

**Problem.** A module with `double` and `triple`.

**How to think about it.** The same shape as Problem 1, but these
functions **return** their result instead of printing it
(Chapter 21). `main.py` does the printing, and it can pass the result
of one call into another: `mh.double(mh.triple(5))`.

**Worked solution.** `math_helpers.py`:

```python
def double(x):
    return x * 2

def triple(x):
    return x * 3
```

`main.py`:

```python
import math_helpers as mh

print(mh.double(7))
print(mh.triple(7))
print(mh.double(mh.triple(5)))
```

Output:

```text
14
21
30
```

**Common mistakes.**

- Printing inside `double` and `triple` instead of returning. Each
  call then prints its number, and `main.py` prints `None` after it.
  The last line stops with a `TypeError`, because `mh.triple(5)` is
  `None` and `None * 2` has no meaning.
- Naming the file `math.py`. That hides Python's own `math` module
  (see the warning in the chapter); `math_helpers.py` does not.

## Problem 3 — Counter

**Problem.** A module with `increment`, `get` and `reset`, and a
counter that keeps its value between calls.

**How to think about it.** A local variable starts fresh on every call
(Chapter 21a), so the counter must be a global variable of the module:
`_count = 0` at the top of `counter.py`. The underscore marks it for
use inside the module only; `main.py` reads it through `get()`. Then
check each function: `increment` and `reset` assign to `_count`, so
they need `global _count`. `get` only reads it, so it needs nothing.

**Worked solution.** `counter.py`:

```python
_count = 0

def increment():
    global _count
    _count = _count + 1

def get():
    return _count

def reset():
    global _count
    _count = 0
```

`main.py`:

```python
import counter

counter.increment()
counter.increment()
counter.increment()
print(counter.get())

counter.reset()
print(counter.get())
```

Output:

```text
3
0
```

**Common mistakes.**

- Creating `_count = 0` inside `increment`. Every call starts again at
  `0` and ends at `1`, so `get` never sees more than the first value.
- Leaving out `global _count` in `increment`. The call stops with
  `UnboundLocalError`, because `_count = _count + 1` makes `_count` a
  local that has no value yet.
- Leaving out `global _count` in `reset`. There is no error, but
  `_count = 0` creates a local that disappears at once. The module's
  counter keeps its value, and the last line prints `3`.

## Challenge — String utilities

**Problem.** A module with `shout`, `echo` and `reverse_words`, plus a
test block.

**How to think about it.** Take the functions one at a time.

- `shout`: `.upper()` (Chapter 12) gives the upper-case text; add
  `"!"` with `+`.
- `echo`: the space goes *between* the copies, not after the last one.
  That is the job of `join` (Chapter 22a). Build a list with `n`
  copies of `s` in a loop, then join it with `" "`.
- `reverse_words`: `.split()` (Chapter 14) cuts the text into a list
  of words, the slice `[::-1]` reverses the list, and `join` glues it
  back.

The test block goes under `if __name__ == "__main__":`, so it runs
when you run `string_utils.py` itself, but not when `main.py` imports
it.

**Worked solution.** `string_utils.py`:

```python
def shout(s):
    return s.upper() + "!"

def echo(s, n):
    copies = []
    for _ in range(n):
        copies.append(s)
    return " ".join(copies)

def reverse_words(s):
    words = s.split()
    return " ".join(words[::-1])

if __name__ == "__main__":
    print(shout("test"))
    print(echo("ok", 3))
    print(reverse_words("a b c"))
```

`main.py`:

```python
import string_utils as su

print(su.shout("hello"))
print(su.echo("hi", 4))
print(su.reverse_words("one two three four"))
```

Output of `main.py`:

```text
HELLO!
hi hi hi hi
four three two one
```

Output of `string_utils.py` run on its own:

```text
TEST!
ok ok ok
c b a
```

**Common mistakes.**

- Building `echo` by adding `s + " "` in a loop. The result ends with
  an extra space, `"hi hi hi hi "`, which is hard to see but is not
  the same text.
- Writing `s.split(" ")` instead of `s.split()`. With two spaces
  between words, `split(" ")` gives an empty string in the list, and
  the result gets extra spaces. `split()` with no argument splits on
  any run of spaces.
- Putting the test lines at the bottom without the `if`. They then
  also print when `main.py` runs, above its own three lines.

## Done?

Part 5 is finished once the four homework programs run. The Part 5
mini-project, a [Text Adventure](project-04-text-adventure.html),
uses functions, lists, dictionaries and modules together in a small
game world.
