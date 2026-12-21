# 16. if / elif / else — Homework solutions

The `.py` solution files are in `exercises/16/homework/solutions/`.

## Problem 1 — Even or odd

**Problem.** Read a number; print `even` or `odd`.

**How to think about it.** `n % 2` is `0` for even and `1` for odd
(negative numbers follow the same rule: `-3 % 2` is `1`). One `if/else`.

**Worked solution.**

```python
n = int(input("Enter a whole number: "))

if n % 2 == 0:
    print("even")
else:
    print("odd")
```

Input:

```text
7
```

Output:

```text
Enter a whole number: 7
odd
```

**Common mistakes.**

- Writing `if n % 2 = 0:`. A single `=` is assignment; the check needs
  `==`. Python stops with
  `SyntaxError: cannot assign to expression here. Maybe you meant '==' instead of '='?`
- Forgetting `int()`. `input()` returns a string, and `"7" % 2` stops
  the program with
  `TypeError: not all arguments converted during string formatting`.
- Forgetting the colon at the end of the `if` or `else` line.

## Problem 2 — Level gate

**Problem.** Different messages depending on which of two
requirements the player fails.

**How to think about it.** Two booleans give four combinations, but
only three are bad. Spell each out with `elif`:

- both ok: enter
- level low, key ok: "Level too low."
- level ok, key missing: "Missing the key."
- both wrong: "Level too low and missing the key."

Branch order matters: handle the *most specific* failure first.

**Worked solution.**

```python
level = 12
has_key = True

if level >= 10 and has_key:
    print("You can enter the dungeon.")
elif level < 10 and not has_key:
    print("Level too low and missing the key.")
elif level < 10:
    print("Level too low.")
else:
    print("Missing the key.")
```

Output:

```text
You can enter the dungeon.
```

The combined failure is checked *before* the single ones. If
`elif level < 10` came first, it would catch the combined case too,
so that message would never show. Change `level` and `has_key` to test
all four combinations.

**Common mistakes.**

- Using `&&` or `||`. Python uses `and` and `or`.
- Forgetting that `not has_key` means *the key is missing*. Say it
  out loud: "not has key".

## Problem 3 — Grade letter

**Problem.** Standard A/B/C/D/F based on cutoffs.

**How to think about it.** Each branch checks the highest cutoff not
yet caught. With `elif`, once a branch matches, the rest are skipped.

**Worked solution.**

```python
score = int(input("Score (0-100): "))

if score >= 90:
    print("Grade: A")
elif score >= 80:
    print("Grade: B")
elif score >= 70:
    print("Grade: C")
elif score >= 60:
    print("Grade: D")
else:
    print("Grade: F")
```

Input:

```text
90
```

Output:

```text
Score (0-100): 90
Grade: A
```

**Common mistakes.**

- Listing the conditions from low to high. Putting `score >= 60`
  first catches every passing score, including 95, and gives them
  all a D.
- Using `>` instead of `>=`. A score of exactly 90 should be an A,
  not a B.

## Challenge — Largest of three

**Problem.** Three numbers, no `max()`, no loops. Print the
largest.

**How to think about it.** Compare them pair by pair. `a >= b` and
`a >= c` means `a` is the largest, or tied for it. If that fails, the
largest is `b` or `c`, and one more comparison decides. Because the
branches are an `if`/`elif`/`else` chain, exactly one `print` runs,
even when numbers tie.

**Worked solution.**

```python
a = 7
b = 12
c = 12

if a >= b and a >= c:
    print(a)
elif b >= c:
    print(b)
else:
    print(c)
```

Output:

```text
12
```

Trace through `a = 7`, `b = 12`, `c = 12`:

- `a >= b`? `7 >= 12` is False. First branch skipped.
- `b >= c`? `12 >= 12` is True. Prints `12`.

For `a = 12`, `b = 12`, `c = 5`:

- `a >= b`? `12 >= 12` is True.
- `a >= c`? `12 >= 5` is True.
- Both true, so print `a`, `12`. Done.

**Common mistakes.**

- Writing three separate `if` statements instead of one
  `if`/`elif`/`else` chain:

  ```python
  if a >= b and a >= c:
      print(a)
  if b >= a and b >= c:
      print(b)
  if c >= a and c >= b:
      print(c)
  ```

  Each `if` is checked on its own, so with `b` and `c` both `12` the
  program prints `12` twice.
- Comparing only two of the numbers, such as `if a >= b: print(a)`.
  That gives the wrong answer whenever `c` is the largest.

## Done?

The next chapter, **Boolean logic in depth**, digs into what `and`,
`or`, and `not` actually do. After that come **loops**, the way
to make a program repeat work.
