# 20. Loop patterns

Most loops you will ever write are one of four shapes. Once you can name
them, you stop inventing each loop from scratch and start reaching for
the pattern that fits. This chapter names the four: **accumulate**,
**count**, **search**, and **flag**. Each runs a loop and does one small
job. The examples count over a range of numbers; the same shapes work on
anything you can loop over.

## 1. Accumulate — build up a result

Start with a holding variable, then change it on every turn. The running
total is the classic case:

```lua
local sum = 0
for i = 1, 10 do
    sum = sum + i
end
print(sum)       -- 55
```

The shape is always: set a starting value *before* the loop, update it
*inside* the loop, use it *after*. Accumulating also builds strings
(start with `""`, glue on each piece) and finds a maximum (start low,
raise it whenever you see something bigger).

## 2. Count — how many match?

A counter is an accumulator that only goes up by one, and only when a
condition is met. "How many numbers from 1 to 30 divide evenly by 3?"

```lua
local hits = 0
for i = 1, 30 do
    if i % 3 == 0 then
        hits = hits + 1
    end
end
print(hits)      -- 10
```

The `if` inside the loop is the test; `hits = hits + 1` is the tally.

## 3. Search — find the first match and stop

When you only need the *first* value that fits, use `break` to leave the
loop the moment you find it. There is no point continuing:

```lua
local first
for i = 1, 100 do
    if i * i > 50 then
        first = i
        break
    end
end
print(first)     -- 8   (because 8 × 8 = 64, the first square over 50)
```

`first` starts as `nil`. If nothing had matched, it would stay `nil` —
a useful "not found" answer you can test with `if`.

## 4. Flag — did *any* turn match?

Sometimes you do not want the value, just a yes/no: "is any number from
1 to 20 divisible by 7?" Keep a boolean that starts `false` and flips to
`true` if you ever see a match:

```lua
local found = false
for i = 1, 20 do
    if i % 7 == 0 then
        found = true
    end
end
print(found)     -- true   (7 and 14 are in range)
```

If you only care *whether* one exists, you can `break` the moment the
flag flips — that turns it into a search. Flag and search are cousins.

::: try-this
Open `exercises/20/01-patterns.lua`. It accumulates the sum of 1 to 20.
Add the count pattern below it to print how many numbers in that range
are even.
:::

## Mixing the patterns

Real programs combine these. One pass over a range can **accumulate** a
total, **count** how many fit a rule, and **flag** whether something
special appeared — all at once:

```lua
local total = 0
local evens = 0
local has_multiple_of_5 = false

for i = 1, 10 do
    total = total + i                       -- accumulate
    if i % 2 == 0 then evens = evens + 1 end -- count
    if i % 5 == 0 then has_multiple_of_5 = true end  -- flag
end

print("total", total)              -- 55
print("evens", evens)              -- 5
print("multiple of 5?", has_multiple_of_5)  -- true
```

One loop, three patterns, three answers.

## Homework

Homework files are in `exercises/20/homework/`.

::: homework
### Problem 1 — Factorial

Open `exercises/20/homework/01-product.lua`. Using the accumulate
pattern, multiply the numbers from 1 to 5 together and print the result.
(Hint: a product starts at `1`, not `0` — anything times zero is zero.)

### Problem 2 — Count multiples

Open `exercises/20/homework/02-count-multiples.lua`. Count and print how
many numbers from 1 to 50 divide evenly by 7, using the count pattern.

### Problem 3 — First big square

Open `exercises/20/homework/03-first-big.lua`. Use the search pattern to
find and print the first number whose square is over 200, checking from
1 upward and stopping with `break`.

### Challenge — Range stats in one pass

Open `exercises/20/homework/04-stats.lua`. In a single loop over 1 to 20,
work out and print three things: the total of all the numbers
(accumulate), how many are even (count), and whether any number in the
range is divisible by 9 (flag).
:::

Stuck or finished? Open the
[homework solutions page](20-loop-patterns-solutions.html).
