# 08. Comments and notes to yourself — Homework solutions

Try every problem on your own first. The homework is about the
struggle, not the answer. If a problem won't work, read its **How to
think about it** section and try again *before* looking at the worked
solution.

The `.py` solution files are in `exercises/08/homework/solutions/`.
The code below leaves out the header comments the files start with,
except where the header is part of the answer.

## Problem 1 — Annotate a program

**Problem.** Write a header and at least two *why* comments without
changing the output.

**How to think about it.** Comments never change the output, so this
problem is only about the reader. The header says what the file does and
what it is for. An end-of-line comment answers a question a reader might
ask: "why is this line here?"

**Worked solution.**

```python
# Homework 8, problem 1: Annotate a program -- solution.
#
# Prints the top three scores of the week, for the screen players see
# after a round.
#
# Run with: python exercises/08/homework/solutions/01-annotate.py

print("=== HIGH SCORES ===")
print()                          # a gap so the title stands apart
print("1. Keiko  9500")
print("2. Arif   8200")
print("3. Dewi   7100")
print()
print("Scores reset every Monday.")  # players kept asking why theirs vanished
```

Output:

```text
=== HIGH SCORES ===

1. Keiko  9500
2. Arif   8200
3. Dewi   7100

Scores reset every Monday.
```

**Common mistakes.**

- `# print the title` after the first line only repeats the code. Explain
  why a line is there, not what it is.
- Forgetting the `#`. Without it, Python tries to run the note as code
  and stops with a `SyntaxError`.

## Problem 2 — Find the bug by commenting out

**Problem.** Switch off one line so the output is `start` then `end`.

**How to think about it.** Run the file and compare its output with the
output you want. The extra line in the output tells you which `print`
call to switch off.

**Worked solution.**

```python
print("start")
# print("this line should not be here")
print("end")
```

Output:

```text
start
end
```

**Common mistakes.**

- Deleting the line instead of commenting it out. A commented-out line
  stays in the file, so you can switch it back on.
- Putting the `#` after the code, as in
  `print("this line should not be here")  # off`. Everything before the
  `#` still runs.

## Problem 3 — Switch off a block

**Problem.** Switch off the three middle lines in one go.

**How to think about it.** Select the three lines with the mouse (or
click on the first, hold **Shift** and click on the last), then press
**Ctrl + /** once. VS Code adds `# ` to each selected line.

**Worked solution.**

```python
print("first")
# print("middle 1")
# print("middle 2")
# print("middle 3")
print("last")
```

Output:

```text
first
last
```

**Common mistakes.**

- Forgetting to save before running. The terminal runs the file as it
  is on the disk, so it still prints all five lines.
- Selecting only part of the block. Check that every line you meant to
  switch off now starts with `#`.

## Challenge — Why, not what

**Problem.** Replace comments that repeat the code with useful ones.

**How to think about it.** For each comment, ask: "would a reader
already know this from the code?" If yes, the comment is noise. Cut it,
or write the reason instead.

**Worked solution.** Before:

```python
print("Level 3")            # print Level 3
print("Boss: Lava King")    # print Boss: Lava King
print()                     # print an empty line
print("Good luck!")         # print Good luck!
```

After:

```python
# Homework 8, challenge: Why, not what -- solution.
#
# Prints the screen shown before the boss fight on level 3.
#
# Run with: python exercises/08/homework/solutions/04-why-not-what.py

print("Level 3")
print("Boss: Lava King")
print()                     # a gap so the boss name stands out
print("Good luck!")         # testers said the screen felt unfriendly
```

The output is the same before and after.

Output:

```text
Level 3
Boss: Lava King

Good luck!
```

Two comments are gone, because nothing useful could be said about those
lines. The other two now give a reason.

**Common mistakes.**

- Rewording every comment instead of cutting some. Sometimes the best
  comment is none: if the code is clear, no comment is needed.

## Done?

You can now leave notes that help instead of cluttering, and switch code
off and on without deleting it. Next is **The print toolkit**: more ways
to show things on screen.
