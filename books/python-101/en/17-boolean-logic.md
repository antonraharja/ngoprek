# 17. Boolean logic in depth

Chapter 16 used `and`, `or`, and `not` to join conditions. This chapter
looks closer: the value `None`, how `and` and `or` skip work, a short
way to give a value a default, and a one-line way to pick between two
values.

## Truthy and falsy, again

Recall from Chapter 16: in a condition, **`False`**, **`None`**, **`0`**,
**`0.0`**, and **`""`** count as false. Python calls those **falsy** and
everything else **truthy**. (The empty list `[]`, from Chapter 22, is
falsy too.) The built-in function `bool()` shows which
one a value is:

```python
print(bool(0))
print(bool(""))
print(bool(None))
print(bool(1))
print(bool("hi"))
print(bool("0"))
```

Output:

```text
False
False
False
True
True
True
```

The last one is `True`: `"0"` is a string with one character in it, not
the number zero.

## `None` and `is None`

`None` is Python's value for "nothing here": no key picked up yet, no
winner decided yet. It is not `0` and not `""`; it is its own value.

To ask whether a variable holds `None`, write `is None`. To ask the
opposite, write `is not None`:

```python
key = None
if key is None:
    print("You need a key.")

key = "silver key"
if key is not None:
    print("You have the " + key + ".")
```

Output:

```text
You need a key.
You have the silver key.
```

`if not key:` would also catch `None`, but it treats `0` and `""` the
same way. When `0` is a real value (zero lives, a score of 0), test with
`is None` so that `0` is not mistaken for "nothing".

::: try-this
Open `exercises/17/02-is-none.py`. Read the file and guess which line
never prints. Then run it.
:::

## Short-circuit: the second side is skipped

`and` and `or` stop as soon as the answer is certain:

- `a and b`: if `a` is falsy, the whole thing is false, so `b` is never
  looked at.
- `a or b`: if `a` is truthy, the whole thing is true, so `b` is never
  looked at.

This lets the first test *guard* the second:

```python
total = 90
count = 0
# the average is only worth working out when count is not zero,
# so the count check guards the division
if count > 0 and total / count > 20:
    print("high average")
else:
    print("no average to show")
```

Output:

```text
no average to show
```

Because `count > 0` is False, Python never works out `total / count`,
so there is no division by zero. It goes straight to the `else`.

## A default value with `or`

`or` does not only give back `True` or `False`. It gives back one of its
two sides: the left side if that is truthy, otherwise the right side.
That makes a short way to fill in a default:

```python
name = input("Name: ").strip() or "stranger"
print("Hello, " + name)
```

Input:

```text
Keiko
```

Output:

```text
Name: Keiko
Hello, Keiko
```

Press Enter without typing anything and `input()` returns `""`, which is
falsy, so `name` becomes `"stranger"`.

Output:

```text
Name: 
Hello, stranger
```

`or` falls back on *any* falsy value. If `0` or `""` is a value you want
to keep, test with `is None` instead.

::: note
`and` also gives back one of its sides: the left side if that is falsy,
otherwise the right side. `5 and 10` is `10`; `None and 10` is `None`.
Inside an `if` this works exactly like true and false, so you rarely
need to think about it.
:::

::: try-this
Open `exercises/17/01-default.py`. Run it and press Enter without
typing. Run it again and type `paper`.
:::

## `not` flips truthiness

`not` turns any value into a real boolean: `True` if it was falsy,
`False` if it was truthy:

```python
print(not None)
print(not 0)
print(not 1)
```

Output:

```text
True
True
False
```

## Picking one of two values: `a if condition else b`

Sometimes you want one of two values depending on a condition. An
`if`/`else` block works:

```python
lives = 1
if lives == 1:
    word = "life"
else:
    word = "lives"
```

Python also has a one-line form, the **conditional expression**:

```python
lives = 1
word = "life" if lives == 1 else "lives"
print(f"You have {lives} {word} left.")
```

Output:

```text
You have 1 life left.
```

Read it as: *`word` is `"life"` if `lives == 1`, else `"lives"`*. Use it
only for a short choice between two values. For anything longer, a
normal `if`/`else` block is easier to read.

::: try-this
Open `exercises/17/03-conditional-expression.py`. It prints the message
for 1 life and for 3 lives. Add a third case with `lives = 0`. Which
word does it pick?
:::

## Homework

Homework files are in `exercises/17/homework/`.

::: homework
### Problem 1 — Default color

Open `exercises/17/homework/01-default-color.py`. `fav` holds the
player's favorite color, or `None` when no color was chosen. Using
`or`, set `color` to `fav`, or to `"blue"` when `fav` has no value.
Then print `Your color is <color>`. Run it once with `fav = None` and
once with a real color.

### Problem 2 — Truthy table

Open `exercises/17/homework/02-truthy.py`. For each of these values,
print the value and `bool(value)` on one line: `0`, `""`, `None`,
`False`, `"hi"`, `1`.

### Problem 3 — Guarded first letter

Open `exercises/17/homework/03-guarded.py`. `name` holds a player name,
possibly the empty string `""`. Print `Capital first letter` only when
`name` is not empty and its first character is an uppercase letter;
otherwise print `No capital first letter`. The string method
`.isupper()` answers the second question: `"K".isupper()` is `True`,
`"k".isupper()` is `False`. `name[0]` must never run when `name` is
`""`, because an empty string has no index 0 (Chapter 14). Test it
with `""`, `"keiko"`, and `"Keiko"`.

### Challenge — First value that exists

Open `exercises/17/homework/04-first-value.py`. Three variables `a`,
`b`, `c` each hold a string (possibly the empty string `""`) or `None`.
In **one line**, print the first of them that is truthy, or `none` if
none of them is. Try different combinations.
:::

Stuck or finished? Open the
[homework solutions page](17-boolean-logic-solutions.html).
