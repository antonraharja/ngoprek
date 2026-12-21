# 08. Comments and notes to yourself

Chapter 7 showed that the lines starting with `#` at the top of each file
are **comments**: text Python skips when it runs the file. Comments let
you leave notes for the most forgetful programmer you will ever work
with: yourself, next week. Good comments turn a wall of code back into
something you can read.

## Writing a comment

A comment starts with `#`. Everything from the `#` to the end of the line
is skipped:

```python
# This whole line is a note for a human.
print("Hi")          # A note can also sit after some code.
```

Output:

```text
Hi
```

The first line is a comment on its own. In the second line, Python runs
`print("Hi")` and skips everything from the `#` onward. A comment at the
end of a line is called an **end-of-line comment**.

A `#` inside a string is not a comment. It is just a character of the
text:

```python
print("Press # to open the menu")
```

Output:

```text
Press # to open the menu
```

For a longer note, write several `#` lines in a row. Python has no
other kind of comment:

```python
# This note is too long for one line,
# so it carries on here,
# and here.
print("Still runs.")
```

Output:

```text
Still runs.
```

::: try-this
Open `exercises/08/01-comment-styles.py`. It has three `print` calls.
Add a `#` comment on its own line above the first one, and an end-of-line
comment after the second one. Save and run it. The output does not
change.
:::

## Comment *why*, not *what*

The most common beginner mistake is a comment that repeats the code:

```python
print("Loading...")   # print Loading...
```

That comment adds nothing: the code already says *what* it does. A
useful comment explains *why* the line is there, or warns about
something surprising:

```python
print("Loading...")   # the save file is big, so tell the player to wait
```

A good rule: if the comment and the code say the same thing, delete the
comment. Keep comments for the *why*, the *catch*, and the *not obvious*.

## Switching code off

Comments have a second job: switching code off without deleting it. This
is one of the most useful tricks for finding a mistake.

Suppose a program misbehaves and you suspect one line. Put `#` in front
of it and run again:

```python
print("Step 1")
# print("Step 2")
print("Step 3")
```

Output:

```text
Step 1
Step 3
```

`Step 2` no longer prints. If the problem goes away, you found the line
that causes it. To switch the line back on, delete the `#`. That is
faster and safer than deleting the line and typing it again later.

People call this **commenting out** a line.

## Ctrl + / in VS Code

VS Code can add or remove the `#` for you:

1. Put the cursor on a line, or select several lines with the mouse.
2. Press **Ctrl + /**. VS Code puts `# ` in front of every selected line.
3. Press **Ctrl + /** again on the same lines. The `# ` goes away.

The same command is in the menu as **Edit → Toggle Line Comment**. Use
the menu if **Ctrl + /** does nothing on your keyboard.

::: try-this
Open `exercises/08/02-switch-off.py`. Run it and see five lines. Select
the three `middle` lines and press **Ctrl + /**. Save, run, and see two
lines. Press **Ctrl + /** again, save, and run: all five are back.
:::

## A header for every file

A habit worth building: start each file with a few comment lines saying
what the file is for. Every exercise file in this book does this, with a
`Run with:` line at the end that shows the command to run it:

```python
# Greeting program.
# Prints a short welcome banner.
#
# Run with: python welcome.py

print("Welcome!")
```

Output:

```text
Welcome!
```

::: note
In other people's Python files you may see a header written between
three double quotes, like this:

```python
"""
Greeting program.
Prints a short welcome banner.
"""
```

That is a **docstring**: a string at the very top of a file (or, later, of
a function) that describes it. It is not a comment: Python keeps it as
a description, but it does not change what the program does. This book uses `#` lines. Do not
use `"""` to switch code off: use `#` and **Ctrl + /**.
:::

## Homework

Homework files are in `exercises/08/homework/`. Two of them use
`print()` with nothing between the parentheses. It prints an empty line;
Chapter 9 explains it.

::: homework
### Problem 1 — Annotate a program

Open `exercises/08/homework/01-annotate.py`. It prints a small high-score
table. Replace the header comment with your own: what the file prints
and what it is for. Keep the `Run with:` line. Then add at least two end-of-line comments that
explain *why* a line is there (not *what* it does). The output must not
change.

### Problem 2 — Find the bug by commenting out

Open `exercises/08/homework/02-comment-out.py`. One of its `print`
lines prints something that should not be there. Comment out exactly one
line so the program prints only:

```text
start
end
```

Do it by adding `#`, not by deleting the line.

### Problem 3 — Switch off a block

Open `exercises/08/homework/03-block-off.py`. Switch off the three
middle `print` lines **in one go** with **Ctrl + /**, so only the first
and last lines print. Run it to check.

### Challenge — Why, not what

Open `exercises/08/homework/04-why-not-what.py`. Its comments only
repeat the code. Rewrite each one so it explains *why* the line exists,
or delete it if nothing useful can be said. Aim for fewer, better
comments. The output must not change.
:::

Stuck or finished? Open the
[homework solutions page](08-comments-solutions.html).
