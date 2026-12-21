# 10. Reading error messages

When a program is wrong, Python does not stay silent: it prints an
**error message** and stops. Beginners often see that text as scary noise
and start changing things at random. It is not noise. Python is telling
you which line to look at and hinting at what is wrong. This chapter
teaches you to read it.

The examples below were run on Ubuntu, from a file called `hello.py` in
the working folder. On Windows the file name in the message is
`C:\Workspace\Python\hello.py` instead of
`/home/keiko/Workspace/Python/hello.py`; the rest is the same.

## Two shapes of error

Before Python runs a file, it reads the whole file to check that it is
written correctly. Then it runs the lines one by one, from the top. A
mistake can show up at either step, and each step has its own shape of
error message.

**Shape 1: Python cannot read the file.** This is a **syntax error**:
the code breaks the rules of how Python is written, like a missing quote
or bracket. Nothing in the file runs, not even the lines above the
mistake.

```python
print("hi)
```

Output:

```text
  File "/home/keiko/Workspace/Python/hello.py", line 1
    print("hi)
          ^
SyntaxError: unterminated string literal (detected at line 1)
```

**Shape 2: Python stops while running.** The file was read without
problems, the lines before the mistake ran, and then one line failed.
This message starts with the word `Traceback`:

```python
print("Before")
prnt("After")
```

Output:

```text
Before
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/hello.py", line 2, in <module>
    prnt("After")
    ^^^^
NameError: name 'prnt' is not defined. Did you mean: 'print'?
```

`Before` printed, because line 1 ran before line 2 failed.

Both shapes have the same parts. Read them in this order:

1. **The file name and line number** (`line 2`). Look there first.
   Always.
2. **The line of code** shown below it. Python quotes the line so you can
   see it. The `^` marks underneath point at the spot where the problem
   is.
3. **The error type**, the word before the `:` on the last line, such as
   `SyntaxError` or `NameError`. This is the kind of problem.
4. **The message** after the error type: a short description of what
   went wrong.

The words `Traceback (most recent call last):` and `in <module>` are not
important yet. Focus on the line number and the last line.

## Four errors you will hit early

These four cause most early mistakes. Learn to recognize them.

### SyntaxError: unterminated string literal

You forgot a closing quote.

```python
print("hi)
```

Output:

```text
  File "/home/keiko/Workspace/Python/hello.py", line 1
    print("hi)
          ^
SyntaxError: unterminated string literal (detected at line 1)
```

A *string literal* is a string written in the code. *Unterminated* means
it has no end: Python found the opening quote and reached the end of the
line without finding the closing one. Fix: add the missing `"`.

### NameError: name is not defined

You used a name that Python does not know.

```python
prnt("hi")
```

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/hello.py", line 1, in <module>
    prnt("hi")
    ^^^^
NameError: name 'prnt' is not defined. Did you mean: 'print'?
```

Python is saying: *you used the name `prnt`, but nothing by that name
exists.* There are two usual causes:

- The name is **misspelled**, like `prnt` or `Print` instead of `print`.
  When Python knows a similar name, the message ends with
  `Did you mean: ...?`.
- The name was **never created**. Chapter 11 shows how to give a value a
  name. Using a name before it has been given a value is a `NameError`
  too.

### IndentationError: unexpected indent

A line starts with spaces where it should not.

```python
print("hello")
    print("world")
```

Output:

```text
  File "/home/keiko/Workspace/Python/hello.py", line 2
    print("world")
IndentationError: unexpected indent
```

Python uses the spaces at the start of a line (the **indentation**) to
understand how the code is grouped. Chapter 16 explains this. An indent
where none is expected is an error. Fix: remove the spaces at the start
of that line.

### SyntaxError: expected ':'

Some lines, like an `if` line, must end with a colon `:`. In this
example, `x = 5` stores the number 5 under the name `x` (Chapter 11), and
`if x > 3` runs the indented line below it only when `x` is greater than
3 (Chapter 16):

```python
x = 5
if x > 3
    print("big")
```

Output:

```text
  File "/home/keiko/Workspace/Python/hello.py", line 2
    if x > 3
            ^
