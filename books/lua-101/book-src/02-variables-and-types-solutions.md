# 02. Variables and types — Homework solutions

The actual `.lua` solution files are in
`exercises/02/homework/solutions/`. The walkthroughs below explain how
to think about each problem.

## Problem 1 — Player vitals

**Problem.** Declare four local variables of the right types and print
each with a label.

**How to think about it.** Four declarations, four print lines.
Decide on values first, then translate. Pick a string for `name`,
whole numbers for `level` and `hit_points`, and `true` or `false` for
`alive`. The labels are written as plain strings inside `print` and
the variable is joined to the label with `..` or passed as a second
argument.

**Worked solution.**

```lua
local name = "Anton"
local level = 7
local hit_points = 95
local alive = true

print("Name: " .. name)
print("Level: " .. level)
print("Hit points: " .. hit_points)
print("Alive: " .. tostring(alive))
```

Note the last line uses `tostring(alive)`. Lua refuses to glue a
boolean directly onto a string with `..`. `tostring` turns the boolean
into the string `"true"` or `"false"`. The alternative is to use the
comma form, which prints booleans without complaint:

```lua
print("Alive:", alive)
```

**Common mistakes.**

- Writing `print("Level: " .. level)` *without* `local` on the
  declaration line. The print still works; the bug is silent. The
  `level` becomes a global. Stick to `local`.
- Putting quotes around `true` or `false`. That turns them into
  strings, and the `type()` test in the next problem then reports
  `string`.

## Problem 2 — Type checker

**Problem.** Print `type()` of five values.

**How to think about it.** Five `print` calls, each wrapping the call
to `type()`. The argument to `type()` can be a literal value (no
variable needed).

**Worked solution.**

```lua
print(type("world"))
print(type(42))
print(type(3.14))
print(type(false))
print(type(nil))
```

The output is:

    string
    number
    number
    boolean
    nil

**Common mistakes.**

- Wrapping the call in quotes: `print("type(42)")`. That prints the
  literal text `type(42)`. Without quotes, Lua actually runs the
  function and prints its result.

## Problem 3 — Rename and reassign

**Problem.** Rename three poorly named variables, print, reassign,
print again.

**How to think about it.** This problem is about reading code. The
values in the starter file hint at what each variable represents. If
`a = "Sword of Light"`, then `a` is really an item name. Rename it to
`item_name`. Then change its value mid-program with another assignment
(no `local`) and print.

**Worked solution.** Given a starter like:

```lua
local a = "Sword of Light"
local b = 12
local c = true
```

A reasonable rewrite:

```lua
local item_name = "Sword of Light"
local item_level = 12
local is_equipped = true

print("Before:", item_name, item_level, is_equipped)

item_name = "Shield of Ages"
item_level = 5
is_equipped = false

print("After: ", item_name, item_level, is_equipped)
```

**Common mistakes.**

- Adding `local` to the reassignment lines. That creates new variables
  that shadow the originals inside the same scope, which is almost
  never what is meant.
- Naming a variable after a reserved word like `end` or `function`.
  Lua refuses to let you. The error message points right at the name.

## Challenge — The nil mystery

**Problem.** Declare a variable with no value, observe it is `nil`,
then give it a value and observe it is no longer `nil`.

**How to think about it.** `local x` (no `=`) is a valid declaration.
The variable exists, but its value is `nil`. Print `type(x)`. Then
`x = "something"` and print `type(x)` again.

**Worked solution.**

```lua
--[[
  nil is Lua's word for "there is no value here at all".
  It is not the same as 0 or "" or false. It is the absence
  of a value. A variable that has been declared but never
  assigned holds nil.
]]

local treasure
print("Before assignment:", type(treasure))   -- nil

treasure = "Gold Coin"
print("After assignment: ", type(treasure))   -- string
```

**Common mistakes.**

- Assigning `nil` explicitly with `local treasure = nil`. That also
  works, but it is more typing than necessary. A declaration without
  `=` is already `nil`.
- Thinking `nil` is the same as `false`. They are different types.
  You will meet a related but separate idea — "truthy and falsy" — in
  Chapter 06 on `if`.

## Done?

The next chapter — **Strings** — goes deeper into the type you have
been using most. After that come numbers, then input from the keyboard,
and then the Part 2 mini-project.
