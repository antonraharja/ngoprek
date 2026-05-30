# 18. Loops — Homework solutions

The `.lua` solution files are in `exercises/18/homework/solutions/`.

## Problem 1 — Count to 20

**Problem.** Print 1 through 20 with a `while` loop.

**How to think about it.** A `while` loop needs three things: a
starting value, a stopping condition, and an update inside the body.
Start at 1, stop when the count exceeds 20, increase by 1 each round.

**Worked solution.**

```lua
local i = 1
while i <= 20 do
    print(i)
    i = i + 1
end
```

**Common mistakes.**

- Forgetting `i = i + 1` inside the loop. Without it, the condition
  is true forever and the loop never ends.
- Using `i < 20` and being surprised that 20 is missing. `<=` includes
  the endpoint.

## Problem 2 — Multiplication table of 7

**Problem.** Print `7 * i = result` for `i` from 1 to 12.

**How to think about it.** This is the textbook use of numeric `for`.
The body prints one line, using `i` and `7 * i`.

**Worked solution.**

```lua
for i = 1, 12 do
    print("7 * " .. i .. " = " .. (7 * i))
end
```

The parentheses around `7 * i` are not strictly required because
multiplication has higher precedence than `..`, but they make the
intent unambiguous.

**Common mistakes.**

- Writing `for i = 1, 12, 1 do`. The third argument is the step. The
  default is already `1`, so this is just noise. Leave it out.
- Confusing `7 * i` (the value to print) with `i` (the loop counter).

## Problem 3 — Stop at the threshold

**Problem.** Add 1, 2, 3, ... to a total. Stop as soon as the total
exceeds 100. Print the counter and the total.

**How to think about it.** Two variables: a counter that grows by 1
each round, and a total that grows by the current counter each round.
The exit is `total > 100`, which is most natural inside the loop
with `if ... break`. A `while true do` makes that pattern clear.

**Worked solution.**

```lua
local i = 1
local total = 0

while true do
    total = total + i
    if total > 100 then
        break
    end
    i = i + 1
end

print("Stopped at i = " .. i .. " with total = " .. total)
```

For `i` = 1..14, the sum is `1+2+...+14 = 105`, which is the first
total over 100. The output:

    Stopped at i = 14 with total = 105

**Common mistakes.**

- Adding `i = i + 1` *before* the addition to `total`. That shifts
  the meaning: the *next* `i` is added, not the current one. Decide
  the order on purpose.
- Putting the `break` after `i = i + 1`. Then the printed `i` is one
  larger than the value that pushed the total past 100. Both are
  defensible, but be deliberate.

## Challenge — Sum 1..N

**Problem.** Read `n`, sum 1..n with a `for` loop, compare with the
closed-form `n * (n + 1) / 2`.

**How to think about it.** A `for` loop running from 1 to `n` adds
each counter value to a total. The closed-form sum of the first `n`
positive integers is `n * (n + 1) / 2`, a result attributed to a
young Gauss. Print both and confirm they match.

**Worked solution.**

```lua
io.write("Enter a positive whole number n: ")
local n = tonumber(io.read())

local total = 0
for i = 1, n do
    total = total + i
end

print("Sum from 1 to " .. n .. " is " .. total)
print("Formula gives " .. (n * (n + 1) / 2))
```

The `/` operator produces a float, so the second line will show a
trailing `.0`. That is fine and expected.

**Common mistakes.**

- Forgetting to declare `total` to `0` before the loop. If `total`
  starts as `nil`, `nil + 1` is an error.
- Writing the formula as `n * n + 1 / 2`. The order of operations
  matters: parentheses around `(n + 1)` are required.

## Done?

You can now repeat work with every kind of loop. Next, **Nested loops**
puts loops inside loops to build grids, and **Loop patterns** names the
jobs loops do most. After that, Part 4's two mini-projects — a
[Number Guessing Game](project-03-number-guess.html) and
Rock-Paper-Scissors — combine decisions and repetition.
