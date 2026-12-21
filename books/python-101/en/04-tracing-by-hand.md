# 04. Tracing a program by hand

There are two ways to find out what a program does. Run it and watch, or
*be the computer*: read it one line at a time, in order, working out each
line on paper. That second skill is **tracing**, the most useful thing in
this part of the book. A programmer who can trace code can read it,
predict it, and find the bug — without ever pressing run.

## Being the computer, slowly

Back in Chapter 1 you learned that a computer does exactly what it is
told, in order, top to bottom. Tracing is that same job by hand. Line by
line. Never skip ahead. Never assume. When a line changes a value, cross
out the old value and write the new one.

Programs keep values under names. A name that holds a value, such as
`score` holding 72, is a **variable**: its value can vary while the
program runs. What makes tracing reliable is a **trace table**: a grid
with one column per variable and one row for each change. You fill it
in as you read.

## A worked trace

Here is a short program. Do not run it. Read it line by line, keeping a
table.

```python
a = 5
b = 3
total = a + b
a = a + 1
print(total)
print(a)
```

An assignment line like `x = ...` makes a name and puts a value in it,
or updates a value that already exists. The table, one line at a time:

| Line              | a | b | total |
|-------------------|---|---|-------|
| `a = 5`           | 5 |   |       |
| `b = 3`           | 5 | 3 |       |
| `total = a + b`   | 5 | 3 | 8     |
| `a = a + 1`       | 6 | 3 | 8     |

`print(...)` shows the value inside the parentheses on the screen, one
line per `print`. At `print(total)`, the table says `total` is 8. At
`print(a)`, it says `a` is 6. So the program prints this.

Output:

```text
8
6
```

The catch: `total` was worked out **once**, on the third line, while `a`
was still 5. Changing `a` afterwards does **not** redo `total`. The table
makes that obvious — `total` never changed after the row that set it.
Tracing reveals this; guessing hides it.

## Tracing a loop

A loop runs the same lines several times, so the table gets several rows
for one variable. Trace this:

```python
n = 4
result = 1
for i in range(1, n + 1):
    result = result * i
print(result)
```

`for i in range(1, n + 1):` repeats the indented line under it once
for each number in the range, putting that number in `i` first.
`range(a, b)` counts from `a` up to, but **not including**, `b`. It
stops *before* `b`. Here `n` is 4, so `range(1, n + 1)` is
`range(1, 5)`: the numbers 1, 2, 3, 4, and not 5. That is why the code
says `n + 1`: to include `n` itself.

So the loop runs with `i` as 1, then 2, 3, 4. Each time, the body
multiplies `result` by the current `i` (`*` means multiply):

| Round (`i`) | result before | result after |
|-------------|---------------|--------------|
| 1           | 1             | 1            |
| 2           | 1             | 2            |
| 3           | 2             | 6            |
| 4           | 6             | 24           |

After the loop, `result` is 24, so the program prints `24`. (You just
traced 1×2×3×4. That answer has a name — "4 factorial" — but you did not
need to know that to trace it.)

## Tracing a decision

For an `if`, you do not fill a table — you follow the one path whose
question is true. `if` asks a question; the indented lines under it run
only when the answer is yes. Text in quotes, like `"A"`, is printed as
it is. Three more new words appear here:

- `>=` means *is greater than or equal to*, or *is at least*.
  `score >= 90` asks "is `score` at least 90?".
- `elif` is short for *else if*. Its question is asked only when every
  question above it got the answer no.
- `else` takes whatever is left: it runs when every question above got
  no.

Trace this with `score` of 72:

```python
score = 72
if score >= 90:
    print("A")
elif score >= 70:
    print("B")
else:
    print("C")
```

Read it aloud: *is 72 at least 90? No, skip. Is 72 at least 70? Yes —
print `B`, skip the rest.* The output is `B`. Only the first true branch
runs; the rest are never looked at.

::: try-this
On paper, change the first line of the loop example to `n = 5`.
Add one more row to the trace table and work out the new printed value.
(You should get a number five times bigger than before.)
:::

## Why trace at all?

- **It finds bugs before you run.** Most bugs are a line that does
  something slightly different from what you pictured. Tracing forces you
  to read what each line *actually* says.
- **It reads other people's code.** Soon you will read Python examples
  from the internet. Tracing is how you understand them instead of hoping.
- **It makes you slow down where it matters.** A trace table is boring to
  fill in, and that is the point — boredom is your brain refusing to skip
  the hard line.

## Homework

Paper again. No computer. For each problem, build a trace table (or
follow the branch) and write down the final output. Write your answer
first. Check it later, when you can run code (from Chapter 7).

::: homework
### Problem 1 — Sum of a countdown

Trace this program and write the printed value.

```python
s = 0
for i in range(5, 0, -1):
    s = s + i
print(s)
```

(Hint: the third number in `range(5, 0, -1)` is the step, so the
loop counts *down* — `i` is 5, then 4, 3, 2, 1. It stops before 0.)

### Problem 2 — Building a string

Trace this and write exactly what is printed.

```python
word = "ha"
out = ""
for i in range(3):
    out = out + word
print(out)
```

The `+` glues two pieces of text together. `out` starts empty: `""`
is text with nothing in it. `range(3)`, with one number, starts at 0
and stops before 3, so `i` is 0, then 1, then 2: three rounds.

### Problem 3 — The swap

Trace this with a three-column table for `a`, `b` and `temp`. Write the final
output line. `print(a, b)` prints both values on one line, with a space
between them.

```python
a = 2
b = 7
temp = a
a = b
b = temp
print(a, b)
```

Explain in one sentence what job the `temp` variable is doing.

### Challenge — Spot the surprise

Trace this and write the printed value. Go slowly and trust the table:
two names change more than once.

```python
price = 100
discount = 20
price = price - discount
discount = discount + 10
price = price - discount
print(price)
```

Then write one sentence saying which value of `discount` the second
subtraction used, and why.
:::

Stuck or finished? Open the
[homework solutions page](04-tracing-by-hand-solutions.html).
