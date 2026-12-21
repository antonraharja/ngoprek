# 15. Getting input — Homework solutions

The `.py` solution files are in `exercises/15/homework/solutions/`.

## Problem 1 — Greet by name

**Problem.** Ask for a name with `input()`, remove spaces around it,
greet with an exclamation mark.

**How to think about it.** Two lines: read the name, then print the
greeting. The prompt goes inside `input()`, and `.strip()` can go
straight after `input()` because `input()` gives a string. The
exclamation mark is plain text inside the f-string, after the name.

**Worked solution.**

```python
name = input("First name: ").strip()
print(f"Hello, {name}!")
```

The typed line is two spaces, `Keiko`, one space.

Input:

```text
  Keiko 
```

Output:

```text
First name:   Keiko 
Hello, Keiko!
```

**Common mistakes.**

- Forgetting the space at the end of the prompt. `"First name:"`
  puts the answer right against the colon.
- Writing `name.strip()` on a line of its own. That gives a stripped
  copy and throws it away; `name` keeps its spaces. Use
  `name = name.strip()` or strip on the `input()` line.

## Problem 2 — Sum of two

**Problem.** Read two whole numbers; print `a + b = c`.

**How to think about it.** Two prompts, two reads, each wrapped in
`int()` so the values are numbers. Add them into a third variable.
The output line mixes plain text (` + ` and ` = `) with three values,
so an f-string with three slots builds it.

**Worked solution.**

```python
a = int(input("First number:  "))
b = int(input("Second number: "))

c = a + b
print(f"{a} + {b} = {c}")
```

Input:

```text
3
4
```

Output:

```text
First number:  3
Second number: 4
3 + 4 = 7
```

**Common mistakes.**

- Leaving out `int()`. The values stay strings, and `+` joins them:
  `"3" + "4"` is `"34"`, so the output is `3 + 4 = 34`.
- Wrapping `int()` around the prompt instead of around `input()`:
  `input(int("First number:  "))`. `int()` gets the prompt text and
  raises a `ValueError` before anything is typed.

## Problem 3 — Levels to go

**Problem.** Read the current level and print how many levels are left
until 50.

**How to think about it.** Read, convert, subtract, print. The levels
left are the top level minus the current level: `50 - level`. Store
that in a variable with a clear name, then use it in the f-string.

**Worked solution.**

```python
level = int(input("Your current level: "))

levels_left = 50 - level
print(f"{levels_left} levels to go until level 50.")
```

Input:

```text
7
```

Output:

```text
Your current level: 7
43 levels to go until level 50.
```

**Common mistakes.**

- Writing `level - 50`. For level 7 that prints `-43`. Subtraction
  depends on the order: the top level comes first, `50 - level`.
- Forgetting `int()`. `50 - "7"` is a `TypeError`: Python cannot
  subtract a string from a number.

## Challenge — Average score

**Problem.** Read three round scores; print the total and the average
with one decimal.

**How to think about it.** Three prompts, three `int()` reads. The
total is the three scores added. The average is the total divided by
3, and `/` always gives a float. Work out the total first and divide
it, so there is no doubt about the order of operations. `:.1f` shows
one decimal.

**Worked solution.**

```python
round1 = int(input("Round 1 score: "))
round2 = int(input("Round 2 score: "))
round3 = int(input("Round 3 score: "))

total = round1 + round2 + round3
average = total / 3

print(f"Total: {total}")
print(f"Average: {average:.1f}")
```

Input:

```text
120
95
110
```

Output:

```text
Round 1 score: 120
Round 2 score: 95
Round 3 score: 110
Total: 325
Average: 108.3
```

**Common mistakes.**

- Writing `round1 + round2 + round3 / 3` in one line. Division comes
  before addition, so only `round3` is divided: the result for the
  scores above is `251.7`. Use parentheses,
  `(round1 + round2 + round3) / 3`, or a `total` variable.
- Using `//` instead of `/`. Floor division drops the decimals, so
  the average shows `108.0`.
- Naming a variable `round`. That hides the built-in `round()`
  function from Chapter 13 for the rest of the program. `round1` is
  safe.

## Done?

Every Part 3 chapter is done. The mini-project, the
[Character Sheet](project-02-character-sheet.html), uses Chapters 11
to 15.
