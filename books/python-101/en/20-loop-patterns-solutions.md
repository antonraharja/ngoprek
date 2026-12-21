# 20. Loop patterns — Homework solutions

The `.py` solution files are in `exercises/20/homework/solutions/`.

## Problem 1 — Factorial

**Problem.** Work out `5!`, the numbers 1 through 5 multiplied
together.

**How to think about it.** Accumulate, but with `*` instead of `+`.
Start the product at `1`. Start at `0` and the answer is `0`, since
anything times zero is zero.

**Worked solution.**

```python
product = 1
for i in range(1, 6):
    product = product * i
print(product)
```

Output:

```text
120
```

`1 × 2 × 3 × 4 × 5` is 120.

**Common mistakes.**

- Starting with `product = 0`. Every multiplication then gives `0`.
- Writing `range(1, 5)`. That stops at 4 and prints `24`, which is `4!`.

## Problem 2 — Count multiples

**Problem.** Count numbers from 1 to 50 that divide evenly by 7.

**How to think about it.** Count pattern: a counter at `0`, and an `if`
inside the loop that adds one when `i % 7 == 0` (the remainder after
dividing by 7 is zero).

**Worked solution.**

```python
hits = 0
for i in range(1, 51):
    if i % 7 == 0:
        hits = hits + 1
print(hits)
```

Output:

```text
7
```

The seven numbers are 7, 14, 21, 28, 35, 42 and 49.

**Common mistakes.**

- Indenting `print(hits)` inside the loop. It then prints the counter
  on every turn, 50 lines instead of one.

## Problem 3 — First common multiple

**Problem.** Find the first number that divides evenly by both 6 and 8.

**How to think about it.** Search pattern: start `first` at `None`,
check each number, store the first match and `break`. The test has two
parts joined with `and` (Chapter 16): `i % 6 == 0` and `i % 8 == 0`.
The range only needs to be big enough to reach the answer; 100 is
plenty, since `6 × 8` is 48.

**Worked solution.**

```python
first = None
for i in range(1, 101):
    if i % 6 == 0 and i % 8 == 0:
        first = i
        break
print(first)
```

Output:

```text
24
```

`24` is `6 × 4` and `8 × 3`. Multiples of 6 below it (6, 12, 18) do not
divide by 8, and multiples of 8 below it (8, 16) do not divide by 6.

**Common mistakes.**

- Forgetting `break`, so the loop runs on and `first` ends up as the
  last match, `96`, not the first.
- Using `or` instead of `and`. Then `6` already passes, because it
  divides by 6.
- Answering `48` because it is `6 × 8`. That number works, but it is
  not the first.

## Challenge — Stats of five typed numbers

**Problem.** Total, count of negatives, and a zero flag, all from one
loop over five typed numbers.

**How to think about it.** Three variables, each set before the loop:
`total = 0` (accumulate), `negatives = 0` (count), `has_zero = False`
(flag). The loop runs five times with `_`, as in the largest-number
example, and reads one number per turn. Inside the loop each pattern
gets its own line. Print all three after the loop.

**Worked solution.**

```python
total = 0
negatives = 0
has_zero = False

for _ in range(5):
    n = int(input("Number: "))
    total = total + n
    if n < 0:
        negatives = negatives + 1
    if n == 0:
        has_zero = True

print("total", total)
print("negative", negatives)
print("any zero", has_zero)
```

Input:

```text
4
-2
0
-7
10
```

Output:

```text
Number: 4
Number: -2
Number: 0
Number: -7
Number: 10
total 5
negative 2
any zero True
```

`-2` and `-7` are negative, and `0` was typed, so the flag is `True`.

**Common mistakes.**

- Reading the numbers in one loop and working them out in a second
  loop. The first loop keeps only the last `n`, so the second has
  nothing to work with. Each number has to be used in the turn that
  reads it.
- Using `elif n == 0` after `if n < 0`. It happens to work here,
  because a number cannot be both, but the two tests are separate
  questions; with a test such as `n % 2 == 0` in the second place, an
  `elif` would skip every negative even number.
- Setting `has_zero = False` inside the loop. A later non-zero number
  would then reset the flag.

## Done?

That ends Part 4. You can branch with `if`, reason about truth with
`and`/`or`/`not`, repeat with every kind of loop, nest loops for grids,
and pick the right loop pattern. Part 4 has **two** mini-projects to
tie it together: the [Number Guessing Game](project-03-number-guess.html)
and then [Rock-Paper-Scissors](project-03a-rock-paper-scissors.html).
