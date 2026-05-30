# 05. Getting input — Homework solutions

The `.lua` solution files are in `exercises/05/homework/solutions/`.

## Problem 1 — Greet by name

**Problem.** Prompt with `io.write`, read with `io.read`, greet with
an exclamation mark.

**How to think about it.** Three lines: write the prompt, read the
answer, print the greeting. The exclamation mark sits inside the
output string, after the variable.

**Worked solution.**

```lua
io.write("First name: ")
local name = io.read()
print("Hello, " .. name .. "!")
```

**Common mistakes.**

- Forgetting the trailing space inside the prompt. `"First name:"`
  leaves the cursor pressed up against the colon. `"First name: "`
  with one space is the standard.

## Problem 2 — Sum of two

**Problem.** Read two numbers; print `a + b = c`.

**How to think about it.** Two prompts and two reads, each wrapped in
`tonumber`. The output string is built with `..` and uses the three
numeric values.

**Worked solution.**

```lua
io.write("First number:  ")
local a = tonumber(io.read())
io.write("Second number: ")
local b = tonumber(io.read())

local c = a + b
print(a .. " + " .. b .. " = " .. c)
```

**Common mistakes.**

- Skipping `tonumber`. The values stay as strings; `a + b` then fails
  with *attempt to perform arithmetic on a string value*.
- Putting `tonumber` around the *prompt* instead of the *answer*.
  `tonumber("First number: ")` is `nil`, which makes the bug appear
  one line later.

## Problem 3 — Years to retirement

**Problem.** Compute `65 - age` and print a labelled sentence.

**How to think about it.** One prompt, one read, one subtraction, one
print. Be careful with the order of operations: you want `65 - age`,
not `age - 65`.

**Worked solution.**

```lua
io.write("Your current age: ")
local age = tonumber(io.read())

local years_left = 65 - age
print("You have " .. years_left .. " years until retirement.")
```

**Common mistakes.**

- Doing `age - 65` and printing a negative number for everyone under
  65. Subtraction is not commutative — order matters.

## Challenge — BMI

**Problem.** Prompt for height and weight (decimals), compute BMI,
print it to one decimal place.

**How to think about it.** Two prompts, two reads, both through
`tonumber`. The formula `weight / (height * height)` produces a float.
`string.format("%.1f", bmi)` shows it with one digit after the
decimal point.

**Worked solution.**

```lua
io.write("Height in metres (e.g. 1.78): ")
local height = tonumber(io.read())
io.write("Weight in kg (e.g. 72.5):     ")
local weight = tonumber(io.read())

local bmi = weight / (height * height)

print(string.format("BMI: %.1f", bmi))
```

**Common mistakes.**

- Forgetting the parentheses in `height * height`. Without them,
  `weight / height * height` is read left to right: divide weight by
  height, then multiply the result by height. The two heights cancel
  out and you get weight back.
- Treating the height in centimetres (like `178`) instead of metres
  (`1.78`). BMI uses metres. The starter prompt says so.

## Done?

Every Part 2 chapter is done. The mini-project — the
[Character Sheet](project-02-character-sheet.html) — uses everything
from chapters 02 through 05.