SyntaxError: expected ':'
```

This one is direct: Python expected a `:` at the end of the `if` line and
did not find one. Fix: add the `:` at the end of line 2.

## Other errors you will see

These come from typing the command, saving the file, or copying code.

### can't open file

```bash
python helo.py
```

Output:

```text
python: can't open file '/home/keiko/Workspace/Python/helo.py': [Errno 2] No such file or directory
```

Python looked for the file and did not find it. On Windows the start of
the line and the folder names look different, but the end,
`[Errno 2] No such file or directory`, is the same. Check three things:

- The file name: is it spelled exactly as in the Explorer panel,
  including `.py`?
- The folder: the terminal must be in your working folder, and the path
  must include the folders, as in `python exercises/07/01-hello.py`.
- The file is saved: a new file you never saved does not exist on disk
  yet. Press **Ctrl + S**.

### Python was not found

On Windows, typing `python` can print a message that contains
`Python was not found` or `'python' is not recognized`. On Ubuntu, it can
print `Command 'python' not found`. In both cases the terminal cannot
find Python at all, so the problem is in the setup, not in your code.
Go back to Chapter 6 and follow its warning box for your system.

### invalid character

```python
print(“Hello”)
```

Output:

```text
  File "/home/keiko/Workspace/Python/hello.py", line 1
    print(“Hello”)
          ^
SyntaxError: invalid character '“' (U+201C)
```

The quotes look curly: `“` and `”`. These are **smart quotes**, which word
processors, chat apps and some websites put in place of straight quotes.
Python only accepts the straight `"` and `'` that VS Code types. Fix:
delete the curly quotes and type straight ones. This happens most when
you copy code from somewhere other than this book or VS Code.

### TypeError: can only concatenate str

```python
print("7" + 1)
```

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/hello.py", line 1, in <module>
    print("7" + 1)
          ~~~~^~~
TypeError: can only concatenate str (not "int") to str
```

Chapter 9 showed this one: `+` glues a string only to another string,
and `1` is a number. *Concatenate* means "glue together", `str` means
string and `int` means whole number. The `~~~~^~~` marks point at the
`+` and the two values on either side. Fix: make both sides text, for
example `"7" + str(1)`, or both numbers, `7 + 1`.

## The edit, run, fix loop

The right way to deal with errors is not to spot them all by eye, but to
run a tight loop:

1. Run the file.
2. Read the error: line number, then error type, then message.
3. Fix that one thing, and save.
4. Run again.

Repeat until it runs clean. Do not fix three things at once: if one
"fix" is wrong, you cannot tell which change helped. One error, one fix,
run again.

Python reports one error per run. Syntax errors come first, because
Python checks the whole file before it runs anything. So a syntax error
lower in the file can be reported before a `NameError` higher up. An
unclosed quote is found even before other syntax errors, so it can be
reported first even when it is lower down.

::: warn
A single mistake sometimes produces a confusing message, or one that
points at the line *after* the real problem. If the named line looks
fine, check the line just above it.
:::

::: try-this
Open `exercises/10/01-three-bugs.py`. It does not run. Use the loop: run
it, read the error, fix only that, save, run again. Keep going until it
prints `All fixed!`. Count the runs it took.
:::

## Errors are not failure

Every programmer reads error messages every day. They are not a sign
that you are bad at this. They are the normal back-and-forth of writing
code. People who read errors calmly have simply read a few thousand of
them. You are on your way.

## Homework

Homework files are in `exercises/10/homework/`.

::: homework
### Problem 1 — Name the error

Open `exercises/10/homework/01-name-the-error.py`. It contains one
broken line. Run it, read the message, and in a comment at the bottom
write which error type it is. Then fix the line so it prints
`Hello, Keiko`.

### Problem 2 — Fix the quote

Open `exercises/10/homework/02-fix-the-quote.py`. It has an unterminated
string literal. Fix it so the program prints the quote on one line.

### Problem 3 — Fix the typo

Open `exercises/10/homework/03-fix-the-typo.py`. One line starts with
spaces it should not have, which gives an `IndentationError`. Fix it so
the program prints:

```text
Level 1
Key found
Door open
```

### Challenge — Three in a row

Open `exercises/10/homework/04-three-in-a-row.py`. It has three
separate mistakes: an unterminated string, a misspelled `print`, and a
missing colon after `if`. Fix them one at a time, running after each fix,
until the file prints:

```text
Starting up
Working
done
```

Before you start, guess the order in which Python reports the three
mistakes. Then check your guess.
:::

Stuck or finished? Open the
[homework solutions page](10-reading-errors-solutions.html).
