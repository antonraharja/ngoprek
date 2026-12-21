# 11. Variables and types

Up to now every value was typed directly inside a `print` call. A
value needed in three places had to be typed three times, and changing
it meant finding all three. A **variable** fixes that: it is a name
that stands for a value, so you write the value once and use the name
everywhere else. Chapter 4 traced variables on paper; now you create
them in code.

## Creating a variable

```python
name = "Keiko"
print(name)
```

Output:

```text
Keiko
```

Two things happen in the first line:

- `name` is the variable's name. You pick it.
- `=` is the **assignment** operator. It stores the value on the right
  under the name on the left. It does **not** mean "is equal to" the
  way it does in math. Read `name = "Keiko"` as "name gets the value
  Keiko".

The first time a name gets a value, Python creates the variable. After
that, `print(name)` prints the value the name holds. There are no
quotes around `name` in `print(name)`: quotes mean "this exact text",
no quotes mean "the value of this name".

## Changing a variable

A variable can get a new value. Use `=` again:

```python
score = 0
print(score)
score = 50
print(score)
```

Output:

```text
0
50
```

The new value replaces the old one. Python runs the lines from top to
bottom, so the first `print` runs while `score` still holds `0`.

::: try-this
Open `exercises/11/01-variables.py`. Change the starting value of
`score` and run the file. Only the first number printed changes,
because the line `score = 50` replaces the value before the second
`print`.
:::

## Using a variable to change itself

A game often adds to a value that is already there: a few more coins,
one more point. The same name can be on both sides of `=`:

```python
coins = 10
coins = coins + 5
print(coins)
```

Output:

```text
15
```

Python always works out the right side first. In `coins = coins + 5`
it reads the current value of `coins` (10), adds 5, and then stores
the result (15) back under `coins`. In math `coins = coins + 5` would
be impossible; in Python it means "coins gets its old value plus 5".

The same steps as a trace table from Chapter 4:

| Line                | coins |
|---------------------|-------|
| `coins = 10`        | 10    |
| `coins = coins + 5` | 15    |

::: try-this
Open `exercises/11/04-add-to-score.py`. It adds 5 coins twice. Add
one more line that takes away 3 coins, then print the result.
:::

## Using a name before it has a value

A variable exists only after a line gives it a value. Using the name
before that line runs is the `NameError` from Chapter 10:

```python
print(lives)
lives = 3
```

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/11/05-name-error.py", line 7, in <module>
    print(lives)
          ^^^^^
