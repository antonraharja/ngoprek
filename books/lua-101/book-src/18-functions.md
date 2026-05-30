# 18. Functions

You have been calling functions since Chapter 7 — `print`, `io.read`,
`tonumber`, `math.random`, `string.format`. This chapter shows how to
write your own. Defining a function lets you give a name to a piece of
work and use it from many places without copying code.

## Defining and calling

The simplest function definition:

```lua
local function greet()
    print("Hello!")
end

greet()   -- prints Hello!
greet()   -- prints Hello! again
```

Read it as: *define a local function named `greet` that takes no
arguments and runs the body when called*. The `end` keyword marks the
end of the body. To call the function, write its name with `()` after.

`local` in front of `function` is the same `local` you have been using
for variables. It keeps the function private to the file. Skip
`local` and the function becomes global — same advice as before,
always use `local`.

## Parameters

A function can take inputs by listing **parameters** inside the
parentheses:

```lua
local function greet(name)
    print("Hello, " .. name .. "!")
end

greet("Keiko")    -- Hello, Keiko!
greet("Roblox")   -- Hello, Roblox!
```

`name` is just a variable that exists for the duration of one call.
The caller supplies the value (the **argument**) in the corresponding
position. More than one parameter:

```lua
local function add(a, b)
    print(a .. " + " .. b .. " = " .. (a + b))
end

add(3, 4)   -- 3 + 4 = 7
```

Missing arguments become `nil`. Extra arguments are silently ignored.

```lua
greet()           -- name is nil; tries to concatenate nil and errors
add(1, 2, 3, 4)   -- works, 3 and 4 are ignored
```

## `return` — handing a value back

A function that produces a *value* (instead of printing) uses
`return`:

```lua
local function square(n)
    return n * n
end

local result = square(5)
print(result)              -- 25
print(square(7))           -- 49
print(square(3) + 1)       -- 10
```

After `return`, the function ends immediately. The value goes back to
whoever called the function. A function with no `return` returns
`nil` by default.

::: try-this
Open `exercises/18/01-square.lua`. Add a function `cube(n)` that
returns `n * n * n` and call it with `cube(3)`.
:::

## Multiple return values

Lua functions can return more than one value at once:

```lua
local function divmod(a, b)
    return a // b, a % b
end

local q, r = divmod(17, 5)
print(q, r)   -- 3  2
```

This is one of Lua's nicest features. You meet it again in chapter 19
with `table.unpack`, and you have already met it as `a, b = b, a` in
chapter 11 — the swap trick is multi-assignment receiving multiple
values, the same idea from the receiving side.

If a multi-return function is used in a context where only one value
is expected (like inside a `..` or as an argument to another
function), only the first value is used. The rest are quietly
discarded.

## Early `return` for guard checks

`return` ends the function immediately, which is useful for handling
the easy cases first:

```lua
local function absolute(n)
    if n >= 0 then
        return n
    end
    return -n
end

print(absolute(5))    -- 5
print(absolute(-7))   -- 7
```

The `if` does not need an `else`. If the first branch matches, the
function exits there and the line after the `if` never runs. This is
called a **guard** or **early return**.

## Scope: where variables live

A `local` variable lives inside the block where it was declared. For a
function, that means the function body. Once the function returns,
the variables defined inside it are gone:

```lua
local function counter_step()
    local count = 0
    count = count + 1
    return count
end

print(counter_step())   -- 1
print(counter_step())   -- 1   (not 2)
print(counter_step())   -- 1
```

Every call gets a fresh `count`. To keep a value across calls, you
need a variable defined *outside* the function, in the enclosing scope:

```lua
local count = 0

local function step()
    count = count + 1
    return count
end

print(step())   -- 1
print(step())   -- 2
print(step())   -- 3
```

This works because the inner function can see (and change) the
`count` declared above it. You will use this pattern a lot.

## Homework

::: homework
### Problem 1 — Greet

Open `exercises/18/homework/01-greet.lua`. Write a `local function`
called `greet(name)` that prints `Hello, <name>!`. Call it three times
with three different names.

### Problem 2 — is_even

Open `exercises/18/homework/02-is-even.lua`. Write `is_even(n)` that
**returns** (not prints) `true` or `false` depending on whether `n`
is even. Call it with a few values inside `print` so the booleans
appear in the terminal.

### Problem 3 — Clamp

Open `exercises/18/homework/03-clamp.lua`. Write `clamp(x, lo, hi)`
that returns `lo` if `x` is below `lo`, `hi` if `x` is above `hi`,
and `x` otherwise. Test it with at least three calls covering all
three cases.

### Challenge — Swap

Open `exercises/18/homework/04-swap.lua`. Write `swap(a, b)` that
returns the same two values with their positions exchanged. Then
declare two variables, call `swap` on them, capture the two returned
values into the *same* variable names, and print before and after.
This uses both multi-return and multi-assignment from chapter 11.
:::

Stuck or finished? Open the
[homework solutions page](18-functions-solutions.html).
