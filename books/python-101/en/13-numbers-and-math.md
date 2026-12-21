# 13. Numbers and math

Games run on numbers: hit points, scores, positions, dice. This
chapter covers the two number types, arithmetic and the order Python
does it in, changing a number with `+=` and `-=`, rounding, the `math`
and `random` modules, and turning text into numbers.

## Integers and floats

Python has two common number types:

- **int**: a whole number with no decimal part: `0`, `7`, `-42`.
  Use it for things you count: lives, coins, levels.
- **float**: a number with a decimal point: `3.14`, `0.5`, `-1.0`.
  Use it for things you measure: speed, time, distance.

`7` is an int and `7.0` is a float. When an int and a float meet in a
calculation, the result is a float:

```python
print(type(7))
print(type(7.0))
print(7 + 0.5)
```

Output:

```text
<class 'int'>
<class 'float'>
7.5
```

## Arithmetic

| Operator | Name | Example | Result |
|----------|------|---------|--------|
| `+` | addition | `3 + 2` | `5` |
| `-` | subtraction | `7 - 4` | `3` |
| `*` | multiplication | `6 * 7` | `42` |
| `/` | division | `7 / 2` | `3.5` |
| `//` | floor division | `7 // 2` | `3` |
| `%` | remainder (modulo) | `7 % 3` | `1` |
| `**` | power | `2 ** 8` | `256` |

Three need a closer look.

**Division `/`** always gives a float, even when the answer is whole:
`6 / 3` is `2.0`, not `2`.

**Floor division `//`** divides and then rounds *down* to a whole
number. `7 // 2` is `3`. "Down" means toward the smaller number, so
`-7 // 2` is `-4`, not `-3`. With a float in it the result is a float
again: `7.0 // 2` is `3.0`.

**Remainder `%`** is what is left over after floor division.
`7 % 3` is `1` because 3 fits into 7 twice, with 1 left over. It is
the usual way to test whether a number is even: `n % 2` is `0` for
even numbers and `1` for odd ones.

::: try-this
Open `exercises/13/01-arithmetic.py`. Write down what you expect each
line to print, then run it and compare.
:::

## Order of operations

When a line has several operators, Python does not simply go left to
right. It follows the same order as math class:

1. Parentheses `( )` first.
2. Then `**`.
3. Then `*`, `/`, `//` and `%`.
4. Then `+` and `-`.

Operators on the same level are done left to right.

```python
print(2 + 3 * 4)
print((2 + 3) * 4)
print(10 - 4 - 3)
print(2 * 3 ** 2)
```

Output:

```text
14
20
3
18
```

`2 + 3 * 4` multiplies first (12), then adds (14). The parentheses in
`(2 + 3) * 4` make the addition happen first. `10 - 4 - 3` goes left
to right: 6, then 3. In `2 * 3 ** 2` the power comes first: 9, then
18.

When you are unsure, add parentheses. `base + (bonus * 2)` gives the
same answer as `base + bonus * 2` and is easier to read.

::: try-this
Open `exercises/13/05-order-of-operations.py`. Before running it,
work out the last two lines on paper. Then add parentheses to
`2 + 3 * 4` so it prints `20`.
:::

## Changing a number with `+=` and `-=`

Chapter 11 added to a variable with `coins = coins + 5`. That pattern
is so common that Python has a short form:

| Short form | Means |
|------------|-------|
| `hp += 10` | `hp = hp + 10` |
| `hp -= 25` | `hp = hp - 25` |
| `hp *= 2` | `hp = hp * 2` |

```python
hp = 100
hp -= 25
print(hp)
hp += 10
print(hp)
```

Output:

```text
75
85
```

## Rounding with `round()`

`round(x)` rounds to the nearest whole number. `round(x, 2)` keeps two
decimals:

```python
print(round(3.7))
print(round(3.14159, 2))
print(round(2.5))
print(round(3.5))
```

Output:

```text
4
3.14
2
4
```

A number exactly halfway, like `2.5`, goes to the nearest *even* whole
number, so `round(2.5)` is `2` and `round(3.5)` is `4`.

::: note
A float is stored in binary, and many decimals, like `0.1`, cannot be
stored exactly. `print(0.1 + 0.2)` prints `0.30000000000000004`. This
is normal in every programming language. When you show a float to the
player, use `round()` or a format spec like `{x:.2f}` (Chapter 12).
:::

::: try-this
Open `exercises/13/06-update-and-round.py` and run it. Add a line that
takes 1.5 away from a `speed` of `4.0` with `-=` and prints the
result.
:::

## The `math` module

