# 04. Tracing a program by hand — Homework solutions

These are paper problems, so the "solution" is the finished trace and
output. Compare your table to this one. A wrong output is almost always
one row with the new value in the wrong column, or a skipped loop round.

## Problem 1 — Sum of a countdown

**Problem.** Trace the down-counting loop and give the printed value.

**How to think about it.** `i` starts at 5 and drops by 1 each round
down to 1, adding the current `i` to `s`.

**Worked trace.**

| Round (`i`) | s before | s after |
|-------------|----------|---------|
| 5           | 0        | 5       |
| 4           | 5        | 9       |
| 3           | 9        | 12      |
| 2           | 12       | 14      |
| 1           | 14       | 15      |

Output:

```text
15
```

It is just 5 + 4 + 3 + 2 + 1.

**Common mistakes.**

- Stopping at 0, or adding 0 as a sixth round. `range(5, 0, -1)` stops
  *before* 0, so the last round has `i` as 1. Adding 0 changes nothing
  here, but in other loops the extra round is a real bug.
- Starting at 4. The first number in `range` is included: the first
  round has `i` as 5.

## Problem 2 — Building a string

**Problem.** Trace the string being glued together three times.

**How to think about it.** `out` starts empty (`""`). Each round sticks
`"ha"` onto the end of what `out` holds.

**Worked trace.**

| Round (`i`) | out before | out after |
|-------------|------------|-----------|
| 0           | `""`       | `ha`      |
| 1           | `ha`       | `haha`    |
| 2           | `haha`     | `hahaha`  |

Output:

```text
hahaha
```

**Common mistakes.**

- Writing `ha ha ha` with spaces. The program has none — `+` glues the
  pieces with nothing between.
- Writing `hahahaha` (four times). `range(3)` gives three rounds: 0, 1
  and 2.

## Problem 3 — The swap

**Problem.** Trace the three-line swap and give the final output.

**How to think about it.** `temp` holds a copy of `a` so its old value
is not lost when `a` is overwritten next.

**Worked trace.**

| Line          | a | b | temp |
|---------------|---|---|------|
| `a = 2`       | 2 |   |      |
| `b = 7`       | 2 | 7 |      |
| `temp = a`    | 2 | 7 | 2    |
| `a = b`       | 7 | 7 | 2    |
| `b = temp`    | 7 | 2 | 2    |

Output:

```text
7 2
```

`print(a, b)` puts a space between the two values.

**What `temp` does.** It is a holding spot. Without it, `a = b`
overwrites `a` before the old `a` reaches `b`, so both end up as 7.

**Common mistakes.**

- Doing the lines in the wrong order, for example `a = b` before
  `temp = a`. Then `temp` copies the new `a` (7), the 2 is lost, and
  the output is `7 7`.
- Answering `2 7`. The swap does change both values: read the last two
  rows of the table.

## Challenge — Spot the surprise

**Problem.** Trace the discount program, where `price` and `discount`
each change more than once.

**How to think about it.** Each line uses the values the names hold
*at that moment*, which is the last value written in their column.
`price = price - discount` reads the current `price`, subtracts, and
writes the result back into `price`.

**Worked trace.**

| Line                         | price | discount |
|------------------------------|-------|----------|
| `price = 100`                | 100   |          |
| `discount = 20`              | 100   | 20       |
| `price = price - discount`   | 80    | 20       |
| `discount = discount + 10`   | 80    | 30       |
| `price = price - discount`   | 50    | 30       |

Output:

```text
50
```

**Why.** The second subtraction used 30, because `discount` had
become 30 on the line before it. It also started from 80, not 100,
because the first subtraction had already changed `price`.

**Common mistakes.**

- Answering 70: subtracting 30 from 100, forgetting that `price` had
  already dropped to 80.
- Answering 60: subtracting 20 twice, forgetting that `discount` had
  changed to 30.

## Done?

You can now read a program and say what it will do before running it.
The next chapter — **Naming and decomposition** — covers the other half
of reading well: clear names, and chopping a big job into small ones, so
the trace is easy from the start.
