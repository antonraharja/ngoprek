# 07. Hello, World

The traditional first program in any language prints `Hello, world!` and
stops. You wrote it and ran it as `hello.py` in Chapter 6. Now run the
book's copy and look at each part of it. This chapter also breaks it on
purpose to see an error, then fixes it.

## Open the file

Open VS Code with your working folder (Chapter 6 set it up). The
**Explorer** panel on the left lists the folders in it. Click
`exercises`, then `07`, then the file `01-hello.py`. The file opens in the
editor in the middle of the window.

It looks like this:

```python
# Chapter 7 example: the first program.
# Prints one line of text.
#
# Run with: python exercises/07/01-hello.py

print("Hello, world!")
```

The lines that start with `#` are **comments**: notes for people reading
the file. Python skips them. Chapter 8 is all about comments. The line
that does the work is the last one.

## Run it

Open the terminal in VS Code (**Terminal → New Terminal**) and type:

```bash
python exercises/07/01-hello.py
```

Output:

```text
Hello, world!
```

That is the whole program. The rest of this chapter explains each part
of that line.

## What `print` does

`print` is a **function**: a named piece of code that does a job when you
ask for it. The job of `print` is to write whatever you give it to the
terminal, followed by a new line.

The parentheses `(` and `)` after the name are how you ask the function
to run. Anything between them is what you give it:

```text
print("Hello, world!")
      ^^^^^^^^^^^^^^^
      this is what print is given
```

In Python, the things you give a function are called **arguments**. The
program above gives `print` one argument: `"Hello, world!"`.

::: try-this
Change the text inside the quotes to your own name. Save the file with
**Ctrl + S** and run it again. The terminal now prints your name. If it
still prints the old text, the file was not saved: a dot (●) next to
the file name at the top of the editor means unsaved changes.
:::

## Strings

The text `"Hello, world!"` is a **string**: a piece of text, made of
characters in a row. In Python, strings are written between **double
quotes** `"` or **single quotes** `'`. Both work:

```python
print("Hello, world!")
print('Hello, world!')
```

Output:

```text
Hello, world!
Hello, world!
```

The quotes are not part of the string. They mark *where the string
starts* and *where it ends*. When the string prints, only what is between
the quotes appears.

The two kinds of quote help when the text itself contains a quote. Wrap
the string in the other kind:

```python
print('The guard shouted "Halt!"')
print("It's a trap!")
```

Output:

```text
The guard shouted "Halt!"
It's a trap!
```

## Several lines

Each `print` writes one line. Three `print` calls write three lines, in
the order they appear in the file:

```python
print("Ready")
print("Set")
print("Go!")
```

Output:

```text
Ready
Set
Go!
```

## Printing more than one thing

`print` can take more than one argument. Separate them with commas.
`print` writes them on one line with a space between each.

`+` is different: it glues two strings into one, exactly as they are,
with nothing added. `exercises/07/02-multiple-arguments.py` shows both:

```python
print("Game", "over")
print("Game" + "over")
print("Game " + "over")
```

Run it:

```bash
python exercises/07/02-multiple-arguments.py
```

Output:

```text
Game over
Gameover
Game over
```

The first line got its space from the comma. The second line has no space,
because `+` adds nothing. The third line has a space again, because the
space is inside the first string, after `Game`.

::: try-this
Add a line at the end of `exercises/07/02-multiple-arguments.py` that
makes `print` show **three** things on one line, separated by commas: the
text `I have`, the number `3` and the text `lives`. Run it. The number
prints even though it has no quotes around it. Numbers are not strings,
so they need none.
:::

## Making and reading errors

Now break the program on purpose. In `01-hello.py`, delete the closing
quote, the one just before the `)`. If the text is still
`Hello, world!`, the last line now reads:

```python
print("Hello, world!)
```

Save and run it:

```bash
python exercises/07/01-hello.py
```

Python refuses to run the file and prints an error. This is what it looks
like on Ubuntu.

Output:

```text
  File "/home/keiko/Workspace/Python/exercises/07/01-hello.py", line 6
    print("Hello, world!)
          ^
SyntaxError: unterminated string literal (detected at line 6)
```

On Windows the file name is `C:\Workspace\Python\exercises\07\01-hello.py`;
the rest is the same. Read the error in this order:

1. **The line number** (`line 6`). This is *where* the problem is. The
   comment lines at the top count too, so the `print` line is line 6.
   Look there first. The next line shows that line of code, and the `^`
   points at the spot where Python got lost.
2. **The error type** (`SyntaxError`). This is the kind of problem. A
   syntax error means Python could not read the code as Python.
3. **The message** (`unterminated string literal`). This is *what* went
   wrong. "Unterminated string literal" means Python saw the opening
   quote and started a string, but the line ended before the closing
   quote.

Errors are not punishments. They tell you which line to look at and hint
at what is wrong. Chapter 10 is about reading them.

::: try-this
Put the missing quote back and run the program to check that it works
again. Then make another mistake: change `print` to `prnt`, save, and run
it. Read the last line of the new error. What does the message suggest?
*(No need to write down an answer. Just notice.)*
:::

## Spaces and capital letters

Spaces between the parts of a line mostly do not matter:
`print( "Hello" )` works the same as `print("Hello")`. Spaces at the
start of a line (called **indentation**) do matter. Chapter 16 explains
why. For now, start every line at the left edge, unless the book shows it
indented.

Capital letters matter too. `print` is a different word
from `Print` and `PRINT`, and only `print` (all lower case) exists.

## Homework

The homework files are in `exercises/07/homework/`. Open each starter in
VS Code, read the comment at the top, and finish the file so it runs and
prints what the problem asks for.

::: homework
### Problem 1 — Greet yourself

Open `exercises/07/homework/01-greet-yourself.py`. The file holds only
comments. Write three `print` calls below them so that running the file
shows, on three separate lines:

- a greeting (your choice of words),
- your first name,
- the name of your favorite game.

### Problem 2 — Print a quote

Open `exercises/07/homework/02-print-quote.py`. Print a famous quote, with
its quote marks, on the first line and the author's name on the second
line, like this:

```text
"The best way to predict the future is to invent it."
                                            - Alan Kay
```

The spaces before `- Alan Kay` push the name to the right. How many you
use is up to you, as long as the quote is on one line and the author on
the next.

### Problem 3 — Fix the error

Open `exercises/07/homework/03-fix-the-error.py`. The file does not
run. Read the error Python prints, fix the file, and run it until the
last line it prints is:

```text
All good now.
```

There is more than one mistake in the file. Find them all.

### Challenge — Three-line story

Open `exercises/07/homework/04-three-line-story.py`. Write a three-line
micro-story where:

- the first line sets the scene,
- the second line introduces a problem,
- the third line resolves the problem.

Print each line with its own `print` call. In at least one line a
character speaks, with the spoken words in double quotes, as in
`The guard shouted "Halt!"`.
:::

Stuck or finished? Open the
[homework solutions page](07-hello-world-solutions.html) for a walkthrough.