A **module** is a file of extra functions that comes with Python. The
`math` module holds math helpers. A program loads it with `import math`
at the top of the file, and then writes `math.` before each name:

| Name | What it does |
|------|--------------|
| `math.floor(x)` | Rounds down: the whole number at or below `x`. `math.floor(3.7)` is `3`, `math.floor(-3.7)` is `-4`. |
| `math.ceil(x)` | Rounds up: the whole number at or above `x`. `math.ceil(3.2)` is `4`. |
| `math.sqrt(x)` | The square root. `math.sqrt(16)` is `4.0`. |
| `math.pi` | The number pi, `3.14159...` (a value, not a function). |

Three related functions are built into Python and need no import:

| Name | What it does |
|------|--------------|
| `abs(x)` | The value without its minus sign. `abs(-5)` is `5`. |
| `min(a, b)` | The smaller of the two. `min(7, 3)` is `3`. |
| `max(a, b)` | The larger of the two. `max(7, 3)` is `7`. |

```python
import math

print(math.floor(3.7))
print(math.ceil(3.2))
print(math.sqrt(16))
print(math.pi)
print(min(7, 3))
```

Output:

```text
3
4
4.0
3.141592653589793
3
```

Typing `floor(3.7)` without `math.` is a `NameError`: the name lives
inside the module.

::: try-this
Open `exercises/13/02-math-library.py`. Add a line that prints
`math.ceil(-3.2)`. Predict it first: is "up" from -3.2 equal to -3 or
-4?
:::

## Random numbers

The `random` module makes random numbers. Load it with `import random`:

- `random.randint(a, b)` gives a whole number from `a` to `b`, both
  ends included. `random.randint(1, 6)` is a six-sided die.
- `random.random()` gives a float from `0.0` up to, but not including,
  `1.0`.

```python
import random

print(random.randint(1, 6))
print(random.random())
```

The output is different every run, for example:

```text
4
0.779339964705454
```

::: try-this
Open `exercises/13/03-random.py` and run it three times. Then change
it to roll a twenty-sided die.
:::

## Turning text into a number

Text that looks like a number is still a string. `int()` turns it into
a whole number and `float()` into a decimal number. `int()` also turns
a float into an int by dropping the decimals:

```python
text = "42"
n = int(text)
print(n + 1)
print(float("3.14") * 2)
print(int(3.7))
print(int(float("3.5")))
```

Output:

```text
43
6.28
3
3
```

`int(3.7)` is `3`: `int()` cuts off the decimals, it does not round.
Use `round()` to round.

If the text is not a whole number, `int()` stops the program with a
`ValueError`, even for `"3.5"`:

```python
print(int("3.5"))
```

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/13/04-text-to-number.py", line 16, in <module>
    print(int("3.5"))
          ~~~^^^^^^^
ValueError: invalid literal for int() with base 10: '3.5'
```

"Invalid literal for int()" means "this text is not a whole number".
For `"3.5"` use `float()`, or `int(float("3.5"))` to get `3`.

::: try-this
Run `exercises/13/04-text-to-number.py`. Its last line crashes on
purpose. Change `"3.5"` to `"35"` and run it again.
:::

Chapter 15 needs these conversions: whatever the user types arrives as
a string, even digits.

## Homework

Homework starters are in `exercises/13/homework/`.

::: homework
### Problem 1 — Rectangle area

Open `exercises/13/homework/01-rectangle-area.py`. Two variables hold
a rectangle's `width` and `height`. Compute the area and print it with
a label, for example `Area: 24`.

### Problem 2 — Floor and ceil

Open `exercises/13/homework/02-floor-and-ceil.py`. A variable holds
the float `3.7`. Print it as it is, after `math.floor`, and after
`math.ceil`. Add one comment line explaining the difference between
floor and ceil.

### Problem 3 — Roll two dice

Open `exercises/13/homework/03-roll-two-dice.py`. Roll two six-sided
dice and print the results like this:

```text
Die 1: 4
Die 2: 6
Total: 10
```

Use `random.randint` for the rolls. Roll each die separately so the
two values are independent.

### Challenge — Hypotenuse

Open `exercises/13/homework/04-hypotenuse.py`. Two variables hold the
two short sides of a right triangle (`a` and `b`). Compute and print
the long side `c` (the hypotenuse) with the Pythagorean theorem:

```text
c = square root of (a squared + b squared)
```

Print all three values with labels. Show `c` with two decimals using
an f-string and the `:.2f` format spec from Chapter 12.
:::

Stuck or finished? Open the
[homework solutions page](13-numbers-and-math-solutions.html).
