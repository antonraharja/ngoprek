# 12. Strings — Homework solutions

The `.py` solution files are in `exercises/12/homework/solutions/`.

## Problem 1 — Loud and quiet

**Problem.** Print a name three times: as it is, upper case, lower
case.

**How to think about it.** You need two string methods, `.upper()`
and `.lower()`. Neither changes the variable, so all three prints can
use the same `name`.

**Worked solution.**

```python
name = "Keiko"

print(name)
print(name.upper())
print(name.lower())
```

Output:

```text
Keiko
KEIKO
keiko
```

**Common mistakes.**

- Writing `name = name.upper()` between the prints. That replaces the
  value in `name`, so the original spelling is gone for later lines.
  Change the text only inside each `print`.
- Leaving out the parentheses: `print(name.upper)`. Without `()` the
  method is not run, and Python prints a description of the method
  instead of `KEIKO`.

## Problem 2 — Stat line

**Problem.** Use an f-string to print `Keiko  Lv 7   HP 95`.

**How to think about it.** Three values, three `{}` slots in one
f-string: name, level, HP. Everything else in the line (the labels
`Lv` and `HP` and the spaces) is plain text typed inside the f-string.
Count the spaces in the target: two after the name, three after the
level.

**Worked solution.**

```python
name = "Keiko"
level = 7
hp = 95

print(f"{name}  Lv {level}   HP {hp}")
```

Output:

```text
Keiko  Lv 7   HP 95
```

**Common mistakes.**

- Forgetting the `f` before the opening quote. Without it, `{name}` is
  printed as the text `{name}`.
- Using `+` to join the string and the integers. Python raises a
  `TypeError`; the f-string converts the numbers for you.

## Problem 3 — One-line three-line poem

**Problem.** One `print` call, three lines of output, separated by
`\n`.

**How to think about it.** Inside a normal string, `\n` stands for the
new-line character, so a string with two `\n` in it has three lines.
`print` writes whatever the string holds. The comment has to explain
where the line breaks come from.

**Worked solution.**

```python
print("Code is poetry,\nbugs are typos,\nfix them and ship.")
# One print call produces three lines because the string itself holds
# two new-line characters. Python turns each \n into a new-line
# character when it reads the string in the code, before print runs.
```

Output:

```text
Code is poetry,
bugs are typos,
fix them and ship.
```

**Common mistakes.**

- Writing `\\n` instead of `\n`. `\\` is one backslash, so `\\n` prints
  a backslash and an `n` on the same line.
- Using a forward slash: `/n`. Only the backslash `\` starts an escape
  sequence; `/n` prints as `/n`.

## Challenge — Title block

**Problem.** Print a title with a dashed border above and below. The
border length is worked out from the title, not typed.

**How to think about it.** Look at the middle row: `-- `, the title,
` --`. That is 3 characters, the title, 3 characters, so the row is
`len(title) + 6` long. Work that number out first and store it in
`width`. The border must be the same length, so build it with
`"-" * width`. Build the middle row once with an f-string and print it
twice.

**Worked solution.**

```python
title = "INVENTORY"

width = len(title) + 6
border = "-" * width
middle = f"-- {title} --"

print(border)
print(middle)
print("Inside text goes here")
print(middle)
print(border)
```

Output:

```text
---------------
-- INVENTORY --
Inside text goes here
-- INVENTORY --
---------------
```

Change `title` to `"SHOP"` and the border shrinks to 10 dashes. That
is why you use `len(title)` instead of counting dashes by hand.

**Common mistakes.**

- Typing the dashes out. It looks right for one title, but the
  challenge is to make it follow any title.
- Doing it all in one step: `"-" * len(title) + 6`. Python does the
  `*` before the `+` (Chapter 13 covers this order), so it builds the
  dashes and then tries to add the number `6` to a string. That is a
  `TypeError`. Working out `width` on its own line first avoids it.

## Done?

Next is [Chapter 13 — Numbers and math](13-numbers-and-math.html),
then **Working with text**, then **Getting input**, then the Part 3
mini-project.