NameError: name 'lives' is not defined
```

The `File` line shows the full path of the file. On Windows it starts
with `C:\Workspace\Python\`. Python runs top to bottom: when it reaches
`print(lives)`, the line `lives = 3` has not run yet. Swap the two lines
and the program works.

::: try-this
Run `exercises/11/05-name-error.py` and read the error. Then swap its
last two lines so that `lives = 3` comes first, and run it again.
:::

## Types

Every value has a **type**, which says what kind of value it is. The
four types you need now:

- **str** (short for string): text, written between quotes:
  `"hello"`, `'a'`, `""` (the empty string).
- **int** (short for integer): a whole number with no decimal point:
  `0`, `-7`, `42`.
- **float**: a number with a decimal point: `3.14`, `0.5`, `-1.0`.
- **bool**: a yes/no value. It has exactly two values, `True` and
  `False`, with no quotes and with a capital letter. `true` in lower
  case is a `NameError`. Chapter 16 uses them to make decisions.

One more value: `None` means "no value", and its type is `NoneType`.

`type()` is a built-in function that tells you the type of a value:

```python
print(type("hello"))
print(type(7))
print(type(3.14))
print(type(True))
print(type(None))
```

Output:

```text
<class 'str'>
<class 'int'>
<class 'float'>
<class 'bool'>
<class 'NoneType'>
```

Read `<class 'int'>` as "the type is int". The word `class` is
Python's word for a type; Chapter 26 shows how to make your own.

`"7"` and `7` look alike but are different types: `"7"` is a str
(text that happens to be a digit), `7` is an int. That is why
`"7" + 1` was a `TypeError` in Chapter 10.

::: try-this
Open `exercises/11/02-types.py` and run it. Add a line that prints
the type of `"7"` and one that prints the type of `7.0`, and predict
the answers first.
:::

## Variable names

You pick variable names, but Python has rules:

- They can contain letters, digits, and the underscore `_`.
- They cannot **start** with a digit. `level1` is fine; `1level` is
  not.
- They are **case sensitive**. `Score`, `score`, and `SCORE` are three
  different names.
- They cannot be one of Python's **keywords**, the words that already
  mean something in Python, such as `if`, `for`, `while`, `class`,
  `def`, `import`, `True`, `False` and `None`. Python has about 35 of
  them, and you will meet most later. `class = "Mage"` is a
  `SyntaxError`.

Beyond the rules, two habits:

- **Choose meaningful names.** `player_name` beats `n`. `hit_points`
  beats `hp` once code gets long, though `hp` is fine in a short
  program.
- **Lower case with underscores** is the usual Python style:
  `max_score`, `enemy_count`. This style is called snake_case.

## Printing variables with f-strings

Chapter 9 printed a label and a value with a comma, and that works
with variables too:

```python
level = 7
print("Level:", level)
```

Output:

```text
Level: 7
```

An **f-string** puts values inside the text itself. It starts with
the letter `f` right before the opening quote, and each name in curly
braces `{}` is replaced by its value:

```python
name = "Keiko"
level = 7
print(f"Level: {level}")
print(f"{name} is level {level}.")
print(f"Next level: {level + 1}")
```

Output:

```text
Level: 7
Keiko is level 7.
Next level: 8
```

The braces can hold a calculation too: `{level + 1}` is worked out
and the result is put in the text. An f-string works with any type,
so there is no need for `str()`. The comma form adds a space between
the values for you; in an f-string you write every space yourself.

::: try-this
Open `exercises/11/06-f-strings.py`. Add a variable `hp` with the value
`95` and a line that prints `Keiko has 95 HP` using an f-string.
Forget the `f` on purpose once and look at what prints.
:::

## Several variables on one line

Python can give several names their values on one line. Names on the
left pair with values on the right by position:

```python
name, level = "Keiko", 7
print(name, level)
```

Output:

```text
Keiko 7
```

The number of names on the left must match the number of values on
the right.

::: try-this
Open `exercises/11/03-multi-assignment.py`. Add a third name `hp` and
a third value `95` to the same line, and print all three.
:::

## Homework

Homework starters are in `exercises/11/homework/`.

::: homework
### Problem 1 — Player vitals

Open `exercises/11/homework/01-player-vitals.py`. Create four
variables called `name`, `level`, `hit_points`, and `alive`, with
values of your choice. The first must be a string, the next two whole
numbers, and the fourth a boolean. Print each on its own line with a
label, like `Name: Keiko`.

### Problem 2 — Type checker

Open `exercises/11/homework/02-type-checker.py`. Use `type()` to print
the type of each of these five values, one per line:

- the string `"world"`,
- the integer `42`,
- the float `3.14`,
- the boolean `False`,
- `None`.

### Problem 3 — Rename and reassign

Open `exercises/11/homework/03-rename-and-reassign.py`. The starter
file has three variables `a`, `b`, and `c`. Rename them to something
meaningful for their values and print all three on one line after the
label `Before:`. Then give all three new values and print them again
on one line after the label `After:`.

### Challenge — The None mystery

Open `exercises/11/homework/04-none-mystery.py`. Give a variable the
value `None`, then print its type. Then give it a string value and
print its type again. Add a short comment block (several lines
starting with `#`) explaining, in your own words, what `None` means.
:::

Stuck or finished? Open the
[homework solutions page](11-variables-and-types-solutions.html).
