# 16. Loops

The other way to escape doing the same thing every run is the
**loop**: a block of code that repeats. Lua has three loop shapes.
This chapter covers all three plus the `break` keyword for stopping
early.

## `while` — repeat as long as the condition is true

`while` is the most general loop. It checks a condition, runs the
block if the condition is true, then checks again. It keeps going
until the condition becomes false.

```lua
local count = 10
while count > 0 do
    print(count)
    count = count - 1
end
print("Blast off!")
```

Run order:

1. Check `count > 0`. `count` is `10`, so true.
2. Run the body: print `10`, then set `count` to `9`.
3. Back to step 1. `count` is `9`, true. Print, decrement.
4. Repeat until `count` is `0`, then the condition fails and the loop
   exits. `print("Blast off!")` runs once.

::: warn
Inside the loop body, change a value the condition depends on, or
the loop never ends. A loop that never ends — an **infinite loop** —
locks the terminal. Stop it with **Ctrl + C**.
:::

## `repeat ... until` — runs the body first, then checks

`repeat` is `while`'s mirror image. It always runs the body **at
least once**, then checks the condition. The loop ends when the
condition becomes **true** (the opposite of `while`).

```lua
local count = 1
repeat
    print(count)
    count = count + 1
until count > 5
```

Output:

    1
    2
    3
    4
    5

Use `repeat` when the loop must run at least once, for example when
asking the user a question and re-asking on bad input. You will use
this in the Part 4 mini-project.

## `for` — repeat a known number of times

The third loop is the numeric **`for`**. It is the right tool when
the loop should run a known number of times. The shape:

```lua
for i = start, stop do
    -- body
end
```

`i` is a fresh variable that exists only inside the loop. Lua sets it
to `start` on the first run, increases it by `1` each round, and
stops when `i` would go past `stop`. Both ends are included.

```lua
for i = 1, 5 do
    print(i)
end
```

Output:

    1
    2
    3
    4
    5

### A step

A third value after `stop` is the **step** — how much `i` changes
each round. The default step is `1`. Use a different one to skip
or count backwards:

```lua
for i = 0, 100, 10 do      -- 0, 10, 20, ... 100
    io.write(i .. " ")
end
print()                    -- a blank line at the end

for i = 10, 1, -1 do       -- 10, 9, 8, ... 1
    io.write(i .. " ")
end
print()
```

The step has to be the right *sign* — positive when counting up,
negative when counting down. If the step is `0`, you have an
infinite loop. Lua will tell you.

::: try-this
Open `exercises/16/01-for-table.lua`. The file prints the
multiplication table of 7 from `7 * 1` to `7 * 10`. Change it to
print the multiplication table of any other number.
:::

## `break` — leave the loop early

Any of the three loops can be cut short with `break`. The program
jumps to whatever comes after the loop.

```lua
local n = 1
while true do
    if n * n > 100 then
        break
    end
    n = n + 1
end
print("First number whose square is over 100 is " .. n)
```

`while true do ... end` is a loop with no built-in exit condition.
The only way out is `break` (or an error). It is the shape to use
when the exit criterion is something more complicated than a single
comparison at the top.

## Homework

::: homework
### Problem 1 — Count to 20

Open `exercises/16/homework/01-count-to-20.lua`. Use a `while` loop
to print the numbers from 1 to 20, each on its own line.

### Problem 2 — Multiplication table of 7

Open `exercises/16/homework/02-mult-table-7.lua`. Use a numeric `for`
loop to print the multiplication table of 7 from `7 * 1` to `7 * 12`,
in this shape:

    7 * 1 = 7
    7 * 2 = 14
    ...
    7 * 12 = 84

### Problem 3 — Stop at the threshold

Open `exercises/16/homework/03-stop-at-threshold.lua`. Loop starting
from 1, adding the current number to a running total. Stop and print
the total as soon as it exceeds 100. Print the value of the counter
at the moment you stopped.

### Challenge — Sum 1..N

Open `exercises/16/homework/04-sum-1-to-n.lua`. Prompt for a positive
whole number `n`. Compute the sum `1 + 2 + 3 + ... + n` with a `for`
loop and a running total variable. Print:

    Sum from 1 to N is S

Then print the result of the formula `n * (n + 1) / 2` on the next
line — that is the closed-form answer. The two should agree.
:::

Stuck or finished? Open the
[homework solutions page](16-loops-solutions.html).
