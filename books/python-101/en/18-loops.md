# 18. Loops

A **loop** is a block of code that runs over and over. Python has two
loop shapes, `while` and `for`, plus `break` to stop a loop early and
`continue` to skip one turn. This chapter covers all four, then uses
them to keep asking until the user types something valid.

## `while`: repeat as long as the condition is true

`while` checks a condition, runs the block if it is true, then checks
again, repeating until the condition is false.

```python
count = 10
while count > 0:
    print(count)
    count = count - 1
print("Blast off!")
```

Output:

```text
10
9
8
7
6
5
4
3
2
1
Blast off!
```

Run order:

1. Check `count > 0`. `count` is `10`, so True.
2. Print `10`, set `count` to `9`.
3. Back to step 1. `count` is `9`, still True. Print, subtract one.
4. Repeat until `count` is `0`. The condition is now False, the loop
   ends, and `print("Blast off!")` runs once.

::: try-this
Open `exercises/18/02-while-countdown.py`. Make it count down from 5
instead of 10, then make it print `Liftoff!` at the end.
:::

## Stopping a loop that never ends

If nothing inside the block changes what the condition tests, the loop
never ends. This is an **infinite loop**:

```python
count = 1
while count > 0:
    print(count)
    count = count + 1
```

`count` only goes up, so `count > 0` stays True. The numbers scroll
past without end. Press **Ctrl + C** in the terminal to stop the
program. Python prints where it was when you pressed the keys:

Output:

```text
172037
172038
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/18/07-forever.py", line 9, in <module>
    print(count)
    ~~~~~^^^^^^^
KeyboardInterrupt
```

On Windows the path starts with `C:\Workspace\Python\` instead, with
`\` between folders. The last number and the line shown depend on the
moment you pressed Ctrl + C. `KeyboardInterrupt` means "stopped from the keyboard"; it is
not a bug in your program.

::: try-this
Run `exercises/18/07-forever.py`, let it run for a second, then press
Ctrl + C.
:::

## `for`: repeat a known number of times

The `for` loop is the right tool when you know how many times to repeat.
It uses `range()` to produce the numbers:

```python
for lap in range(1, 4):
    print("Lap", lap)
print("Race over.")
```

Output:

```text
Lap 1
Lap 2
Lap 3
Race over.
```

`range(start, stop)` produces numbers from `start` up to, but **not
including**, `stop`. So `range(1, 4)` gives `1, 2, 3`. To loop from 1 to
10, write `range(1, 11)`.

### The loop variable

`lap` is the **loop variable**. `for` sets it to the next number from
the range, runs the block, and repeats until the range is used up:

| Turn | `lap` is | The block prints |
|------|----------|------------------|
| 1    | `1`      | `Lap 1`          |
| 2    | `2`      | `Lap 2`          |
| 3    | `3`      | `Lap 3`          |
| -    | range used up | the loop ends, `Race over.` prints |

You never write `lap = lap + 1`; `for` does that step for you. The name
is your choice. `i` is common for a plain counter.

### `range(n)`: start at zero

With one number, `range(n)` starts at `0` and stops before `n`:

```python
for i in range(5):
    print(i)
```

Output:

```text
0
1
2
3
4
```

That is five numbers, `0` to `4`. Use `range(n)` when you only need
"do this n times".

### `_` for a loop variable you do not use

When the block does not need the number, name the loop variable `_`
(an underscore). It tells the reader the value is not used:

```python
for _ in range(3):
    print("Hip hip hooray!")
```

Output:

```text
Hip hip hooray!
Hip hip hooray!
Hip hip hooray!
```

::: try-this
Open `exercises/18/01-for-loop.py` and run it. Make the race 5 laps
long. Then change `range(5)` to `range(2, 5)` and predict what prints
before you run it.
:::

### A step

A third number in `range()` is the **step**: how much the number changes
each turn. The default is `1`. A bigger step skips numbers; a negative
step counts down:

```python
for i in range(0, 101, 10):
    print(i, end=" ")
print()

for i in range(10, 0, -1):
    print(i, end=" ")
