# 20. Loop patterns

Most loops in this book are one of four shapes. Name them and you stop inventing
each loop from scratch; you reach for the one that fits. The four are
**accumulate**, **count**, **search**, and **flag**, each doing one small
job. The examples loop over a range of numbers, but the shapes work on
anything you can loop over.

## 1. Accumulate: build up a result

Keep a variable and change it on every turn of the loop. The running
total is the classic case:

```python
total = 0
for i in range(1, 11):
    total = total + i
print(total)
```

Output:

```text
55
```

The shape is always: set a start value *before* the loop, update it
*inside*, use it *after*. The same shape builds a string (start with
`""`, add a piece each turn) and multiplies (start with `1`).

### Keeping the largest

Finding the largest value is also accumulating: instead of adding, keep
the biggest number seen so far. This program reads five numbers:

```python
biggest = None
for _ in range(5):
    n = int(input("Number: "))
    if biggest is None or n > biggest:
        biggest = n
print("Largest:", biggest)
```

Input:

```text
4
-2
17
9
12
```

Output:

```text
Number: 4
Number: -2
Number: 17
Number: 9
Number: 12
Largest: 17
```

`biggest` starts as `None` (Chapter 17), meaning "no number seen yet",
so the first number always becomes `biggest`. Starting at `0` instead
would give the wrong answer when every number typed is negative. The
loop variable is `_` because the block does not use it (Chapter 18).

The test `biggest is None or n > biggest` relies on `or` skipping its
second side (Chapter 17). On the first turn `biggest is None` is True,
so `n > biggest` never runs. That matters: Python cannot compare a
number with `None`, and `n > None` stops the program with
`TypeError: '>' not supported between instances of 'int' and 'NoneType'`.

::: try-this
Open `exercises/20/02-max.py`. Run it with five negative numbers. Then
change it to keep the *smallest* number instead.
:::

## 2. Count: how many match?

A counter is an accumulator that goes up by one, but only when a test
passes. "How many numbers from 1 to 30 divide evenly by 3?"

```python
hits = 0
for i in range(1, 31):
    if i % 3 == 0:
        hits = hits + 1
print(hits)
```

Output:

```text
10
```

The `if` inside the loop is the test; `hits = hits + 1` is the tally.

## 3. Search: find the first match and stop

When you only need the *first* value that fits, `break` out the moment
you find it; there is no point continuing:

```python
first = None
for i in range(1, 101):
    if i * i > 50:
        first = i
        break
print(first)
```

Output:

```text
8
```

`7 × 7` is 49, `8 × 8` is 64, the first square over 50. `first` starts
as `None`. If nothing matched, it would stay `None`, a "not found"
answer you can test with `if first is None:`.

## 4. Flag: did *any* turn match?

Sometimes you want a yes or no, not the value: "is any number from 1 to
20 divisible by 7?" Keep a boolean that starts `False` and changes to
`True` the moment you see a match:

```python
found = False
for i in range(1, 21):
    if i % 7 == 0:
        found = True
print(found)
```

Output:

```text
True
```

7 and 14 are in the range. Once `found` is `True` the answer cannot
change, so a `break` after it saves the remaining turns; then the flag
is a search. Flag and search are close relatives.

::: try-this
Open `exercises/20/01-patterns.py`. It accumulates the sum of 1 to 20.
Add the count pattern below it to print how many numbers in that range
divide evenly by 3.
:::

To skip some values inside any of these patterns, `continue`
(Chapter 18) jumps to the next turn.

## Mixing the patterns

Real programs combine these. One loop can **accumulate** a total,
**count** how many fit a rule, and **flag** whether something special
appeared, all at once:

```python
total = 0
evens = 0
has_multiple_of_5 = False

for i in range(1, 11):
    total = total + i                        # accumulate
    if i % 2 == 0:
        evens = evens + 1                    # count
    if i % 5 == 0:
        has_multiple_of_5 = True             # flag

print("total", total)
print("evens", evens)
print("multiple of 5?", has_multiple_of_5)
```

Output:

```text
total 55
evens 5
multiple of 5? True
```

One loop, three patterns, three answers.

## Homework

Homework files are in `exercises/20/homework/`.

::: homework
### Problem 1 — Factorial

Open `exercises/20/homework/01-product.py`. The **factorial** of 5,
written `5!`, is `1 × 2 × 3 × 4 × 5`. Using the accumulate pattern,
multiply the numbers 1 to 5 together and print the result. (Hint: a
product starts at `1`, not `0`, since anything times zero is zero.)

### Problem 2 — Count multiples

Open `exercises/20/homework/02-count-multiples.py`. Using the count
pattern, print how many numbers from 1 to 50 divide evenly by 7.

### Problem 3 — First common multiple

Open `exercises/20/homework/03-first-big.py`. Use the search pattern to
find and print the first number from 1 upward that divides evenly by
both 6 and 8, stopping with `break`.

### Challenge — Stats of five typed numbers

Open `exercises/20/homework/04-stats.py`. Read five whole numbers with
`int(input("Number: "))`. In one loop, work out three things: their
total (accumulate), how many were negative (count), and whether any
was `0` (flag). Print them after the loop:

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
:::

Stuck or finished? Open the
[homework solutions page](20-loop-patterns-solutions.html).
