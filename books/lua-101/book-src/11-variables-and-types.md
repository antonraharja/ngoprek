# 11. Variables and types

Chapter 7 wrote text directly inside `print` calls. That works, but
when a piece of information is needed in more than one place it has to
be typed out every time. Variables fix that. A **variable** is a name
that stands in for a value, so the value can be written once and used
many times.

## Declaring a variable

This is the most common shape of a variable declaration in Lua:

```lua
local name = "Keiko"
print(name)
```

There are four things going on in that first line:

- `local` is a keyword that says *create a new variable that lives
  inside this file*. Always use it. The reason is in the box below.
- `name` is the variable's name. You pick this.
- `=` is the **assignment** operator. It puts the value on the right
  into the variable on the left. It does **not** mean "equal to" the
  way it does in maths.
- `"Keiko"` is the value being stored.

After that line runs, the word `name` is a stand-in for the string
`"Keiko"`. So `print(name)` prints `Keiko`.

::: warn
If you forget `local`, the variable still works, but it becomes a
**global** variable. Globals are shared across the whole program and
cause hard-to-find bugs as the program grows. Always write `local` in
front of the first time you use a name. The rest of this book does.
:::

## Changing a variable

A variable's value can change. Use `=` again, **without** `local` the
second time:

```lua
local score = 0
print(score)   -- prints 0
score = 50
print(score)   -- prints 50
```

`local` belongs only on the *first* mention of a name. Repeating
`local` makes a new, separate variable that happens to have the same
name, which is almost never what you want.

::: try-this
Open `exercises/11/01-variables.lua`. Change the starting value of
`score` and run the file. Both `print` calls should change in step.
:::

## Types

A value is not just *data* in Lua; it also has a **type**. The four
types you need right now are:

- **string** — text, written between quotes: `"hello"`, `'a'`, `""`
  (the empty string).
- **number** — any number, with or without a decimal point: `0`,
  `-7`, `3.14`.
- **boolean** — exactly two values: `true` and `false`. No quotes.
- **nil** — the absence of any value at all.

`type()` is a built-in function that returns the type of a value as a
string:

```lua
print(type("hello"))   -- string
print(type(7))         -- number
print(type(true))      -- boolean
print(type(nil))       -- nil
```

## Variable names

You pick variable names. Lua has rules about which names are allowed:

- They can contain letters, digits, and the underscore character `_`.
- They cannot **start** with a digit. `level1` is fine; `1level` is
  not.
- They are **case sensitive**. `Score`, `score`, and `SCORE` are three
  different names.
- They cannot be one of Lua's reserved words: `and`, `break`, `do`,
  `else`, `elseif`, `end`, `false`, `for`, `function`, `goto`, `if`,
  `in`, `local`, `nil`, `not`, `or`, `repeat`, `return`, `then`,
  `true`, `until`, `while`. You will meet most of these in later
  chapters.

Beyond the rules, follow these habits:

- **Choose meaningful names.** `player_name` beats `n`. `hit_points`
  beats `hp` once code gets long, though `hp` is fine for short scripts.
- **Lower case with underscores** is the usual style in Lua: `max_score`,
  `enemy_count`. CamelCase (`maxScore`) is also common, especially in
  Roblox. Pick one and stick to it inside a file.

## Printing a variable

`print` does not need quotes around variable names. Quotes are only for
when you are typing text directly:

```lua
local level = 7
print("Level:", level)        -- Level:    7
print("Level: " .. level)     -- Level: 7
```

The first line uses `print`'s tab separator. The second uses `..` to
glue the string `"Level: "` and the value of `level` into one string.

::: note
`..` between a string and a number works because Lua converts the
number to its text form on the fly. This convenience does not mean
numbers and strings are the same thing. `7` and `"7"` are different
types, even though they look similar.
:::

## Multi-assignment

Lua lets you declare more than one variable on one line and assign more
than one value at a time. Names on the left are paired with values on
the right by position:

```lua
local name, level = "Keiko", 7
print(name, level)   -- Keiko    7
```

This is useful for grouping related declarations. It is also the basis
of a neat trick — swapping two variables in one step:

```lua
local a, b = 1, 2
a, b = b, a
print(a, b)   -- 2  1
```

Lua reads the whole right side first, then assigns. So `a, b = b, a`
takes the *current* `b` and the *current* `a` and puts them in the
opposite slots.

## Homework

Homework starters are in `exercises/11/homework/`.

::: homework
### Problem 1 — Player vitals

Open `exercises/11/homework/01-player-vitals.lua`. Declare four `local`
variables called `name`, `level`, `hit_points`, and `alive`, with
values of your choice. The first must be a string, the second and
third must be numbers, and the fourth must be a boolean. Print each
one on its own line with a label, like `Name: Keiko`.

### Problem 2 — Type checker

Open `exercises/11/homework/02-type-checker.lua`. Use `type()` to print
the type of each of these five values, one per line:

- the string `"world"`,
- the number `42`,
- the number `3.14`,
- the boolean `false`,
- `nil`.

### Problem 3 — Rename and reassign

Open `exercises/11/homework/03-rename-and-reassign.lua`. The starter
file has three variables called `a`, `b`, and `c` with random-looking
values. Rename them to something meaningful given their values, print
the originals, change all three to new values, then print them again.

### Challenge — The nil mystery

Open `exercises/11/homework/04-nil-mystery.lua`. Declare a `local`
variable without giving it a value. Print its type. Then give it a
string value and print its type again. Add a short multi-line comment
explaining, in your own words, what `nil` means.
:::

Stuck or finished? Open the
[homework solutions page](11-variables-and-types-solutions.html).
