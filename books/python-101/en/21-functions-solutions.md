# 21. Functions — Homework solutions

The `.py` solution files are in `exercises/21/homework/solutions/`.

## Problem 1 — Greet

**Problem.** A function `greet(name)` that prints a greeting, called
three times.

**How to think about it.** One parameter, one `print` line in the
body. Each call passes a different string as the argument.

**Worked solution.**

```python
def greet(name):
    print(f"Hello, {name}!")

greet("Keiko")
greet("Budi")
greet("World")
```

Output:

```text
Hello, Keiko!
Hello, Budi!
Hello, World!
```

**Common mistakes.**

- Forgetting the colon at the end of `def greet(name):`. Python stops
  with a `SyntaxError` before running anything.
- Calling `greet("Keiko")` above the `def`. Python has not read the
  definition yet and stops with a `NameError`.
- Writing `greet()` with no argument. The function needs one, and the
  call stops with `TypeError: greet() missing 1 required positional
  argument: 'name'`.

## Problem 2 — is_even

**Problem.** Return `True` or `False` for whether `n` is even. No
printing inside the function.

**How to think about it.** A number is even when the remainder after
dividing by 2 is 0: `n % 2 == 0`. That comparison is already `True` or
`False`, so the function can return it directly. The caller prints.

**Worked solution.**

```python
def is_even(n):
    return n % 2 == 0

print(is_even(4))
print(is_even(7))
print(is_even(0))
print(is_even(-2))
```

Output:

```text
True
False
True
True
```

**Common mistakes.**

- Printing inside the function instead of returning. The calls then
  print the answer and then `None`, because the function returns
  nothing.
- Writing four lines where one is enough:

  ```python
  def is_even(n):
      if n % 2 == 0:
          return True
      else:
          return False
  ```

  It works, but `n % 2 == 0` is already the `True` or `False` you
  want.

## Problem 3 — Clamp

**Problem.** `clamp(x, lo, hi)` returns `x` kept inside the range from
`lo` to `hi`.

**How to think about it.** Two guards at the top handle the cases
outside the range. If neither returns, `x` is inside the range and is
returned unchanged.

**Worked solution.**

```python
def clamp(x, lo, hi):
    if x < lo:
        return lo
    if x > hi:
        return hi
    return x

print(clamp(5, 0, 10))
print(clamp(-3, 0, 10))
print(clamp(99, 0, 10))
```

Output:

```text
5
0
10
```

The two `if` blocks need no `elif` or `else`: each one returns, so
once one of them matches, the rest of the body does not run.

**Common mistakes.**

- Expecting `clamp(99, 0, 10)` to give `99`. The job of `clamp` is to
  keep the result inside the range, so it gives `10`.
- Swapping the arguments: `clamp(0, 10, 99)` means `x` is `0`, `lo` is
  `10` and `hi` is `99`, and returns `10`. The order of the parameters
  is the order of the arguments.

## Challenge — Heal

**Problem.** `heal(hp, amount)` returns the new HP, never above 100,
using `clamp`. `report(name, hp)` prints the HP.

**How to think about it.** Healing adds: the new HP is `hp + amount`.
Keeping it between 0 and 100 is exactly what `clamp` does, so `heal`
is one line that calls `clamp`. `report` only prints, so it returns
nothing. A call like `report("Keiko", heal(40, 30))` runs `heal`
first, then passes its result to `report`.

**Worked solution.**

```python
def clamp(x, lo, hi):
    if x < lo:
        return lo
    if x > hi:
        return hi
    return x

def heal(hp, amount):
    return clamp(hp + amount, 0, 100)

def report(name, hp):
    print(f"{name} has {hp} HP")

report("Keiko", heal(hp=40, amount=30))
report("Budi", heal(90, 25))
report("Sari", 0)
```

Output:

```text
Keiko has 70 HP
Budi has 100 HP
Sari has 0 HP
```

**Common mistakes.**

- Printing inside `heal` instead of returning. `report` then receives
  `None` and prints `Keiko has None HP`.
- Writing the limit check again inside `heal` instead of calling
  `clamp`. It works, but the same check now lives in two places, and a
  fix to one is easy to forget in the other.
- Mixing up keyword names: `heal(health=40, amount=30)` stops with
  `TypeError: heal() got an unexpected keyword argument 'health'`. The
  keyword must be the parameter name.

## Done?

Continue with [Chapter 21a — Tuples and scope](21a-tuples-and-scope.html).
