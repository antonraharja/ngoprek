# 12. Strings

Strings are the values you print most. This chapter covers the string
tools you use every day: joining, measuring, changing case, repeating,
formatting numbers into text, and special characters.

Several of these tools are **methods**. A method is a function that
belongs to a value, called with a dot after the value:
`name.upper()` runs the `upper` method of the string in `name`.

## Joining strings with `+`

`+` between two strings joins them (this is called
**concatenation**). It gives one new string with the second stuck onto
the end of the first:

```python
first = "Hello, "
second = "world!"
print(first + second)
```

Output:

```text
Hello, world!
```

`first` and `second` are not changed; `+` builds a new string.

`+` does not turn numbers into text. Joining a string and a number is
an error:

```python
level = 7
print("Level " + level)
```

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/12/05-join-error.py", line 8, in <module>
    print("Level " + level)
          ~~~~~~~~~^~~~~~~
TypeError: can only concatenate str (not "int") to str
```

The last line says it: `+` can only join a str to another str, and
`level` is an int. There are two fixes. Turn the number into text with
`str()` (Chapter 9), or use an f-string (Chapter 11), which does the
conversion for you:

```python
level = 7
print("Level " + str(level) + " complete")
print(f"Level {level} complete")
```

Output:

```text
Level 7 complete
Level 7 complete
```

::: try-this
Run `exercises/12/05-join-error.py` and read the error. Fix the last
line once with `str()`, run it, then change it to an f-string.
:::

## Length with `len`

The `len()` function gives the number of characters in a string.
Spaces and punctuation count too:

```python
print(len("hello"))
print(len(""))
greeting = "Welcome"
print(len(greeting))
```

Output:

```text
5
0
7
```

Use `len()` whenever the size of a text matters: checking a name is
not too long, or drawing a border as wide as a title.

::: try-this
Open `exercises/12/01-length.py`. Add a line that prints the length of
your own name.
:::

## Changing case

`.upper()` and `.lower()` are string methods. Both give a **new**
string and leave the original alone:

```python
name = "Keiko"
print(name.upper())
print(name.lower())
print(name)
```

Output:

```text
KEIKO
keiko
Keiko
```

The last line shows that `name` still holds `"Keiko"`.

## Repeating a string

A string times a whole number repeats the string that many times:

```python
print("-" * 20)
print("ab" * 3)
print("=" * 4 + " TITLE " + "=" * 4)
```

Output:

```text
--------------------
ababab
==== TITLE ====
```

It is the right tool for borders and lines.

::: try-this
Open `exercises/12/03-case-and-rep.py`. Change the title line so the
word between the `=` signs is your name in capital letters, made with
`.upper()`.
:::

## Formatting with f-strings

An f-string can also control *how* a value is shown. Put a colon after
the value inside the braces, then a **format spec**:

| Format spec | What it does | Example | Shows |
|-------------|--------------|---------|-------|
| `{x:.2f}` | a number with exactly two decimals | `{3.14159:.2f}` | `3.14` |
| `{x:d}` | a whole number; works only on ints, a float is a `ValueError` | `{7:d}` | `7` |
| `{x:10}` | at least 10 characters wide; text goes left, numbers go right | `{"Keiko":10}` | `Keiko     ` |
| `{x:<10}` | 10 wide, value on the left | `{7:<10}` | `7         ` |
| `{x:>10}` | 10 wide, value on the right | `{"Keiko":>10}` | `     Keiko` |

The width adds spaces to make the value at least that wide. `<` and `>`
point the way the value is pushed. In this example, the `|` marks are
plain text that show where each value starts and ends:

```python
name = "Keiko"
level = 7
price = 3.14159
print(f"Price: {price:.2f}")
print(f"|{name:10}|{level:5}|")
print(f"|{name:>10}|{level:<5}|")
```

Output:

```text
Price: 3.14
|Keiko     |    7|
|     Keiko|7    |
```

Widths line values up in columns, which is how tables and character
sheets stay neat.

::: try-this
Open `exercises/12/02-format.py`. Change the first f-string so the
output reads `Keiko has 95 HP at level 7`. Then change the widths in
the last two lines and watch the `|` marks move.
:::

## Escape sequences

Some characters cannot be typed into a string directly: a new line
would end the line of code, and a `"` would end the string. An
**escape sequence** is a backslash `\` followed by a letter or a
symbol, and Python replaces the pair with the special character:

| Sequence | What it becomes |
|----------|-----------------|
| `\n` | a new line |
| `\t` | a tab: a jump to the next column stop |
| `\"` | a double quote |
| `\'` | a single quote |
| `\\` | one backslash |

```python
print("Line 1\nLine 2\nLine 3")
print("Name\tLevel\tHP")
print("Keiko\t7\t95")
print("She said \"hi\" and waved.")
```

Output:

```text
Line 1
Line 2
Line 3
Name    Level   HP
Keiko   7       95
She said "hi" and waved.
```

The terminal puts a column stop every 8 characters, so each `\t` jumps
to column 8, 16, 24 and so on. That lines up short values in columns.

## Multi-line strings

For text with many lines, write a **triple-quoted string**: `"""` to
open and `"""` to close. Everything between them is the string,
including the line breaks and any quotes:

```python
poem = """
Roses are red,
Violets are blue,
"Pick a number,"
said the program to you.
"""

print(poem)
print("End of poem")
```

Output:

```text

Roses are red,
Violets are blue,
"Pick a number,"
said the program to you.

End of poem
```

There is an empty line before the poem and one after it. The string
starts with the line break right after the opening `"""` and ends with
the line break before the closing `"""`, and `print` adds its own line
break on top. To avoid the empty lines, start the text right after the
opening quotes and put the closing quotes at the end of the last line:
`"""Roses are red,` ... `said the program to you."""`.

::: try-this
Open `exercises/12/04-escapes.py` and run it. Then move the poem's
first line up next to the opening `"""` and run it again. One empty
line is gone.
:::

## Homework

::: homework
### Problem 1 — Loud and quiet

Open `exercises/12/homework/01-loud-and-quiet.py`. A starter variable
holds a name. Print it three times: as it is, in upper case, then in
lower case.

### Problem 2 — Stat line

Open `exercises/12/homework/02-stat-line.py`. Three variables are set
at the top: a string name, an integer level, an integer hp. Using one
f-string, print one line in this exact shape:

```text
Keiko  Lv 7   HP 95
```

The labels (`Lv`, `HP`) and the spaces between the fields can be typed
inside the f-string.

### Problem 3 — One-line three-line poem

Open `exercises/12/homework/03-three-line-poem.py`. Print a three-line
poem using **exactly one** `print` call. The line breaks must come from
`\n` inside the string. Add a `#` comment after the print call
explaining why one `print` can produce three lines.

### Challenge — Title block

Open `exercises/12/homework/04-title-block.py`. A variable holds a
title (any string you like). Print a block like this, where the top
and bottom dash rows are as long as the title row, which has two
dashes and a space on each side of the title:

```text
---------------
-- INVENTORY --
Inside text goes here
-- INVENTORY --
---------------
```

Use `"-" * n` and `len()` to size the borders without counting by
hand. Changing the title should change the border length by itself.
:::

Stuck or finished? Open the
[homework solutions page](12-strings-solutions.html).
