# 07. Hello, World — Homework solutions

Try every problem on your own first. The homework is about the
struggle, not the answer. If a problem won't work, read its **How to
think about it** section and try again *before* looking at the worked
solution.

The `.py` solution files live in `exercises/07/homework/solutions/`.
The walkthroughs below explain *why* each solution looks the way it
does. The solution files start with a few `#` comment lines; the code
below leaves them out.

## Problem 1 — Greet yourself

**Problem.** Print a greeting, your first name, and your favorite game
on three separate lines.

**How to think about it.** `print` writes one line per call. Three
lines means three `print` calls, and the order of the calls is the order
of the lines on screen.

**Worked solution.**

```python
print("Hello there!")
print("Keiko")
print("Roblox")
```

Output:

```text
Hello there!
Keiko
Roblox
```

**Common mistakes.**

- Putting all three things in one `print` call separated by commas.
  That runs, but everything lands on **one** line with spaces between,
  not on three lines.
- Forgetting the quotes. `print(Hello there!)` stops with
  `SyntaxError: invalid syntax. Perhaps you forgot a comma?`. Without
  quotes, Python reads `Hello` and `there!` as code instead of text, and
  two pieces of code side by side make no sense to it. The quotes tell
  Python "this is text".

## Problem 2 — Print a quote

**Problem.** Print a quote on the first line and the author on the
second line.

**How to think about it.** Two `print` calls. The first prints the
quote, with its double quotes as part of the text. The second prints the
author with spaces and a `-` in front.

The quote itself contains double quotes (`"`). If you also wrap the
whole string in double quotes, Python thinks the string ends at the
second `"`. Wrap the outer string in **single** quotes instead:
`'"quote here"'`. Then the double quotes inside are ordinary characters.

**Worked solution.**

```python
print('"The best way to predict the future is to invent it."')
print("                                            - Alan Kay")
```

Output:

```text
"The best way to predict the future is to invent it."
                                            - Alan Kay
```

The spaces at the start of the second string push the author's name
near the right end of the quote.

**Common mistakes.**

- Writing `print(""The best way..."")`. Python reads `""` as an empty
  string, then meets `The` outside any string, and stops with
  `SyntaxError: invalid syntax. Perhaps you forgot a comma?`.
- Using **smart quotes** (`“ ”`) instead of straight quotes (`"`). Word
  processors and some websites insert them; VS Code does not. Python
  does not accept them: Chapter 10 shows the error they cause. Check
  text you copied from somewhere else.

## Problem 3 — Fix the error

**Problem.** A starter file has more than one mistake. Make it run and
print `All good now.`

**How to think about it.** Run the file. Read the error. Fix exactly
what it mentions. Run again, read the next error, and repeat until the
file runs. Do not try to spot every mistake by eye first. Each error
message is a free hint.

**Worked solution.** The code in the starter file is:

```python
Print("Halfway there)
prnt('All good now.'
```

The first run stops at line 10, the `Print` line (the comment lines at
the top of the file count).

Output:

```text
  File "/home/keiko/Workspace/Python/exercises/07/homework/03-fix-the-error.py", line 10
    Print("Halfway there)
          ^
SyntaxError: unterminated string literal (detected at line 10)
```

Add the closing `"` after `there` and run again. The next error is on
line 11.

Output:

```text
  File "/home/keiko/Workspace/Python/exercises/07/homework/03-fix-the-error.py", line 11
    prnt('All good now.'
        ^
SyntaxError: '(' was never closed
```

Add the closing `)` at the end of line 11. Now Python can read the whole
file, so it starts running it, and stops at the first name it does not
know.

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/07/homework/03-fix-the-error.py", line 10, in <module>
    Print("Halfway there")
    ^^^^^
NameError: name 'Print' is not defined. Did you mean: 'print'?
```

Change `Print` to `print` and run again. The first line now works and
prints `Halfway there`, then the last mistake shows.

Output:

```text
Halfway there
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/07/homework/03-fix-the-error.py", line 11, in <module>
    prnt('All good now.')
    ^^^^
NameError: name 'prnt' is not defined. Did you mean: 'print'?
```

Change `prnt` to `print`. The working version:

```python
print("Halfway there")
print('All good now.')
```

Output:

```text
Halfway there
All good now.
```

There were four problems: the missing `"`, the missing `)`, `Print` with
a capital letter, and the misspelled `prnt`. (You can also delete the
first line. As long as the file runs and the last line printed is
`All good now.`, it counts.)

**Common mistakes.**

- Fixing several things and then running. If one of the "fixes" is
  wrong, you cannot tell which change caused the new error. Fix one
  thing, run, read.
- Fixing `prnt` by inventing some other name. Python only knows the
  names it knows. The message even suggests the right one:
  `Did you mean: 'print'?`.

## Challenge — Three-line story

**Problem.** Write a three-line micro-story (scene, problem, resolution),
with a character speaking in at least one line.

**How to think about it.** Sketch the story in plain words first, then
turn each sentence into a `print` call. For the line with speech, the
spoken words are in double quotes, so wrap that string in single quotes,
as in Problem 2.

**Worked solution.**

```python
print("A lone player walked into the cave and saw a chest.")
print("The chest was locked, and the key was nowhere in sight.")
print('She read the riddle on the wall and said "Open!"')
```

Output:

```text
A lone player walked into the cave and saw a chest.
The chest was locked, and the key was nowhere in sight.
She read the riddle on the wall and said "Open!"
```

**Common mistakes.**

- Wrapping the speech line in double quotes too:
  `print("She said "Open!"")`. Python ends the string at the second `"`
  and stops with a `SyntaxError`.
- Writing an apostrophe inside a single-quoted string, as in
  `print('It's open')`. The `'` in `It's` ends the string. Use double
  quotes outside when the text has an apostrophe.

## Done?

If every problem ran cleanly, you have finished your first chapter. The
next three chapters round out the terminal basics: **comments** for
leaving notes, the **print toolkit** for showing things exactly how you
want, and **reading error messages** for when something goes wrong.
