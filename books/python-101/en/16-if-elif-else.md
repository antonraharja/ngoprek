# 16. if / elif / else

So far, every line of a program ran, top to bottom. This chapter adds
a **condition**: a question answered `True` or `False`. That answer
decides which block of code runs.

## Comparing values

Conditions are built from comparison operators. Each compares two
values and gives back a boolean, `True` or `False`.

| Operator | Meaning                                    |
|----------|--------------------------------------------|
| `==`     | equal to                                   |
| `!=`     | not equal to                               |
| `<`      | less than                                  |
| `>`      | greater than                               |
| `<=`     | less than or equal to                      |
| `>=`     | greater than or equal to                   |

```python
print(7 == 7)
print(7 == 8)
print("a" == "A")
print(7 != 8)
print(3 < 5)
print(3 >= 3)
```

Output:

```text
True
False
False
True
True
True
```

`"a" == "A"` is `False`: comparing strings is case-sensitive.

::: warn
The equality operator is `==` (two equals signs). A single `=` is
**assignment**: it stores a value in a variable. So `if x = 7:` is a
syntax error; Python refuses to run it.
:::

## The `if` statement

`if` runs a block of code only when its condition is true.

```python
age = 16
if age >= 13:
    print("Welcome.")
```

Read it left to right: *if the age is at least 13, print the message*.
The line ends with a colon, and the line under it is pushed in by four
spaces. The next section explains why both matter.

## Blocks and indentation

A **block** is a group of lines that belong together, such as the lines
an `if` runs. Python marks a block with indentation, the spaces at the
start of a line. Three rules cover it:

1. **A colon opens a block.** The line that ends in `:` (here the `if`
   line) owns the indented lines under it.
2. **Every line in the block has the same indent.** The standard is four
   spaces.
3. **The first line back at the old indent ends the block.** That line
   runs no matter what the condition was.

```python
age = 16
if age >= 13:
    print("Welcome.")
    print("Have fun.")
print("Goodbye.")
```

Output:

```text
Welcome.
Have fun.
Goodbye.
```

The two indented lines are the block. `print("Goodbye.")` starts at the
left edge again, so it is not part of the `if`. Change `age = 16` to
`age = 9` and only `Goodbye.` prints.

In VS Code, press **Enter** after a line ending in `:` and the next line
is indented for you. **Tab** adds four spaces, **Shift + Tab** removes
four. Select several lines first and Tab or Shift + Tab moves them all
at once.

### IndentationError

If the indentation does not follow the rules, Python does not run the
file at all. `exercises/16/05-indentation-error.py` forgets to indent
the line after the `if`:

```python
age = 16
if age >= 13:
print("Welcome.")
```

Output:

```text
  File "/home/keiko/Workspace/Python/exercises/16/05-indentation-error.py", line 9
    print("Welcome.")
    ^^^^^
IndentationError: expected an indented block after 'if' statement on line 8
```

On Windows the path starts with `C:\Workspace\Python\` instead, with
`\` between folders. The line numbers count
the comment lines at the top of the file. Two other messages you may
see: `unexpected indent` (a line is pushed in where no block was
opened) and `unindent does not match any outer indentation level` (a
line moves back, but not to an indent used before). The fix is the
same: line the block up with four spaces per level.

::: try-this
Run `exercises/16/05-indentation-error.py` and read the error. Then
fix the file and run it again.
:::

## `else` for the other case

`else` runs when the condition is false. Together with `if`, exactly one
of the two blocks runs:

```python
age = 16
if age >= 18:
    print("You can vote.")
else:
    print("Not old enough to vote yet.")
```

Output:

```text
Not old enough to vote yet.
```

## `elif` for chains

For more than two cases, chain them with `elif` (short for "else if").
Python tries each condition in order and stops at the first true one:

```python
score = 73
if score >= 90:
    print("Grade: A")
elif score >= 80:
    print("Grade: B")
elif score >= 70:
    print("Grade: C")
elif score >= 60:
    print("Grade: D")
else:
    print("Grade: F")
