# 10. Reading error messages — Homework solutions

Try every problem on your own first. The homework is about the
struggle, not the answer. If a problem won't work, read its **How to
think about it** section and try again *before* looking at the worked
solution.

The `.py` solution files are in `exercises/10/homework/solutions/`.
These problems practice the *loop*: run, read the error, fix one thing,
run again. The code below leaves out the header comments the files start
with; the line numbers in the error messages count them.

## Problem 1 — Name the error

**Problem.** Identify the error type, then fix the line so it prints
`Hello, Keiko`.

**How to think about it.** Run the file and read the last line of the
message. The word before the `:` is the error type.

**Worked solution.** The starter line is:

```python
print("Hello, " + player_name)
```

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/10/homework/01-name-the-error.py", line 9, in <module>
    print("Hello, " + player_name)
                      ^^^^^^^^^^^
NameError: name 'player_name' is not defined
```

The error type is `NameError`. `player_name` is not misspelled; it was
never created, so Python does not know it. (Chapter 11 shows how to
create a name like this.) There is no `Did you mean`, because Python
knows no similar name.

The text that should appear is `Keiko`, so write it as a string:

```python
print("Hello, " + "Keiko")

# error type: NameError
```

Output:

```text
Hello, Keiko
```

`print("Hello, Keiko")` works just as well.

**Common mistakes.**

- Writing `print("Hello, " + Keiko)`. Without quotes, `Keiko` is a name,
  not text, and Python stops with `NameError: name 'Keiko' is not defined`.
- Forgetting the space after the comma in `"Hello, "`. `+` adds nothing,
  so the result would be `Hello,Keiko`.

## Problem 2 — Fix the quote

**Problem.** Repair an unterminated string literal.

**How to think about it.** The message says
`unterminated string literal`, and the `^` points at the opening quote.
The string has a start but no end. Find where the text ends and put the
closing quote there.

**Worked solution.**

```python
print("A wizard is never late.")
```

Output:

```text
A wizard is never late.
```

The only change is the closing `"` before the `)`.

**Common mistakes.**

- Adding the quote after the `)`: `print("A wizard is never late.)"`.
  Then the `)` is part of the text, the `print(` is never closed, and
  Python stops with `SyntaxError: '(' was never closed`. The closing
  quote goes at the end of the *text*, before the closing parenthesis.

## Problem 3 — Fix the typo

**Problem.** Stray spaces at the start of a line cause an
`IndentationError`.

**How to think about it.** The message names the line, and the error
type says the problem is the indentation: the spaces at the start of the
line. None of these lines belongs under anything, so each one starts at
the left edge.

**Worked solution.** Running the starter gives:

Output:

```text
  File "/home/keiko/Workspace/Python/exercises/10/homework/03-fix-the-typo.py", line 12
    print("Key found")
IndentationError: unexpected indent
```

Line 12 starts with two spaces. Delete them:

```python
print("Level 1")
print("Key found")
print("Door open")
```

Output:

```text
Level 1
Key found
Door open
```

**Common mistakes.**

- Deleting only one of the two spaces. One space is still an indent, and
  Python reports the same error again.
- Adding spaces to the other lines so that they all match. Then the
  first line is indented too, and Python stops with
  `IndentationError: unexpected indent` on line 11.

## Challenge — Three in a row

**Problem.** Three mistakes, one of each kind, fixed one at a time.

**How to think about it.** Python checks the whole file for syntax
errors before running anything. The missing quote and the missing colon
are syntax errors, so they are reported first. The
misspelled `prnt` is a `NameError`, which only appears when that line
runs, so it comes last, even though it is above the `if` line.

**Worked solution.** Run 1:

Output:

```text
  File "/home/keiko/Workspace/Python/exercises/10/homework/04-three-in-a-row.py", line 12
    print("Starting up)
          ^
SyntaxError: unterminated string literal (detected at line 12)
```

Add the closing `"` after `Starting up`. Run 2:

Output:

```text
  File "/home/keiko/Workspace/Python/exercises/10/homework/04-three-in-a-row.py", line 14
    if True
           ^
SyntaxError: expected ':'
```

Add `:` after `if True`. Run 3: the file is now readable, so it starts
running. The first line works, then the second one fails.

Output:

```text
Starting up
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/10/homework/04-three-in-a-row.py", line 13, in <module>
    prnt("Working")
    ^^^^
NameError: name 'prnt' is not defined. Did you mean: 'print'?
```

Change `prnt` to `print`. The fixed code:

```python
print("Starting up")
print("Working")
if True:
    print("done")
```

Output:

```text
Starting up
Working
done
```

**Common mistakes.**

- Fixing all three at once and losing track of which change did what.
  One error, one fix, run again, even when you think you see them all.
- Removing the four spaces in front of the last `print`. The line under
  an `if` must be indented; without the spaces Python stops with
  `IndentationError: expected an indented block after 'if' statement on line 14`.

## Done?

That is the end of Part 2. You can install and run Python, print exactly
what you want, comment your code, and read Python's errors. The Part 2
mini-project, the [Name Banner](project-01-name-banner.html), puts your
`print` skills to work building a picture out of text. Then Part 3 digs
into variables, strings, numbers, and input.
