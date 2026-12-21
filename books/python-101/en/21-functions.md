# 21. Functions

You have called functions since Chapter 7: `print`, then `input`,
`int`, `random.randint` and `math.sqrt`. Now you write your own. A
**function** is a named piece of work that you can run again and
again by writing its name.

In Chapter 5 you broke a big job into small named steps. A function is
how you write one of those steps in Python.

## Defining and calling

The simplest function:

```python
def greet():
    print("Hello!")

greet()
greet()
```

Output:

```text
Hello!
Hello!
```

`def` starts a **definition**: the name `greet`, empty parentheses, and
a colon. The indented lines below are the **body** of the function, the
same kind of block as the body of an `if` (Chapter 16). Defining a
function does not run the body. Writing `greet()` **calls** the
function: Python runs the body, then carries on with the line after the
call.

Python runs a file from top to bottom, so the `def` must come before
the first call. Put your functions at the top of the file and the code
that calls them below.

## Parameters and arguments

A function can take values to work with. You name them in the
parentheses; these names are **parameters**:

```python
def greet(name):
    print(f"Hello, {name}!")

greet("Keiko")
greet("Budi")
```

Output:

```text
Hello, Keiko!
Hello, Budi!
```

The value you put in the call, such as `"Keiko"`, is an **argument**.
On each call, Python sets the parameter `name` to the argument, then
runs the body. With two parameters, the arguments are matched by
position: the first argument goes to the first parameter, the second
to the second:

```python
def add(a, b):
    print(f"{a} + {b} = {a + b}")

add(3, 4)
```

Output:

```text
3 + 4 = 7
```

The number of arguments must match the number of parameters.
`add(1, 2, 3)` stops the program:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/add.py", line 4, in <module>
    add(1, 2, 3)
    ~~~^^^^^^^^^
TypeError: add() takes 2 positional arguments but 3 were given
```

On Windows the path starts with `C:\Workspace\Python\` instead, with
`\` between folders.

With too few arguments, `add(1)`, the message is
`add() missing 1 required positional argument: 'b'`.

## Default values

A parameter can have a **default value**, written `name=value` in the
definition. If the call leaves that argument out, the default is used:

```python
def greet(name="World"):
    print(f"Hello, {name}!")

greet("Keiko")
greet()
```

Output:

```text
Hello, Keiko!
Hello, World!
```

Parameters with defaults come after the parameters without them.

## Keyword arguments

A call can also name the parameter it is filling: `name=value` inside
the call. This is a **keyword argument**. You have used them since
Chapter 9: `sep=` and `end=` are keyword arguments of `print`.

```python
def describe(name, level, hp=100):
    print(f"{name}: level {level}, {hp} HP")

describe("Keiko", 7)
describe(name="Budi", level=3, hp=40)
describe(level=12, name="Sari")
```

Output:

```text
Keiko: level 7, 100 HP
Budi: level 3, 40 HP
Sari: level 12, 100 HP
```

With keyword arguments the order in the call does not matter, and the
call says what each value is for. In one call, positional arguments
come first, then keyword arguments.

## `return`: handing a value back

A function can hand a value back to the line that called it, with
`return`:

```python
def square(n):
    return n * n

result = square(5)
print(result)
print(square(7))
print(square(3) + 1)
```

Output:

```text
25
49
10
```

The call `square(5)` is replaced by the value it returns, `25`, so you
can store it in a variable, print it, or use it in a calculation.
`return` also ends the function at once: lines after it in the body do
not run.

::: try-this
Open `exercises/21/01-square.py` and run it. Add a function `cube(n)`
that returns `n ** 3`, then add `print(cube(3))` at the end. The last
line of the output should be `27`.
:::

## `print` or `return`?

Both put something on the screen in a small test, so they are easy to
mix up. They do different jobs:

```python
def add_print(a, b):
    print(a + b)

def add_return(a, b):
    return a + b

x = add_print(2, 3)
y = add_return(2, 3)

print("x is", x)
print("y is", y)
```

Output:

```text
5
x is None
y is 5
```

- `add_print` shows `5` on the screen, then ends. It hands nothing
  back. A function with no `return` returns `None` (Chapter 17), so
  `x` is `None`.
- `add_return` shows nothing. It hands `5` back, so `y` is `5`, and
  the program can keep working with it.

A value that was only printed is gone: the program cannot add to it or
compare it. The usual rule: a function that works something out
returns the result, and the code that called it decides whether to
print it.

::: try-this
Open `exercises/21/04-print-vs-return.py` and run it. Then change the
last line to `print("y + 1 is", y + 1)` and run it. Change it again to
`print("x + 1 is", x + 1)`. The second change stops with a
`TypeError`, because `x` is `None` and `None + 1` has no meaning.
:::

## Functions that call functions

The body of a function can call other functions, including your own:

```python
def square(n):
    return n * n

def sum_of_squares(a, b):
    return square(a) + square(b)

print(sum_of_squares(3, 4))
```

Output:

```text
25
```

`sum_of_squares(3, 4)` calls `square(3)`, which returns `9`, then
`square(4)`, which returns `16`, and returns `9 + 16`. This is
decomposition from Chapter 5 in code: a bigger step is written with
smaller named steps, and each small step can be tested on its own.

::: try-this
Open `exercises/21/05-calling-functions.py` and run it. Copy your
`cube` function from `01-square.py` into this file, then add a function
`sum_of_cubes(a, b)` that uses it, and print `sum_of_cubes(1, 2)`. Then add a fourth `describe` call that uses
keyword arguments in an order of your choice.
:::

## Early `return`

Because `return` ends the function, you can handle a simple case first
and leave:

```python
def absolute(n):
    if n >= 0:
        return n
    return -n

print(absolute(5))
print(absolute(-7))
```

Output:

```text
5
7
```

No `else` is needed. If `n >= 0`, the function returns there and the
last line never runs. A check like this at the top of a function is
called a **guard**.

`return` on its own ends the function without handing back a value
(the call gives `None`).

Chapter 21a continues with functions that return more than one value,
and with where variables live.

## Homework

::: homework
### Problem 1 — Greet

Open `exercises/21/homework/01-greet.py`. Write a function
`greet(name)` that prints `Hello, <name>!`. Call it with three
different names.

### Problem 2 — is_even

Open `exercises/21/homework/02-is-even.py`. Write `is_even(n)` that
**returns** (not prints) `True` or `False` for whether `n` is even.
Print the result of calling it on 4, 7, 0 and -2.

### Problem 3 — Clamp

Open `exercises/21/homework/03-clamp.py`. Write `clamp(x, lo, hi)`
that returns `lo` if `x` is below `lo`, `hi` if `x` is above `hi`, and
`x` otherwise. Test it with three calls: one inside the range, one
below, one above.

### Challenge — Heal

Open `exercises/21/homework/05-heal.py`. Copy your `clamp` from
Problem 3 into the file. Write `heal(hp, amount)` that returns the new
HP after healing, never above 100, by calling `clamp`. Then write
`report(name, hp)` that prints `<name> has <hp> HP`. Call `heal` once
with keyword arguments, and print three reports: one that stays under
100, one that would go over 100, and one with HP 0.
:::

Stuck or finished? Open the
[homework solutions page](21-functions-solutions.html).
