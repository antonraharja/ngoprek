# 17. Boolean logic in depth — Homework solutions

The `.py` solution files are in `exercises/17/homework/solutions/`.

## Problem 1 — Default color

**Problem.** Fall back to `"blue"` when `fav` is `None`.

**How to think about it.** `fav or "blue"` gives back `fav` when it is
truthy, otherwise `"blue"`. `None` is falsy, so it falls back.

**Worked solution.**

```python
fav = None
color = fav or "blue"
print("Your color is " + color)
```

Output:

```text
Your color is blue
```

With `fav = "red"` it prints `Your color is red`.

**Common mistakes.**

- Writing `color = "blue" or fav`. `"blue"` is truthy, so `or` stops
  there and the result is always `"blue"`. The value you want to keep
  goes on the left, the default on the right.
- Writing a full `if fav is None:` / `else:` block. It works, but
  `fav or "blue"` does the same in one line.

## Problem 2 — Truthy table

**Problem.** Show whether each value is truthy using `bool(value)`.

**How to think about it.** `bool()` converts any value to `True` or
`False` by Python's truthy and falsy rules. `print` with commas puts the
value and the result on one line.

**Worked solution.**

```python
print(0, bool(0))
print("", bool(""))
print(None, bool(None))
print(False, bool(False))
print("hi", bool("hi"))
print(1, bool(1))
```

Output:

```text
0 False
 False
None False
False False
hi True
1 True
```

The second line starts with a space: the empty string prints as nothing,
then comes the space that `print` puts between values.

**Common mistakes.**

- Writing `print("0", bool("0"))`. `"0"` is a string with one character,
  which is truthy. The problem asks about the number `0`.

## Problem 3 — Guarded first letter

**Problem.** Print `Capital first letter` only when `name` is not
empty and starts with an uppercase letter.

**How to think about it.** Put the safe test first. `and` stops at the
first falsy side, so when `name != ""` is False, `name[0]` is never
looked at and there is no `IndexError`. Only a non-empty name reaches
`name[0].isupper()`.

**Worked solution.**

```python
name = ""

if name != "" and name[0].isupper():
    print("Capital first letter")
else:
    print("No capital first letter")
```

Output:

```text
No capital first letter
```

With `name = "keiko"` it prints `No capital first letter`, and with
`name = "Keiko"` it prints `Capital first letter`.

**Common mistakes.**

- Writing the tests the other way round:
  `if name[0].isupper() and name != "":`. The index now runs first,
  and with `name` set to `""` the program stops with
  `IndexError: string index out of range`.
- Writing `name.isupper()` instead of `name[0].isupper()`. That asks
  whether *every* letter is uppercase, so `"Keiko"` gives `False`.

## Challenge — First value that exists

**Problem.** Print the first of `a`, `b`, `c` that is truthy, or
`none`.

**How to think about it.** `or` goes left to right and gives back the
first truthy side it finds. If none is truthy, it gives back the last
side, so put `"none"` at the end.

**Worked solution.**

```python
a = None
b = ""
c = "third"

print(a or b or c or "none")
```

Output:

```text
third
```

`a` is `None` and `b` is `""`, both falsy, so the chain lands on `c`.

**Common mistakes.**

- Testing only for `None`, as in `a if a is not None else b`. That would
  pick `b`, the empty string, and print an empty line. `or` skips every
  falsy value, `None` and `""` alike.
- A long `if`/`elif` ladder. It works, but the `or` chain does it in
  one line.

## Done?

You now know `None` and `is None`, short-circuiting, the `x or default`
pattern, and the conditional expression. Next is **Loops**, the way to
make a program repeat work.