print()
```

Output:

```text
0 10 20 30 40 50 60 70 80 90 100 
10 9 8 7 6 5 4 3 2 1 
```

`print(i, end=" ")` (Chapter 9) prints a space after each number instead
of starting a new line. The plain `print()` ends the line. `range(10, 0,
-1)` stops before `0`, so the last number is `1`.

The step needs the right sign: positive going up, negative going down.
`range(10, 0)` uses the default step `1`, which counts up, so the range
is empty and the block never runs.

::: try-this
Open `exercises/18/04-step.py`. Change the first loop to count by 5,
and the second to count down from 20 by 2.
:::

### A running total

To add numbers up, keep a variable outside the loop and add to it on
every turn:

```python
total = 0
for level in range(1, 5):
    total = total + level * 10
print("Points after 4 levels:", total)
```

Output:

```text
Points after 4 levels: 100
```

`total` starts at `0` before the loop; each turn adds that level's
points, `10`, `20`, `30` and `40`, so it grows to `100`. This is a
**running total**. Chapter 20 names it and the other jobs loops do.

## `while True:` with `break`

`break` ends a loop at once and jumps to the first line after it. A
`while True:` loop never stops by itself, so `break` is its only way
out:

```python
n = 1
while True:
    if n * n > 100:
        break
    n = n + 1
print("First number whose square is over 100 is", n)
```

Output:

```text
First number whose square is over 100 is 11
```

Use `while True:` when the place to stop is in the middle of the block,
not at the top.

::: try-this
Open `exercises/18/05-break.py`. Change `100` to `1000` and run it. Is
the answer what you expected?
:::

## `continue`: skip the rest of one turn

`break` ends the whole loop. `continue` ends only the current turn:
Python skips the rest of the block and goes on with the next turn.

```python
for i in range(1, 11):
    if i % 2 == 0:
        continue
    print(i)
```

Output:

```text
1
3
5
7
9
```

For even `i`, `continue` skips the `print`. The loop itself carries on
to `10`.

::: try-this
Open `exercises/18/06-continue.py`. Change it to skip the multiples of
3 instead of the even numbers.
:::

## Asking until the input is valid

Chapter 13 showed that `int()` stops the program with a `ValueError`
when the user types something that is not a number. A loop fixes that:
keep asking until the answer is usable, then `break`.

The test uses the string method `.isdecimal()`. It gives `True` when
the string is not empty and every character is a decimal digit, such
as `0` to `9`, which is exactly what `int()` accepts.
`"42".isdecimal()` is `True`; `"abc"`, `""`, `"4.5"` and `"-3"` all
give `False`.

```python
while True:
    text = input("Pick a level (1-3): ").strip()
    if text.isdecimal():
        level = int(text)
        if level >= 1 and level <= 3:
            break
    print("Please type 1, 2 or 3.")

print("Starting level", level)
```

Input:

```text
abc
7
2
```

Output:

```text
Pick a level (1-3): abc
Please type 1, 2 or 3.
Pick a level (1-3): 7
Please type 1, 2 or 3.
Pick a level (1-3): 2
Starting level 2
```

`int(text)` only runs after `.isdecimal()` said yes, so it cannot fail.
The `break` is reached only for a number from 1 to 3; every other answer
falls through to the `print` and the loop asks again.

::: try-this
Open `exercises/18/03-ask-until-valid.py` and run it. Type a word, a
negative number and a decimal before a valid level. Then change it to
accept levels 1 to 5.
:::

## Homework

::: homework
### Problem 1 — Count to 20

Open `exercises/18/homework/01-count-to-20.py`. Use a `while` loop
to print 1 to 20, each on its own line.

### Problem 2 — Multiplication table of 7

Open `exercises/18/homework/02-mult-table-7.py`. Use a `for` loop
with `range()` to print the multiplication table of 7, from `7 * 1`
to `7 * 12`, in this shape:

```text
7 * 1 = 7
7 * 2 = 14
...
7 * 12 = 84
```

### Problem 3 — Stop at the threshold

Open `exercises/18/homework/03-stop-at-threshold.py`. Loop from 1,
adding each number to a running total. Stop once the total exceeds
100, then print the counter and the total at that moment.

### Challenge — Sum 1..N

Open `exercises/18/homework/04-sum-1-to-n.py`. Prompt for a positive
whole number `n`. Compute `1 + 2 + 3 + ... + n` with a `for` loop and
a running total. Then print the result of the formula `n * (n + 1) // 2`
on the next line; the two should agree. With `n` = 10:

Input:

```text
10
```

Output:

```text
Enter a positive whole number n: 10
Sum from 1 to 10 is 55
Formula gives 55
```
:::

Stuck or finished? Open the
[homework solutions page](18-loops-solutions.html).
