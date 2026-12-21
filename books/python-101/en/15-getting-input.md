# 15. Getting input

So far every value was written in the code, so a program did the same
thing every run. This chapter introduces `input()`, which stops the
program, waits for the player to type a line, and gives the program
what was typed.

## `input()` — read one line

`input()` waits until the player types something and presses
**Enter**. It gives back the typed text as a **string**, without the
Enter. Store it in a variable to use it:

```python
print("What is your name?")
name = input()
print(f"Hello, {name}")
```

When you run this, the question appears and the cursor blinks on the
next line. Nothing more happens until you type and press Enter.

Input:

```text
Keiko
```

Output:

```text
What is your name?
Keiko
Hello, Keiko
```

The `Input:` block shows what you type; the `Output:` block shows the
whole screen afterwards, including your typing, because the terminal
displays the keys you press.

::: try-this
Run `exercises/15/01-read-name.py` twice with different names. Watch
the greeting change, although the code stayed the same.
:::

## Asking on the same line

`input()` can print the question itself. Text between its parentheses
is the **prompt**: `input()` prints it, then waits with the cursor
right after it, on the same line:

```python
name = input("What is your name? ")
print(f"Hello, {name}")
```

Input:

```text
Keiko
```

Output:

```text
What is your name? Keiko
Hello, Keiko
```

Compare the two programs. With `print()` and then `input()`, the answer
goes on its own line. With `input("...")`, the answer follows the
question. End the prompt with a space, or the answer is typed right
against the question mark: `What is your name?Keiko`.

::: try-this
Run `exercises/15/02-prompt-same-line.py`. Then remove the space at
the end of the prompt and run it again to see the difference.
:::

## Cleaning up the answer with `.strip()`

A player may type a space before or after the answer without noticing.
Those spaces end up in the string. `.strip()` (Chapter 14) removes
them:

```python
name = input("Name: ")
print(f"[{name}]")

name = name.strip()
print(f"[{name}]")
```

The typed line is three spaces, `Keiko`, two spaces.

Input:

```text
   Keiko  
```

Output:

```text
Name:    Keiko  
[   Keiko  ]
[Keiko]
```

The square brackets show where the string starts and ends. Both steps
fit on one line: `name = input("Name: ").strip()`. The method runs on
the string that `input()` gives back.

::: try-this
Run `exercises/15/05-strip.py` and type your name with spaces before
and after it. Then change the second f-string to also show the name in
capital letters.
:::

## Reading a number

`input()` always gives a **string**, even when the player types
digits. To calculate with it, turn it into a number with `int()` or
`float()` (Chapter 13):

```python
text = input("Enter a number: ")
n = int(text)
print(f"Twice that is {n * 2}")
```

Input:

```text
7
```

Output:

```text
Enter a number: 7
Twice that is 14
```

The two steps can be written as one line:
`n = int(input("Enter a number: "))`. Python runs the inner call first:
`input()` gives the string `"7"`, and `int()` turns it into `7`.

If the player types something that is not a whole number, `int()`
stops the program with a `ValueError`:

Input:

```text
seven
```

Output:

```text
Enter a number: seven
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/15/03-read-number.py", line 9, in <module>
    n = int(text)
ValueError: invalid literal for int() with base 10: 'seven'
```

The last line shows the exact text that was typed, `'seven'`. For now,
type numbers when a program asks for one. Chapter 18 shows how to ask
again until the answer is a number.

::: try-this
Run `exercises/15/03-read-number.py` three times: type `7`, then
`seven`, then `7.5`. Read which ones crash and why.
:::

## Reading several values

Call `input()` once for each value:

```python
a = int(input("First number:  "))
b = int(input("Second number: "))
print(f"Sum: {a + b}")
```

Input:

```text
3
4
```

Output:

```text
First number:  3
Second number: 4
Sum: 7
```

Each call waits on its own. The program does not go on to the next
line until Enter is pressed. The extra space after `First number:`
lines the two answers up.

::: try-this
Open `exercises/15/04-read-two.py`. Add a line that also prints the
difference `a - b`, and run it with the bigger number second.
:::

## Stopping a waiting program

A program waiting in `input()` waits forever. To stop it, click in the
terminal and press **Ctrl + C**. Python stops with a
`KeyboardInterrupt`:

Output:

```text
What is your name? ^CTraceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/15/02-prompt-same-line.py", line 7, in <module>
    name = input("What is your name? ")
KeyboardInterrupt
```

`KeyboardInterrupt` means "stopped from the keyboard". It is not a bug
in your code. On Ubuntu the terminal shows `^C` where you pressed the
keys. Ctrl + C works for any running program, which helps when a
program runs longer than you meant.

## Homework

Homework starters are in `exercises/15/homework/`.

::: homework
### Problem 1 — Greet by name

Open `exercises/15/homework/01-greet-by-name.py`. Ask for a first name
with `input()`, remove any spaces around it, then print
`Hello, <name>!`. The exclamation mark is part of the output.

### Problem 2 — Sum of two

Open `exercises/15/homework/02-sum-of-two.py`. Ask for two whole
numbers (one prompt each), convert each with `int()`, then print the
sum like this:

```text
3 + 4 = 7
```

using the numbers that were typed.

### Problem 3 — Levels to go

Open `exercises/15/homework/03-levels-to-go.py`. The highest level in
the game is 50. Ask for the player's current level and print:

```text
43 levels to go until level 50.
```

with the right number for the level that was typed.

### Challenge — Average score

Open `exercises/15/homework/04-average-score.py`. Ask for the scores
of three rounds (whole numbers, one prompt each). Print the total and
the average score, the average with one decimal place:

```text
Total: 325
Average: 108.3
```

Watch the order of operations from Chapter 13.
:::

Stuck or finished? Open the
[homework solutions page](15-getting-input-solutions.html).
