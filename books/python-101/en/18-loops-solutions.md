# 18. Loops — Homework solutions

The `.py` solution files are in `exercises/18/homework/solutions/`.

## Problem 1 — Count to 20

**Problem.** Print 1 through 20 with a `while` loop.

**How to think about it.** A `while` loop needs a start value, a stop
condition, and an update. Start at 1, keep going while the number is
at most 20, add 1 each turn.

**Worked solution.**

```python
i = 1
while i <= 20:
    print(i)
    i = i + 1
```

The output below leaves out the lines from 4 to 18.

Output:

```text
1
2
3
...
19
20
```

**Common mistakes.**

- Forgetting `i = i + 1`. The condition stays True forever, so the
  loop never ends. Press Ctrl + C to stop it.
- Using `i < 20`, then missing 20. `<=` includes the endpoint.

## Problem 2 — Multiplication table of 7

**Problem.** Print `7 * i = result` for `i` from 1 to 12.

**How to think about it.** A `for` loop with `range(1, 13)`. Each turn
prints one line built from `i` and `7 * i`.

**Worked solution.**

```python
for i in range(1, 13):
    print(f"7 * {i} = {7 * i}")
```

Output:

```text
7 * 1 = 7
7 * 2 = 14
7 * 3 = 21
7 * 4 = 28
7 * 5 = 35
7 * 6 = 42
7 * 7 = 49
7 * 8 = 56
7 * 9 = 63
7 * 10 = 70
7 * 11 = 77
7 * 12 = 84
```

**Common mistakes.**

- Writing `range(1, 12)`. That stops at 11 and misses the last line.
  `range(start, stop)` excludes `stop`, so use `range(1, 13)` to reach 12.
- Confusing `7 * i` (the result) with `i` (the counter).

## Problem 3 — Stop at the threshold

**Problem.** Add 1, 2, 3, ... to a total. Stop once it exceeds 100.
Print the counter and the total.

**How to think about it.** Two variables: a counter that grows by 1
each turn, and a total that grows by the counter. The stop test,
`total > 100`, belongs in the middle of the block, right after the
total changes. That makes it an `if ... break` inside `while True:`.

**Worked solution.**

```python
i = 1
total = 0

while True:
    total = total + i
    if total > 100:
        break
    i = i + 1

print("Stopped at i =", i, "with total =", total)
```

Output:

```text
Stopped at i = 14 with total = 105
```

`1 + 2 + ... + 13` is 91, still not over 100. Adding 14 gives 105, the
first total over 100.

**Common mistakes.**

- Adding `i = i + 1` *before* adding to `total`. That adds the *next*
  `i`, not the current one, so the total skips 1.
- Putting the `break` after `i = i + 1`. Then the printed `i` is 15, one
  past the number that pushed the total over 100.

## Challenge — Sum 1..N

**Problem.** Read `n`, sum 1..n with a `for` loop, compare with the
formula `n * (n + 1) // 2`.

**How to think about it.** A `for` loop over `range(1, n + 1)` adds
each number to a total. The formula for the sum of the first `n` whole
numbers is `n * (n + 1) // 2`. Print both and check they match.

**Worked solution.**

```python
n = int(input("Enter a positive whole number n: "))

total = 0
for i in range(1, n + 1):
    total = total + i

print(f"Sum from 1 to {n} is {total}")
print(f"Formula gives {n * (n + 1) // 2}")
```

Input:

```text
10
```

Output:

```text
Enter a positive whole number n: 10
Sum from 1 to 10 is 55
Formula gives 55
```

`n * (n + 1)` is always even, so floor division `//` (Chapter 13) gives
a whole number with nothing dropped. With `/` the second line would show
`55.0`.

**Common mistakes.**

- Writing `range(1, n)`. That stops at `n - 1` and gives the wrong
  answer. Use `range(1, n + 1)` to include `n`.
- Forgetting to set `total` to `0` before the loop.
- Writing the formula as `n * n + 1 // 2`. Order of operations matters:
  the parentheses around `(n + 1)` are needed.

## Done?

You can now repeat work with `while` and `for`, stop with `break`, skip
with `continue`, and keep asking until the input is valid. Next,
**Nested loops** puts loops inside loops to build grids, and **Loop
patterns** names the jobs loops do most. Then Part 4's two
mini-projects, the [Number Guessing Game](project-03-number-guess.html)
and [Rock-Paper-Scissors](project-03a-rock-paper-scissors.html), combine
decisions and repetition.
