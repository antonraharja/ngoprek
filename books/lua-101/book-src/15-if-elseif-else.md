# 15. if / elseif / else

Programs so far have done the same thing every time they ran. This
chapter adds the idea of a **condition**: a question whose answer is
`true` or `false`. Based on that answer, the program runs one block
of code instead of another.

## Comparing values

A condition is built out of comparison operators. They each compare
two values and return a boolean:

| Operator | Meaning                                    |
|----------|--------------------------------------------|
| `==`     | equal to                                   |
| `~=`     | not equal to (note: `~`, not `!`)          |
| `<`      | less than                                  |
| `>`      | greater than                               |
| `<=`     | less than or equal to                      |
| `>=`     | greater than or equal to                   |

```lua
print(7 == 7)     -- true
print(7 == 8)     -- false
print("a" == "A") -- false  (case matters)
print(7 ~= 8)     -- true
print(3 < 5)      -- true
print(3 >= 3)     -- true
```

::: warn
The equality operator is `==` (two equals signs). A single `=` is
**assignment** — it changes a variable. Writing `if x = 7` is a
syntax error. Lua will refuse to run it.
:::

## The `if` statement

`if` runs a block of code only when its condition is true.

```lua
local age = 16
if age >= 18 then
    print("You can vote.")
end
```

Read it left to right: *if the age is at least 18, then print the
message, end of the if*. The indentation (four spaces is the usual
amount) is for the human reader; Lua does not require it. But always
write code indented. It makes mistakes easier to spot.

## `else` for the other case

`else` runs when the condition is false. Together with `if` it covers
both possibilities exactly once:

```lua
local age = 16
if age >= 18 then
    print("You can vote.")
else
    print("Not old enough to vote yet.")
end
```

Only one of the two `print` lines runs, never both.

## `elseif` for chains

When there are more than two cases, chain them with `elseif`. Lua
tries each condition in order and stops at the first one that is
true:

```lua
local score = 73
if score >= 90 then
    print("Grade: A")
elseif score >= 80 then
    print("Grade: B")
elseif score >= 70 then
    print("Grade: C")
elseif score >= 60 then
    print("Grade: D")
else
    print("Grade: F")
end
```

Order matters in an `elseif` chain. Lua takes the *first* match. If
the top condition was `score >= 60`, every passing grade would get
a `D` and nobody would ever see A, B, or C.

::: try-this
Open `exercises/15/01-grade.lua`. Change the `score` value and run
the file. Try values right at the boundaries (60, 70, 80, 90) to be
sure `>=` includes them.
:::

## Combining conditions with `and`, `or`, `not`

Sometimes a single comparison is not enough. Lua has three logical
operators that combine booleans:

| Operator | Meaning                                       |
|----------|-----------------------------------------------|
| `and`    | true if **both** sides are true               |
| `or`     | true if **either** side is true               |
| `not`    | flips true to false and false to true         |

```lua
local level = 12
local has_key = true

if level >= 10 and has_key then
    print("You can enter the dungeon.")
end

if level < 10 or not has_key then
    print("You are blocked.")
end
```

Note: spell them out as words. Lua does not use `&&`, `||`, or `!`.

## Truthy and falsy

The conditions above all produce real booleans (`true` or `false`).
But `if` accepts any value at all. Lua's rule is:

- **`nil` and `false`** are *falsy* — they cause `if` to skip its block.
- **Everything else** is *truthy* — including `0`, `""`, and `0.0`.

This is surprising at first, especially the bit about `0` being
truthy. The practical use is checking whether a variable has been
assigned to something:

```lua
local name = io.read()    -- could be nil if input is empty in some cases
if name then
    print("Hello, " .. name)
else
    print("No name was entered.")
end
```

::: try-this
Open `exercises/15/02-truthy.lua`. Run it. Compare the output to your
expectation. The result for `0` and `""` often surprises people.
:::

## Homework

::: homework
### Problem 1 — Even or odd

Open `exercises/15/homework/01-even-or-odd.lua`. Prompt for a number.
Print `even` or `odd` based on whether `n % 2` is `0`.

### Problem 2 — Roblox level gate

Open `exercises/15/homework/02-level-gate.lua`. Two variables are at
the top: `level` (a number) and `has_key` (a boolean). Print
`You can enter the dungeon.` only when the player is at least level
10 **and** has the key. Otherwise print one of:

- `Level too low.` (if the level alone is the problem),
- `Missing the key.` (if the level is fine but the key is missing),
- `Level too low and missing the key.` (if both are wrong).

### Problem 3 — Grade letter

Open `exercises/15/homework/03-grade-letter.lua`. Prompt for a score
(0 to 100). Print the corresponding grade letter A, B, C, D, or F
using the same cutoffs as the example in this chapter.

### Challenge — Largest of three

Open `exercises/15/homework/04-largest-of-three.lua`. Three variables
hold three numbers. Print the largest. Solve it with `if` and the
comparison operators — no loops, no tables, no `math.max`. The
twist: handle ties cleanly (if two numbers are equal and both are the
largest, print one of them).
:::

Stuck or finished? Open the
[homework solutions page](15-if-elseif-else-solutions.html).
