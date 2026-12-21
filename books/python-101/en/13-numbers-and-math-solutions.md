# 13. Numbers and math — Homework solutions

The `.py` solution files are in `exercises/13/homework/solutions/`.

## Problem 1 — Rectangle area

**Problem.** Multiply width and height; print the result with a label.

**How to think about it.** Area is width times height, and times is
`*` in Python. Store the product in a third variable so the `print`
line stays short, then print it with an f-string.

**Worked solution.**

```python
width = 6
height = 4

area = width * height
print(f"Area: {area}")
```

Output:

```text
Area: 24
```

**Common mistakes.**

- Writing `width x height`. That is a `SyntaxError`; the
  multiplication operator is `*`.
- Printing `"Area: area"`. Inside plain quotes, `area` is just text.
  Use an f-string with `{area}`.

## Problem 2 — Floor and ceil

**Problem.** Print `3.7`, `math.floor(3.7)`, and `math.ceil(3.7)` on
three lines, plus a comment explaining the difference.

**How to think about it.** Picture the number line: 3.7 sits between
3 and 4. `math.floor` goes down to the whole number at or below it,
`math.ceil` goes up to the whole number at or above it. Both give an
int. Each result goes in its own `print`.

**Worked solution.**

```python
import math

x = 3.7

print(x)
print(math.floor(x))
print(math.ceil(x))

# floor rounds down to the whole number at or below x; ceil rounds up
# to the whole number at or above x.
```

Output:

```text
3.7
3
4
```

**Common mistakes.**

- Expecting `math.floor(x)` to change `x`. It does not: like
  `.upper()`, it gives a new value and leaves `x` alone.
- Writing `floor(x)` without `math.`. Python raises
  `NameError: name 'floor' is not defined`.
- Thinking floor means "nearest". `math.floor(3.7)` is `3`, even though
  4 is nearer. For the nearest whole number use `round()`.

## Problem 3 — Roll two dice

**Problem.** Roll two six-sided dice separately. Print each and the
total.

**How to think about it.** One call to `random.randint(1, 6)` is one
die. Two dice means two calls, each stored in its own variable. The
total is the sum of the two variables, not a third roll.

**Worked solution.**

```python
import random

die1 = random.randint(1, 6)
die2 = random.randint(1, 6)
total = die1 + die2

print(f"Die 1: {die1}")
print(f"Die 2: {die2}")
print(f"Total: {total}")
```

The numbers change every run, for example:

```text
Die 1: 5
Die 2: 1
Total: 6
```

**Common mistakes.**

- Calling `random.randint(1, 6)` once and using the number for both
  dice. Both dice then always show the same value.
- Writing `total = random.randint(2, 12)`. That gives a number from 2
  to 12, but not the sum of the two dice that were printed.
- Forgetting `import random` at the top of the file. Python raises
  `NameError: name 'random' is not defined`.

## Challenge — Hypotenuse

**Problem.** Given the two short sides of a right triangle, compute
the long side with `math.sqrt`, and print all three values, the long
side with two decimals.

**How to think about it.** Turn the formula into Python piece by
piece: "a squared" is `a ** 2`, "plus" is `+`, "square root of" is
`math.sqrt(...)`. The order of operations does the powers before the
addition, so `a ** 2 + b ** 2` needs no extra parentheses.
`math.sqrt` gives a float; `:.2f` shows it with two decimals.

**Worked solution.**

```python
import math

a = 3
b = 4

c = math.sqrt(a ** 2 + b ** 2)

print(f"a = {a}")
print(f"b = {b}")
print(f"c = {c:.2f}")
```

Output:

```text
a = 3
b = 4
c = 5.00
```

**Common mistakes.**

- Writing `math.sqrt(a ** 2) + b ** 2`. The square root is taken of
  `a ** 2` alone, which gives `19.0`. The whole sum must be inside the
  parentheses of `math.sqrt`.
- Printing `{c}` and seeing `5.0`. The value is right; the format spec
  `:.2f` controls how many decimals appear.
- Writing `a ^ 2` for "a squared". In Python `^` is a different
  operator; the power operator is `**`.

## Done?

Two chapters to go before the mini-project: [Chapter 14 — Working with text](14-working-with-text.html) lets
you look inside strings, and **Getting input** turns the keyboard into
values. Then the character sheet project ties Part 3 together.
