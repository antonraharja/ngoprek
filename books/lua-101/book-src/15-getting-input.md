# 15. Getting input

Up until now every value has been written into the program by you,
the author. That makes programs predictable but not interactive.
This chapter introduces `io.read`, which pauses the program and waits
for the user to type something into the terminal.

## `io.read` — read one line

`io.read()` (no arguments) pauses, waits for the user to type a line
and press **Enter**, then returns whatever they typed as a **string**.
The newline at the end is not included.

```lua
print("What is your name?")
local name = io.read()
print("Hello, " .. name)
```

Run that file. The terminal prints the question, waits for you to
type your name and press Enter, then prints the greeting. The program
ends.

::: try-this
Open `exercises/15/01-read-name.lua` and run it twice. Type different
names and notice that the greeting changes to match.
:::

## Prompting on the same line

`print` always adds a newline at the end. When you want the cursor to
stay on the same line as the question (so the user types right next
to the question mark), use `io.write` instead:

```lua
io.write("What is your name? ")
local name = io.read()
print("Hello, " .. name)
```

`io.write` writes its argument to the terminal without a newline.
The visible difference is small, but it makes the program look more
polished:

    What is your name? Keiko
    Hello, Keiko

versus the `print` form:

    What is your name?
    Keiko
    Hello, Keiko

Use either. The book uses `io.write` for prompts from here on.

## Reading a number

`io.read()` always returns a **string**, even when the user types
digits. To do maths with a number the user typed, run it through
`tonumber`:

```lua
io.write("Enter a number: ")
local text = io.read()
local n = tonumber(text)
print("Twice that is " .. (n * 2))
```

The parentheses around `n * 2` make sure the multiplication happens
*before* the `..` joins the result onto the string. Without the
parentheses, Lua tries to glue `2` onto the string first and gets
confused.

::: warn
If the user types something that is not a number, `tonumber` returns
`nil`. Trying to do maths on `nil` (`nil * 2`) is an error. You will
fix this properly in chapter 16 by checking the value with `if`. For
now, just type numbers when the program asks for them.
:::

## Reading several values

To read more than one value, call `io.read` once per value:

```lua
io.write("First number:  ")
local a = tonumber(io.read())
io.write("Second number: ")
local b = tonumber(io.read())
print("Sum: " .. (a + b))
```

Notice the nested call: `tonumber(io.read())`. The inner call runs
first and returns the typed string; the outer call converts it to a
number. This is the same idea as `print(type(x))` from chapter 11 —
functions can be passed the results of other functions directly.

## Homework

::: homework
### Problem 1 — Greet by name

Open `exercises/15/homework/01-greet-by-name.lua`. Prompt for a first
name with `io.write`, read it, then print `Hello, <name>!`. The
exclamation mark is part of the output.

### Problem 2 — Sum of two

Open `exercises/15/homework/02-sum-of-two.lua`. Prompt for two
numbers (separate prompts), convert each with `tonumber`, then print
their sum in this shape:

    a + b = c

where `a`, `b`, `c` are the actual values.

### Problem 3 — Years to retirement

Open `exercises/15/homework/03-retirement.lua`. Ask the user their
current age. Compute years left until age 65. Print:

    You have N years until retirement.

(If someone is over 65, the number is negative. That is fine — you do
not need to handle that case specially yet.)

### Challenge — BMI

Open `exercises/15/homework/04-bmi.lua`. Ask for the user's height in
metres (a decimal, like `1.78`) and weight in kilograms (a decimal,
like `72.5`). Compute Body Mass Index using:

    bmi = weight / (height * height)

Print the result rounded to one decimal place using `string.format`
with the `%.1f` placeholder. Label it clearly.
:::

Stuck or finished? Open the
[homework solutions page](15-getting-input-solutions.html).
