# 21a. Tuples and scope

This page continues Chapter 21. It covers functions that return more
than one value, and where the variables of a program live.

## Tuples

A **tuple** is a group of values written with commas, usually inside
parentheses:

```python
point = (3, 4)
print(point)
print(point[0])
print(point[1])
```

Output:

```text
(3, 4)
3
4
```

You read one value with its position in square brackets, the same way
you read one character of a string in Chapter 14: the first value is
at position `0`.

**Unpacking** puts each value of a tuple into its own variable, in
order:

```python
point = (3, 4)
x, y = point
print(x)
print(y)
```

Output:

```text
3
4
```

The number of names on the left must match the number of values. The
two-variable assignment `name, level = "Keiko", 7` from Chapter 11 is
the same thing: the right side is a tuple without parentheses, and the
left side unpacks it.

## Swapping two variables

Unpacking also swaps the values of two variables in one line:

```python
a = 1
b = 2
a, b = b, a
print(a, b)
```

Output:

```text
2 1
```

Python first builds the tuple on the right, `(2, 1)`, from the old
values, then unpacks it into `a` and `b`. Without unpacking you would
need a third variable to hold one value while you overwrite it.

A tuple cannot be changed after it is made. `point[0] = 5` stops the
program:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/point.py", line 2, in <module>
    point[0] = 5
    ~~~~~^^^
TypeError: 'tuple' object does not support item assignment
```

On Windows the path starts with `C:\Workspace\Python\` instead, with
`\` between folders.

To get a different point, make a new tuple: `point = (5, 4)`.

## Returning more than one value

A function returns one value, but that value can be a tuple. Write the
values after `return` with commas:

```python
def divide(a, b):
    return a // b, a % b

q, r = divide(17, 5)
print(q, r)

result = divide(20, 6)
print(result)
print(result[0])
```

Output:

```text
3 2
(3, 2)
3
```

`divide(17, 5)` returns the tuple `(3, 2)`: the result of `17 // 5`
and the remainder `17 % 5`. The first call unpacks it into `q` and
`r`. The second keeps the whole tuple in `result`.

::: try-this
Open `exercises/21/02-divmod.py` and run it. Add a call
`divide(100, 7)`, unpack the result, and print it as
`100 / 7 = 14 remainder 2`.
:::

## Local variables

A variable created inside a function is a **local variable**. It
exists only while that call runs. When the function returns, it is
gone, and the next call starts without it:

```python
def counter_step():
    count = 0
    count = count + 1
    return count

print(counter_step())
print(counter_step())
print(counter_step())
```

Output:

```text
1
1
1
```

Every call makes a new `count`, sets it to `0`, then to `1`. Parameters
are local variables too. Two functions can each have a local called
`count` without affecting each other.

A variable created outside every function, at the top level of the
file, is a **global variable**. It exists until the program ends.

## Reading a global, assigning a global

A function can read a global variable with no extra code:

```python
greeting = "Welcome"

def greet(name):
    print(f"{greeting}, {name}!")

greet("Keiko")
```

Output:

```text
Welcome, Keiko!
```

Assigning is different. If a function assigns to a name anywhere in
its body, Python treats that name as a local variable for the whole
function. `exercises/21/06-unbound-local.py` crashes because of this:

```python
score = 0

def add_point():
    score = score + 1

add_point()
print(score)
```

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/21/06-unbound-local.py", line 14, in <module>
    add_point()
    ~~~~~~~~~^^
  File "/home/keiko/Workspace/Python/exercises/21/06-unbound-local.py", line 12, in add_point
    score = score + 1
            ^^^^^
UnboundLocalError: cannot access local variable 'score' where it is not associated with a value
```

On Windows the path starts with `C:\Workspace\Python\` instead, with
`\` between folders. The traceback has two `File` lines: the call on
line 14, and the line inside `add_point` where the error happened. `score = score + 1` assigns to `score`, so
inside `add_point` the name `score` is a local. The right side reads
that local before it has a value.

To assign to the global, put a `global` line at the top of the
function body:

```python
total = 0

def step():
    global total
    total = total + 1
    return total

print(step())
print(step())
print(step())
```

Output:

```text
1
2
3
```

`global total` tells Python that `total` inside `step` is the global
`total`, not a new local. The value now carries over from one call to
the next.

::: try-this
Run `exercises/21/06-unbound-local.py` and read the error. Fix it by
adding one line to `add_point`. Then open
`exercises/21/03-counter-scope.py` and run it to compare
`counter_step` with `step`.
:::

## Changing a global list

A **list** (Chapter 22) holds several values in square brackets, such
as `["torch", "rope"]`. `inventory.append(item)` adds `item` to the
end of the list `inventory`. A function can do this to a global list
without a `global` line:

`[]` is an empty list.

```python
inventory = []

def pick_up(item):
    inventory.append(item)
    print(f"You pick up the {item}.")

pick_up("torch")
pick_up("rope")
print(inventory)
```

Output:

```text
You pick up the torch.
You pick up the rope.
['torch', 'rope']
```

`.append` changes the list itself. The name `inventory` is only read,
never assigned, so it stays the global. The line
`inventory = ["sword"]` inside a function would be an assignment, and
would need `global inventory`.

| Inside the function | Example | `global` needed? |
|---|---|---|
| Read a global | `print(greeting)` | No |
| Assign to a global | `score = score + 1` | Yes |
| Change the contents of a global list | `inventory.append("torch")` | No |
| Assign a new list to a global name | `inventory = []` | Yes |

::: try-this
Open `exercises/21/07-global-list.py` and run it. Add a function
`shout()` that prints `greeting` in upper case with `.upper()`
(Chapter 12), and call it after `greet("Keiko")`. It only reads
`greeting`, so it needs no `global` line. The new line of output is
`WELCOME`.
:::

Use `global` sparingly. A program in which many functions change many
globals is hard to follow, because any function might have changed any
value. Chapter 26 shows classes, a cleaner way to keep data and the
functions that change it together.

## Homework

::: homework
### Problem 1 — Swap

Open `exercises/21/homework/04-swap.py`. Write `swap(a, b)` that
returns the two values in the opposite order. Create two variables
`x` and `y`, print them, call `swap(x, y)` and unpack the result back
into `x` and `y`, then print them again.

### Problem 2 — Smallest and largest

Open `exercises/21/homework/06-min-max.py`. Write
`smallest_and_largest(a, b, c)` that returns two values: the smallest
of the three numbers and the largest. Use `if`, not `min` or `max`.
Unpack the result and print both. Test it with `7, 2, 9` and with
`5, 5, 1`.

### Challenge — Score keeper

Open `exercises/21/homework/07-score.py`. It has a global `score` and
a global list `history`. Write `add_points(n)`, which adds `n` to
`score` and appends the text `+<n>` to `history`, and `reset()`, which
sets `score` back to `0`. Give a `global` line only to the functions
that need one.
:::

Stuck or finished? Open the
[homework solutions page](21a-tuples-and-scope-solutions.html).
After that, continue with [Chapter 22 — Lists](22-lists.html).
