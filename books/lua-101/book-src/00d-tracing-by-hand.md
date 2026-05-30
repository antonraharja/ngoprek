# 0D. Tracing a program by hand

You can find out what a program does in two ways. One is to run it and
watch. The other is to *be the computer*: read the program one line at
a time, in order, and work out what each line does on a sheet of paper.
That second skill is called **tracing**, and it is the single most
useful thing in this whole part of the book. A programmer who can trace
code can read it, predict it, and find the bug in it — without ever
pressing run.

## Being the computer, slowly

Back in Chapter 0A you learned that a computer does exactly what it is
told, in order, top to bottom. Tracing is you doing the same job by
hand. You go line by line. You never skip ahead. You never assume.
When a line changes a value, you cross out the old value and write the
new one.

The trick that makes this reliable is a **trace table**: a grid with
one column for each variable, and one row for each time something
changes. You fill it in as you read.

## A worked trace

Here is a short program. Do not run it. Read it line by line and keep
a table.

```lua
local a = 5
local b = 3
local total = a + b
a = a + 1
print(total)
print(a)
```

A `local x = ...` line makes a name and puts a value in it. A plain
`x = ...` line changes a value that already exists. Here is the table,
filled in one line at a time:

| Line              | a | b | total |
|-------------------|---|---|-------|
| `local a = 5`     | 5 |   |       |
| `local b = 3`     | 5 | 3 |       |
| `local total = a + b` | 5 | 3 | 8 |
| `a = a + 1`       | 6 | 3 | 8     |

When the program reaches `print(total)`, the table says `total` is 8.
When it reaches `print(a)`, the table says `a` is 6. So the output is:

    8
    6

Notice the catch: `total` was worked out **once**, on the third line,
when `a` was still 5. Changing `a` afterwards does **not** go back and
redo `total`. The table makes that obvious — `total` never changed
after the row it was set. This is the kind of thing tracing reveals and
guessing hides.

## Tracing a loop

A loop runs the same lines several times. In the table, that means
several rows for the same variable. Trace this:

```lua
local n = 4
local result = 1
for i = 1, n do
    result = result * i
end
print(result)
```

The loop runs with `i` set to 1, then 2, then 3, then 4. Each time, the
body multiplies `result` by the current `i`:

| Round (`i`) | result before | result after |
|-------------|---------------|--------------|
| 1           | 1             | 1            |
| 2           | 1             | 2            |
| 3           | 2             | 6            |
| 4           | 6             | 24           |

After the loop, `result` is 24, so the program prints `24`. (You just
traced the program that multiplies 1×2×3×4. That answer has a name —
"4 factorial" — but you did not need to know that to trace it.)

## Tracing a decision

For an `if`, you do not fill a table — you follow the one path whose
question is true. Trace this with `score` set to 72:

```lua
local score = 72
if score >= 90 then
    print("A")
elseif score >= 70 then
    print("B")
else
    print("C")
end
```

Read it aloud: *is 72 at least 90? No, skip. Is 72 at least 70? Yes —
print `B`, and skip the rest.* The output is `B`. Only the first true
branch runs; the others are never even looked at.

::: try-this
Take the loop example above and, on paper, change the first line to
`local n = 5`. Add one more row to the trace table and work out the new
printed value. (You should get a number five times bigger than before.)
:::

## Why trace at all?

- **It finds bugs before you run.** Most bugs are a line that does
  something slightly different from what you pictured. Tracing forces
  you to look at what each line *actually* says.
- **It reads other people's code.** Soon you will paste Roblox examples
  from the internet. Tracing is how you understand them instead of
  hoping.
- **It makes you slow down at the exact spot that matters.** A trace
  table is boring to fill in, and that is the point — boredom is your
  brain not skipping the hard line.

## Homework

Paper again. No computer. For each problem, build a trace table (or
follow the branch) and write down the final output. Then, *only after*
you have committed to an answer, you may check it later when you reach
the chapter that lets you run code.

::: homework
### Problem 1 — Sum of a countdown

Trace this program and write the printed value.

```lua
local s = 0
for i = 5, 1, -1 do
    s = s + i
end
print(s)
```

(Hint: the loop counts *down* — `i` is 5, then 4, then 3, then 2,
then 1.)

### Problem 2 — Building a string

Trace this and write exactly what is printed.

```lua
local word = "ha"
local out = ""
for i = 1, 3 do
    out = out .. word
end
print(out)
```

The `..` glues two pieces of text together. `out` starts empty.

### Problem 3 — The swap

Trace this with a two-column table for `a` and `b`. Write the final
line of output.

```lua
local a = 2
local b = 7
local temp = a
a = b
b = temp
print(a, b)
```

Explain in one sentence what job the `temp` variable is doing.

### Challenge — Spot the surprise

Trace this and write the printed value. Most people guess wrong on
their first read, so go slowly and trust the table.

```lua
local price = 100
local discount = 20
local final = price - discount
discount = 50
print(final)
```

After you have your answer, write one sentence explaining why changing
`discount` on the second-to-last line did or did not affect `final`.
:::

Stuck or finished? Open the
[homework solutions page](00d-tracing-by-hand-solutions.html).
