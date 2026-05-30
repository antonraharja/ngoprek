# 12. Strings — Homework solutions

The `.lua` solution files are in `exercises/12/homework/solutions/`.

## Problem 1 — Loud and quiet

**Problem.** Print a name three times: original, upper, lower.

**How to think about it.** Two new functions are needed:
`string.upper(s)` and `string.lower(s)`. Neither one changes the
original variable, so all three print calls reference the same
`name`.

**Worked solution.**

```lua
local name = "Keiko"

print(name)
print(string.upper(name))
print(string.lower(name))
```

**Common mistakes.**

- Writing `name = string.upper(name)` between prints. That replaces
  the original value, so the third print also produces upper case
  (because `string.lower("KEIKO")` is `"keiko"`, which is fine, but
  the second of the three would be wrong if you also did
  `name = string.lower(name)` between prints). Keep the original
  untouched.

## Problem 2 — Stat line

**Problem.** Use `string.format` to produce `Keiko  Lv 7   HP 95`.

**How to think about it.** Three values, three placeholders: `%s`
for the name, `%d` for the level, `%d` for HP. The literal labels
(`Lv`, `HP`) and the spaces between fields are part of the format
string itself.

**Worked solution.**

```lua
local name = "Keiko"
local level = 7
local hp = 95

print(string.format("%s  Lv %d   HP %d", name, level, hp))
```

The double-space after `%s` and the triple-space after the level value
match the requested output exactly. Adjust the spaces to taste.

**Common mistakes.**

- Using `%d` for a string or `%s` for a number. The wrong placeholder
  for the wrong type produces an error like *bad argument to format*.
  Pair `%s` with strings and `%d` with whole numbers.
- Forgetting to pass enough arguments. Three placeholders need three
  values.

## Problem 3 — One-line three-line poem

**Problem.** One `print` call, three lines of output, separated by
`\n`.

**How to think about it.** Inside a regular string, `\n` is the
newline character. So one string with two `\n`s in it becomes three
lines once printed. The comment at the end has to say *why*: because
`print` writes whatever it is handed, and what it is handed already
contains newline characters.

**Worked solution.**

```lua
print("Code is poetry,\nbugs are typos,\nfix them and ship.")
-- One print call still produced three lines because the string itself
-- contained two `\n` characters, each of which Lua replaces with a
-- newline before sending to the terminal.
```

**Common mistakes.**

- Writing `\\n` instead of `\n`. The double backslash means a literal
  backslash followed by an `n`. Lua does not treat it as a newline.

## Challenge — Title block

**Problem.** Print a title with a dashed border above and below. The
border length is computed from the title length, not typed out.

**How to think about it.** The border has to be `#title + 4`
characters long (two dashes on each side of `" TITLE "`). To build a
row of dashes that length, use `string.rep("-", n)`. Build the middle
row by gluing dashes, spaces, the title, more spaces, and dashes.

**Worked solution.**

```lua
local title = "INVENTORY"

local border = string.rep("-", #title + 4)
local middle = "-- " .. title .. " --"

print(border)
print(middle)
print("Inside text goes here")
print(middle)
print(border)
```

The output for `title = "INVENTORY"`:

    -------------
    -- INVENTORY --
    Inside text goes here
    -- INVENTORY --
    -------------

Change `title` to `"SHOP"` and the border shrinks. That is the point
of using `#title` rather than counting dashes by hand.

**Common mistakes.**

- Hard-coding the number of dashes. The whole point of the challenge
  is to compute the length from `#title`.
- Confusing `#title + 4` (length of the border in characters) with the
  string content itself. The first is a number used as an argument to
  `string.rep`; the second is the actual text.

## Done?

Next is **Numbers and math**, then **Getting input**, then the Part 3
mini-project.
