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

## Problem 3 — First big square

**Problem.** Find the first number whose square is over 200.

**How to think about it.** Search pattern: start `first` at `None`,
check each number, store the first match and `break`. The range only
needs to be big enough to reach the answer; 100 is plenty.

**Worked solution.**

```python
first = None
for i in range(1, 101):
    if i * i > 200:
        first = i
        break
print(first)
```

Output:

```text
15
```

`14 × 14` is 196, `15 × 15` is 225.

**Common mistakes.**

- Forgetting `break`, so the loop runs on and `first` ends up as the
  last match, `100`, not the first.

## Challenge — Range stats in one pass

**Problem.** Total, even-count, and a divisible-by-9 flag from one loop.

**How to think about it.** Three variables, each set before the loop:
`total = 0` (accumulate), `evens = 0` (count), `has_nine = False`
(flag). Inside the loop each one gets its own line. Print all three
after the loop.

**Worked solution.**

```python
total = 0
evens = 0
has_nine = False

for i in range(1, 21):
    total = total + i
    if i % 2 == 0:
        evens = evens + 1
    if i % 9 == 0:
        has_nine = True

print("total", total)
print("evens", evens)
print("divisible by 9", has_nine)
```

Output:

```text
total 210
evens 10
divisible by 9 True
```

9 and 18 are in the range, so the flag is `True`.

**Common mistakes.**

- Writing three separate loops over the same range. One loop does all
  three jobs; that is the point of knowing the patterns.
- Using `elif` for the second test. Then an even number never reaches
  the divisible-by-9 check. Here 9 is odd, so the answer happens to come
  out right, but change the test to `i % 6 == 0` and the flag stays
  `False`, because 6, 12 and 18 are all even. The two tests are separate
  questions, so each needs its own `if`.

## Done?

That ends Part 4. You can branch with `if`, reason about truth with
`and`/`or`/`not`, repeat with every kind of loop, nest loops for grids,
and pick the right loop pattern. Part 4 has **two** mini-projects to
tie it together: the [Number Guessing Game](project-03-number-guess.html)
and then [Rock-Paper-Scissors](project-03a-rock-paper-scissors.html).
