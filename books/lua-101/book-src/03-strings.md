# 03. Strings

Strings are the values you print most. Lua has a small but useful set
of tools for working with them: gluing them together, measuring them,
changing their case, repeating them, and formatting numbers into them.
This chapter covers the ones that show up daily.

## Joining strings with `..`

You have seen `..` (two dots) once already. It is the **concatenation**
operator. It takes two strings and produces a single new string with
the second stuck onto the end of the first:

```lua
local first = "Hello, "
local second = "world!"
print(first .. second)   -- Hello, world!
```

The original variables are not changed. `..` builds a new string and
returns it. If neither side is a variable, you can still glue text:

```lua
print("Level " .. 7 .. " complete")   -- Level 7 complete
```

A number on either side of `..` is automatically converted to its text
form. Booleans and `nil` are not — you have to wrap them with
`tostring()` first.

## Length with `#`

The `#` operator returns the length of a string in bytes (which is the
same as characters as long as the string is plain English):

```lua
print(#"hello")        -- 5
print(#"")             -- 0
local greeting = "Welcome"
print(#greeting)       -- 7
```

Use `#` when you need to know how long a string is — for centring
text, validating input length, or building borders.

::: try-this
Open `exercises/03/01-length.lua`. Add a line that prints the length of
your own name.
:::

## Changing case

Lua's string library lives in the table `string`. Two of the simplest
calls are `string.upper(s)` and `string.lower(s)`. Both return a
**new** string, leaving the original alone:

```lua
local name = "Keiko"
print(string.upper(name))   -- KEIKO
print(string.lower(name))   -- keiko
print(name)                  -- Keiko  (still the original)
```

## Repeating a string

`string.rep(s, n)` returns the string `s` repeated `n` times:

```lua
print(string.rep("-", 20))      -- --------------------
print(string.rep("ab", 3))      -- ababab
print(string.rep("=", 4) .. " TITLE " .. string.rep("=", 4))
-- ==== TITLE ====
```

This is the right tool for drawing borders or padding text.

## Formatting with `string.format`

When you need a string with numbers or text plugged into specific
spots, `string.format` is cleaner than a long chain of `..`. The first
argument is a **template** with placeholders that start with `%`. The
remaining arguments fill the placeholders in order:

```lua
local name = "Keiko"
local level = 7
local hp = 95
print(string.format("%s (Lv %d) HP %d", name, level, hp))
-- Keiko (Lv 7) HP 95
```

The placeholders you need today:

| Placeholder | What it expects | Example output |
|-------------|-----------------|----------------|
| `%s`        | a string        | `Keiko`        |
| `%d`        | a whole number  | `7`            |
| `%.2f`      | a decimal with two digits after the point | `3.14` |

There are many more, but those three cover most everyday uses. The
full list is in the Lua reference manual under `string.format`.

::: try-this
Open `exercises/03/02-format.lua`. Change the format string so the
output reads `Keiko has 95 HP at level 7` instead of the current
output.
:::

## Escape sequences

Some characters are awkward to put in a string because they collide
with Lua's own punctuation. The fix is an **escape sequence** — a
backslash `\` followed by a letter. Lua replaces it with the special
character:

| Sequence | What it becomes               |
|----------|-------------------------------|
| `\n`     | a newline (move to next line) |
| `\t`     | a tab                         |
| `\"`     | a literal double quote        |
| `\'`     | a literal single quote        |
| `\\`     | a literal backslash           |

Example:

```lua
print("Line 1\nLine 2\nLine 3")
-- Line 1
-- Line 2
-- Line 3

print("Name\tLevel\tHP")
-- Name    Level   HP

print("She said \"hi\" and waved.")
-- She said "hi" and waved.
```

## Multi-line strings

When a string spans many lines and contains lots of quotes, escape
sequences get noisy. Lua has another way to write strings: `[[` to
open and `]]` to close. Anything between them is the string, including
new lines and quotes:

```lua
local poem = [[
Roses are red,
Violets are blue,
"Pick a number,"
said the program to you.
]]

print(poem)
```

Multi-line strings are the same as regular strings once they are
created. They just give you a friendlier way to write them.

::: note
You met `[[ ]]` once before, as part of `--[[ ]]` for multi-line
**comments**. The brackets are the same idea — Lua reads everything
between them as one block. The `--` in front is what turns a multi-line
string into a multi-line comment.
:::

## Homework

::: homework
### Problem 1 — Loud and quiet

Open `exercises/03/homework/01-loud-and-quiet.lua`. A starter variable
holds your name. Print it three times: once as-is, once in upper case,
once in lower case.

### Problem 2 — Stat line

Open `exercises/03/homework/02-stat-line.lua`. Three variables are
declared at the top: a string name, a number level, a number hp.
Print one line, using `string.format`, in this exact shape:

    Keiko  Lv 7   HP 95

The labels (`Lv`, `HP`) and the spacing between fields can be done
with literal spaces inside the format string.

### Problem 3 — One-line three-line poem

Open `exercises/03/homework/03-three-line-poem.lua`. Print a three line
poem using **exactly one** call to `print`. The line breaks must come
from `\n` inside the string. Add a `--` comment after the print call
explaining why a single `print` call can produce three lines.

### Challenge — Title block

Open `exercises/03/homework/04-title-block.lua`. A variable holds a
title (any string of your choice). Print a block like this, where the
top and bottom rows of dashes are exactly the same length as the title
with two extra dashes on each side:

    ----- INVENTORY -----
    Inside text goes here
    ----- INVENTORY -----

Use `string.rep` and `#` to make the borders the right length without
counting by hand. Changing the title should change the border length
automatically.
:::

Stuck or finished? Open the
[homework solutions page](03-strings-solutions.html).
