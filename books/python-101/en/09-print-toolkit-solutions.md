# 09. The print toolkit — Homework solutions

Try every problem on your own first. The homework is about the
struggle, not the answer. If a problem won't work, read its **How to
think about it** section and try again *before* looking at the worked
solution.

The `.py` solution files are in `exercises/09/homework/solutions/`.
The code below leaves out the header comments the files start with.

## Problem 1 — A stat row

**Problem.** Print three values on one line with a single `print` and
commas.

**How to think about it.** One `print`, three arguments, commas between
them. `print` adds the spaces.

**Worked solution.**

```python
print("Keiko", 7, 95)
```

Output:

```text
Keiko 7 95
```

**Common mistakes.**

- Quoting the numbers. `7` and `"7"` print the same, but they are
  different types, and the problem asks for numbers.
- Using three `print` calls. That gives three lines, not one.

## Problem 2 — A polished line

**Problem.** Print `Keiko has 95/100 HP at level 7.` exactly, with the
numbers written as numbers.

**How to think about it.** Commas would put a space on both sides of the
`/` and before the period, which the line must not have. So glue the
pieces with `+`, and write every space that should be there inside a
string. Each number needs `str()` before `+` can glue it.

Split the line into pieces first: `"Keiko has "`, `95`, `"/"`, `100`,
`" HP at level "`, `7`, `"."`.

**Worked solution.**

```python
print("Keiko has " + str(95) + "/" + str(100) + " HP at level " + str(7) + ".")
```

Output:

```text
Keiko has 95/100 HP at level 7.
```

Commas with `sep=""` work too, as long as every space is inside a
string:

```python
print("Keiko has ", 95, "/", 100, " HP at level ", 7, ".", sep="")
```

Output:

```text
Keiko has 95/100 HP at level 7.
```

**Common mistakes.**

- Forgetting the spaces inside the strings, which gives
  `Keiko has95/100HP at level7.`. `+` adds nothing, so the space after
  `has` must be part of `"Keiko has "`.
- Forgetting `str()` around a number. Python stops with
  `TypeError: can only concatenate str (not "int") to str`.

## Problem 3 — Spaced out

**Problem.** Three lines, an empty line between each, five `print` calls.

**How to think about it.** Line, empty, line, empty, line: that is the
order of the five calls.

**Worked solution.**

```python
print("Line one")
print()
print("Line two")
print()
print("Line three")
```

Output:

```text
Line one

Line two

Line three
```

**Common mistakes.**

- Writing `print(" ")` (a space) instead of `print()`. Both look empty,
  but `print()` says "empty line" plainly and prints no hidden space.

## Challenge — Receipt

**Problem.** Print three item lines, an empty line, then a total that
Python works out.

**How to think about it.** Each item line is a label and a number with
one space between, which is what commas give. For the total, put the
sum `3 + 2 + 4` inside the `print`: Python adds it up first, then prints
the result.

**Worked solution.**

```python
print("apple:", 3)
print("bread:", 2)
print("milk:", 4)
print()
print("Total:", 3 + 2 + 4)
```

Output:

```text
apple: 3
bread: 2
milk: 4

Total: 9
```

**Common mistakes.**

- Typing the total as `9`. If a price changes, a typed total is wrong;
  a total Python adds up from the prices only needs the price fixed.
- Writing `"Total: " + 3 + 2 + 4`. Python works from left to right and
  tries to glue the string to the number `3` first, which gives a
  `TypeError`. With `+`, write `"Total: " + str(3 + 2 + 4)`.

## Done?

You can now show values exactly how you want. The last chapter of this
part, **Reading error messages**, covers the text Python prints when
something breaks.
