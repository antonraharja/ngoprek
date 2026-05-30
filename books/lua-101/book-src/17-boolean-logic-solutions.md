# 17. Boolean logic in depth — Homework solutions

The `.lua` solution files are in `exercises/17/homework/solutions/`.

## Problem 1 — Default colour

**Problem.** Fall back to `"blue"` when `fav` is `nil`.

**Worked solution.**

```lua
local fav = nil                  -- try a real colour here too
local colour = fav or "blue"
print("Your colour is " .. colour)
```

With `fav = nil` it prints `Your colour is blue`; with `fav = "red"` it
prints `Your colour is red`.

**Common mistakes.**

- Writing `if fav == nil then colour = "blue" else colour = fav end`.
  It works and is clear — but `fav or "blue"` is the shorter idiom worth
  knowing.

## Problem 2 — Truthy table

**Problem.** Show whether each value is truthy using `not not value`.

**How to think about it.** One `not` turns a value into the *opposite*
boolean; a second `not` flips it back, leaving a real boolean that
matches the value's truthiness.

**Worked solution.**

```lua
print(0, not not 0)         -- 0      true
print("", not not "")       --        true
print(nil, not not nil)     -- nil    false
print(false, not not false) -- false  false
print("hi", not not "hi")   -- hi     true
```

The two surprises are `0` and `""`: both are **truthy** in Lua.

## Problem 3 — Guarded division

**Problem.** Print the average only when `count` is above zero.

**Worked solution.**

```lua
local total = 90
local count = 0                  -- try a real number too

if count > 0 and total / count > 0 then
    print("Average: " .. (total / count))
else
    print("no data")
end
```

With `count = 0`, the `count > 0` test is false, so Lua short-circuits
and never runs the division — it prints `no data`. With `count = 3` it
prints `Average: 30.0`.

**Common mistakes.**

- Writing `if total / count ...` without the `count > 0` guard. When
  `count` is `0` the division runs anyway; with integer division it
  would even be an error. The guard is the point.

## Challenge — First value that exists

**Problem.** Print the first of `a`, `b`, `c` that is not `nil`.

**Worked solution.**

```lua
local a = nil
local b = nil
local c = "third"

print(a or b or c or "none")     -- third
```

`or` is checked left to right and returns the first truthy value, so the
chain lands on the first variable that holds something. If all three are
`nil`, the final `"none"` is returned.

**Common mistakes.**

- A long `if/elseif` ladder checking each for `nil`. Correct, but the
  `or` chain says the same thing in one line.

## Done?

You now know that `and`/`or` return values, short-circuit, and power the
`x or default` trick. Next is **Loops**, the other way to make a program
do something other than the same thing every time.
