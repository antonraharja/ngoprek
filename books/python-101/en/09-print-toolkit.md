# 09. The print toolkit

Since Chapter 7, `print` has been your window into a running program. It
does more than show one string. This chapter collects the tricks you use
from here on: several values at once, choosing what goes between them
and at the end, gluing text together, and empty lines.

## Several values, separated by spaces

Separate values with commas to give `print` more than one. It prints them
on one line with a **space** between each:

```python
print("Name", "Level", "HP")
print("Keiko", 7, 95)
```

Output:

```text
Name Level HP
Keiko 7 95
```

Two things to notice. Strings and numbers can be mixed in one `print`.
And numbers need no quotes: `7` is a number, `"7"` is a string that
holds the character 7.

`print` can also do sums. Python works out the sum first, then prints
the result:

```python
print(2 + 3)
print("Total:", 2 + 3)
```

Output:

```text
5
Total: 5
```

Chapter 13 covers arithmetic. For now, `+` between two numbers adds them.

## Choosing the separator: `sep=`

By default `print` puts one space between the values. You can choose
something else with `sep=`. It is a **named setting**: you write the
name of the setting, `=`, and its value, after the values to print, and
separated from them by a comma. `sep` is short for *separator*:

```python
print("Name", "Level", "HP", sep=", ")
print("Keiko", 7, 95, sep=", ")
print("a", "b", "c", sep=" | ")
```

Output:

```text
Name, Level, HP
Keiko, 7, 95
a | b | c
```

`sep=""` (an empty string, two quotes with nothing between) puts nothing
between the values.

## Choosing the ending: `end=`

By default `print` goes to a new line at the end. `end=` is another named
setting: it chooses what `print` writes after the last value instead:

```python
print("Loading", end="")
print("... done")
```

Output:

```text
Loading... done
```

Both calls land on the same line, because the first one ended with
nothing instead of a new line.

::: try-this
Open `exercises/09/02-sep-and-end.py` and run it. Then add lines at the
end of the file. First print `a`, `b` and `c` with `sep="-"`, so the line
reads `a-b-c`. Then print `Loading` and three single `.` with four
`print` calls, using `end=""` on all but the last, so they make one line:
`Loading...`.
:::

## Gluing text with `+`

Chapter 7 showed that `+` glues two strings into one, with nothing in
between, so you put every space in yourself. `+` only glues strings to strings. To glue a number to text, turn the
number into text first with `str()`. `str(95)` gives the string `"95"`:

```python
print("HP:" + str(95))
```

Output:

```text
HP:95
```

Without `str()`, Python stops with an error, because it does not glue a
string to a number. Here the line was run from a file named `hp.py`:

```python
print("HP:" + 95)
```

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/hp.py", line 1, in <module>
    print("HP:" + 95)
          ~~~~~~^~~~
TypeError: can only concatenate str (not "int") to str
```

On Windows the path starts with `C:\Workspace\Python\` instead, with `\`
between folders. *Concatenate* means "glue together", `str` is a string and `int` is a
whole number. Chapter 10 explains how to read such a message.

::: try-this
Open `exercises/09/01-comma-vs-glue.py` and run it. Each pair of lines
prints the same thing, once with commas and once with `+` and `str()`.
Now delete the `str(` and its `)` around the `7`, so the second `print`
line reads `print("Level " + 7)`. Save and run it again: Python stops
with the `TypeError` shown above. Put `str()` back. The lesson:
**commas take numbers as they are, `+` needs `str()` first**.
:::

## Commas or `+`: which to use?

Both are fine. A rough guide:

- **Commas**: quickest, when a space between the pieces is what you want.
  No `str()` needed for numbers.
- **`+` with `str()`**, or commas with `sep=""`: when the spacing must be
  exact, for example no space before a period or around a `/`.

```python
print("Keiko has", 95, "HP.")
print("Keiko has " + str(95) + " HP.")
```

Output:

```text
Keiko has 95 HP.
Keiko has 95 HP.
```

Here both give the same line. With commas, the space before `HP.` comes
from the comma; with `+`, it is inside the string `" HP."`.

## Empty lines

`print()` with nothing inside prints an empty line. Use it to space out
output so it reads more easily:

```python
print("Chapter 1")
print()
print("Chapter 2")
```

Output:

```text
Chapter 1

Chapter 2
```

## A number is not its text

These two lines print the same thing:

```python
print(7)
print("7")
```

Output:

```text
7
7
```

The first prints the number seven. The second prints a string that holds
the character 7. They look the same on screen, but to Python they are
different kinds of value, called **types**. That is why `"HP:" + 95`
failed above, and why `"7" + 1` fails too. Chapter 11 introduces types,
and it matters again in Chapter 15, where everything the user types
arrives as text.

## Homework

Homework files are in `exercises/09/homework/`.

::: homework
### Problem 1 — A stat row

Open `exercises/09/homework/01-stat-row.py`. Using a **single** `print`
with commas, print these on one line: the string `Keiko`, the number `7`,
and the number `95`. Run it and look at the spaces between them.

### Problem 2 — A polished line

Open `exercises/09/homework/02-polished-line.py`. With a single `print`
call, print this exact line:

```text
Keiko has 95/100 HP at level 7.
```

Write `95`, `100` and `7` as numbers, without quotes. The spacing must
match exactly: no space on either side of the `/`, and none before the
period.

### Problem 3 — Spaced out

Open `exercises/09/homework/03-spaced-out.py`. Print three lines of text
with one empty line between each, using `print()` for the empty lines.
Five calls in total.

### Challenge — Receipt

Open `exercises/09/homework/04-receipt.py`. A shop sells apple for 3,
bread for 2 and milk for 4. Print this receipt:

```text
apple: 3
bread: 2
milk: 4

Total: 9
```

Write each price as a number. Do not type the `9`: let Python add up the
three prices inside the last `print` call.
:::

Stuck or finished? Open the
[homework solutions page](09-print-toolkit-solutions.html).