```

Output:

```text
Grade: C
```

Order matters: Python takes the *first* match. With `score >= 60` on
top, every passing grade would get a `D` and nobody would see A, B, or C.

::: try-this
Open `exercises/16/01-grade.py`. Change the `score` and run it. Try
values right at the boundaries (60, 70, 80, 90) to confirm `>=`
includes them.
:::

## A block inside a block

A block can hold another `if`, with its own `else`. The inner block is
indented four more spaces:

```python
age = 11
has_ticket = True

if has_ticket:
    print("Ticket checked.")
    if age >= 13:
        print("Enjoy the film.")
    else:
        print("This film is for 13 and up.")
else:
    print("Please buy a ticket first.")

print("Next in line, please.")
```

Output:

```text
Ticket checked.
This film is for 13 and up.
Next in line, please.
```

The inner `if` runs only when `has_ticket` is true. Each `else` lines up
with the `if` it belongs to. This is called a **nested** `if`.

::: try-this
Open `exercises/16/04-nested-if.py`. Run it, then set `has_ticket` to
`False` and run it again. Which lines still print, and why?
:::

## Combining conditions with `and`, `or`, `not`

Sometimes one comparison is not enough. Python has three logical
operators that combine booleans:

| Operator | Meaning                                       |
|----------|-----------------------------------------------|
| `and`    | true if **both** sides are true               |
| `or`     | true if **either** side is true               |
| `not`    | flips true to false and false to true         |

```python
level = 12
has_key = True

if level >= 10 and has_key:
    print("You can enter the dungeon.")

if level < 10 or not has_key:
    print("You are blocked.")
```

Output:

```text
You can enter the dungeon.
```

Spell them out as words. Python does not use `&&`, `||`, or `!`.

::: try-this
Open `exercises/16/03-and-or-not.py`. Set `has_key` to `False` and
run it. Then set `level` to `5`. Before each run, say which message
you expect.
:::

## Truthy and falsy

The conditions above all produce real booleans, but `if` accepts any
value. Python's rule:

- **`None`, `False`, `0`, `0.0`, and `""`** (the empty string) are
  *falsy*: `if` skips the block. `None` is Python's value for
  "nothing here"; Chapter 17 says more about it.
- **Everything else** is *truthy*.

So `if name:` asks "did the user type anything?":

```python
name = input("Name: ").strip()
if name:
    print("Hello, " + name)
else:
    print("No name was entered.")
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

Press Enter without typing anything and `name` is `""`, so the program
prints `No name was entered.`

::: try-this
Open `exercises/16/02-truthy.py` and run it. Compare the output to
what you expected.
:::

## Homework

::: homework
### Problem 1 — Even or odd

Open `exercises/16/homework/01-even-or-odd.py`. Prompt for a whole
number (use `int()`, Chapter 15). Print `even` or `odd` based on whether `n % 2` is `0`.

### Problem 2 — Level gate

Open `exercises/16/homework/02-level-gate.py`. Two variables sit at
the top: `level` (a number) and `has_key` (a boolean). Print
`You can enter the dungeon.` only when the player is at least level 10
**and** has the key. Otherwise print one of:

- `Level too low.` (if the level alone is the problem),
- `Missing the key.` (if the level is fine but the key is missing),
- `Level too low and missing the key.` (if both are wrong).

### Problem 3 — Grade with plus and minus

Open `exercises/16/homework/03-grade-letter.py`. Prompt for a score
(0 to 100). Find the letter A, B, C, D, or F with the same cutoffs as
the example in this chapter, then add a sign from the last digit of
the score (`score % 10`):

- `+` when the last digit is 7, 8, or 9, and always for 100,
- `-` when the last digit is 0, 1, or 2 (and the score is not 100),
- no sign otherwise, and never a sign on an F.

Print it as `Grade: B+`, `Grade: C-`, `Grade: A`, and so on. For
example, 87 gives `Grade: B+`, 70 gives `Grade: C-`, and 55 gives
`Grade: F`.

### Challenge — Largest of three

Open `exercises/16/homework/04-largest-of-three.py`. Three variables
hold three numbers. Print the largest, using `if` and the comparison
operators: no loops, no lists, no `max()`. The twist: handle
ties cleanly (if two numbers tie for largest, print the number once).
:::

Stuck or finished? Open the
[homework solutions page](16-if-elif-else-solutions.html).
