# 09. The print toolkit

`print` has been your one window onto what a program is doing since
Chapter 07. It can do more than show a single string. This chapter
collects the handful of `print` tricks you will use in every program
from here on: showing several values at once, gluing pieces into one
line, printing numbers, and making blank lines.

## Several values, separated by tabs

Give `print` more than one value by separating them with commas. It
prints them on one line with a **tab** between each:

```lua
print("Name", "Level", "HP")
print("Keiko", 7, 95)
```

Output (the gaps are tab characters, so the columns roughly line up):

    Name    Level   HP
    Keiko   7       95

Notice two things. The values can be of different types — strings and
numbers mixed freely. And numbers need no quotes; `7` is a number,
`"7"` would be a string.

## One value, glued with `..`

The comma form always puts a tab between values. When you want full
control of the spacing, build a single string yourself with `..`, the
join operator you first met back in Chapter 07:

```lua
print("Level " .. 7 .. " reached!")
```

Output:

    Level 7 reached!

With `..` there is no automatic tab — you decide exactly what goes
between the pieces, including spaces. A number next to `..` is turned
into its text form automatically.

::: try-this
Open `exercises/09/01-comma-vs-glue.lua`. It prints the same three
values twice: once with commas, once glued with `..`. Run it and look
at the difference in spacing.
:::

## Commas or `..`: which to use?

Both are fine. A rough guide:

- **Commas** are quickest for a row of separate values, especially when
  the tab spacing is good enough (debugging, quick tables).
- **`..`** is the choice when you want a polished sentence with exact
  spacing and punctuation, like `"Keiko has 95 HP"`.

```lua
local name = "Keiko"
local hp = 95
print(name, "has", hp, "HP")        -- Keiko   has     95      HP
print(name .. " has " .. hp .. " HP")  -- Keiko has 95 HP
```

The second reads like a real sentence; the first has tab gaps. Pick the
one that fits.

## Blank lines

`print()` with nothing inside prints an empty line. Use it to space out
your output so it is easier to read:

```lua
print("Chapter 1")
print()
print("Chapter 2")
```

Output:

    Chapter 1

    Chapter 2

## A number is not its text

One last thing worth seeing clearly. These two look the same on screen
but are different types:

```lua
print(7)        -- the number seven
print("7")      -- a string containing the character 7
```

Both display `7`, but one is a number and the other is text — they are
different *types*. Lua can sometimes bridge the gap on its own, but you
should not count on it. You will meet types properly in the next part.
For now, just know that a number and the text version of that number
are not the same thing, even when they look identical on screen. This
matters in the input chapter, where everything the user types arrives
as text.

## Homework

Homework files are in `exercises/09/homework/`.

::: homework
### Problem 1 — A stat row

Open `exercises/09/homework/01-stat-row.lua`. Using a **single** `print`
with commas, print these three values on one line: the string `Keiko`,
the number `7`, and the number `95`. Run it and notice the tab gaps.

### Problem 2 — A polished line

Open `exercises/09/homework/02-polished-line.lua`. Print the exact line:

    Keiko has 95 HP at level 7

using `..` to glue the pieces, with the values `name`, `hp`, and
`level` taken from the variables at the top of the file. The spacing
must match exactly — one space between words.

### Problem 3 — Spaced out

Open `exercises/09/homework/03-spaced-out.lua`. Print three lines of
text with a single blank line between each, using `print()` for the
blanks. Five `print` calls in total.

### Challenge — Receipt

Open `exercises/09/homework/04-receipt.lua`. Three items with prices
are in variables. Print a little receipt: each item on its own line as
`name .. ": " .. price`, then a blank line, then a total line built
with `..`. You worked out the total earlier in the file.
:::

Stuck or finished? Open the
[homework solutions page](09-print-toolkit-solutions.html).
