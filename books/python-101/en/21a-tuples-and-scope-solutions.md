# 21a. Tuples and scope — Homework solutions

The `.py` solution files are in `exercises/21/homework/solutions/`.

## Problem 1 — Swap

**Problem.** `swap(a, b)` returns the two values in the opposite
order; the caller unpacks them back into the same names.

**How to think about it.** The body is one line: return `b` first,
then `a`. The function returns a tuple of two values, so the call
stands on the right of a two-name assignment: `x, y = swap(x, y)`.

**Worked solution.**

```python
def swap(a, b):
    return b, a

x = 1
y = 2

print(f"Before: x={x} y={y}")
x, y = swap(x, y)
print(f"After:  x={x} y={y}")
```

Output:

```text
Before: x=1 y=2
After:  x=2 y=1
```

This does the same as `x, y = y, x`. The function adds no power, but
it gives the step a name.

**Common mistakes.**

- Calling `swap(x, y)` without assigning the result. The function
  returns the swapped pair, but nothing stores it, so `x` and `y` keep
  their old values.
- Writing `x = swap(x, y)`. Then `x` holds the whole tuple `(2, 1)`
  and `y` is unchanged.

## Problem 2 — Smallest and largest

**Problem.** Return the smallest and the largest of three numbers,
using `if`.

**How to think about it.** Find each one the way you would on paper.
For the smallest: start by assuming the first number is the smallest,
then look at each of the others and keep it if it is smaller. The
largest works the same with `>`. Return both, separated by a comma.

**Worked solution.**

```python
def smallest_and_largest(a, b, c):
    smallest = a
    if b < smallest:
        smallest = b
    if c < smallest:
        smallest = c

    largest = a
    if b > largest:
        largest = b
    if c > largest:
        largest = c

    return smallest, largest

low, high = smallest_and_largest(7, 2, 9)
print(f"Smallest: {low}")
print(f"Largest: {high}")

low, high = smallest_and_largest(5, 5, 1)
print(f"Smallest: {low}")
print(f"Largest: {high}")
```

Output:

```text
Smallest: 2
Largest: 9
Smallest: 1
Largest: 5
```

**Common mistakes.**

- Using `elif` for the second check: `if b < smallest: ... elif c <
  smallest: ...`. When `b` is smaller than `a`, `c` is never checked,
  so `smallest_and_largest(7, 2, 1)` would give `2` instead of `1`.
- Putting `return smallest` in the middle. `return` ends the
  function, so the largest is never worked out. Return both at the
  end, in one line.

## Challenge — Score keeper

**Problem.** `add_points(n)` and `reset()` change a global score and a
global history list.

**How to think about it.** Go through each function and ask what it
does to each global. `add_points` assigns to `score` (`score = score +
n`), so it needs `global score`. It only calls `.append` on `history`,
which changes the list but does not assign the name, so `history`
needs no `global` line. `reset` assigns to `score`, so it needs
`global score` too.

**Worked solution.**

```python
score = 0
history = []

def add_points(n):
    global score
    score = score + n
    history.append(f"+{n}")

def reset():
    global score
    score = 0

add_points(10)
add_points(5)
print(score)
print(history)

reset()
print(score)
```

Output:

```text
15
['+10', '+5']
0
```

**Common mistakes.**

- Leaving out `global score` in `add_points`. The call stops with
  `UnboundLocalError`, as in `exercises/21/06-unbound-local.py`.
- Leaving out `global score` in `reset`. There is no error this time:
  `score = 0` creates a local `score`, which disappears when `reset`
  returns. The global keeps its old value, and the last line prints
  `15`.
- Adding `global history` to `add_points`. It does no harm, but it is
  not needed, and it hides which globals the function really assigns.

## Done?

Continue with [Chapter 22 — Lists](22-lists.html).
