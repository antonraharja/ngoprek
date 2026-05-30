# 21. Functions — Homework solutions

The `.lua` solution files are in `exercises/21/homework/solutions/`.

## Problem 1 — Greet

**Problem.** A function `greet(name)` that prints a greeting; call it
three times.

**How to think about it.** One parameter, one `print` line in the
body. The caller passes a string each time.

**Worked solution.**

```lua
local function greet(name)
    print("Hello, " .. name .. "!")
end

greet("Keiko")
greet("Roblox")
greet("World")
```

**Common mistakes.**

- Forgetting `local`. Without it, `greet` becomes a global. The
  function still works, but the habit is wrong.
- Putting `end` in the wrong place. Each `function` needs a matching
  `end`. Indent the body to make it visible.

## Problem 2 — is_even

**Problem.** Return `true` or `false` based on `n % 2 == 0`. No
printing inside the function.

**How to think about it.** The condition `n % 2 == 0` is itself a
boolean — true or false. `return` it directly. The caller then prints
the result.

**Worked solution.**

```lua
local function is_even(n)
    return n % 2 == 0
end

print(is_even(4))   -- true
print(is_even(7))   -- false
print(is_even(0))   -- true
print(is_even(-2))  -- true
```

The line `return n % 2 == 0` is the whole body. Lua evaluates the
expression first (`n % 2`, then `... == 0`) and returns the resulting
boolean.

**Common mistakes.**

- Writing the function as:

      if n % 2 == 0 then
          return true
      else
          return false
      end

  It works, but it is four lines of code that say the same thing as
  the one line above. The expression `n % 2 == 0` is already a
  boolean.

## Problem 3 — Clamp

**Problem.** `clamp(x, lo, hi)` returns `x` bounded by `lo` and `hi`.

**How to think about it.** Two guard checks at the top handle the
out-of-range cases. If neither applies, return `x` unchanged.

**Worked solution.**

```lua
local function clamp(x, lo, hi)
    if x < lo then
        return lo
    end
    if x > hi then
        return hi
    end
    return x
end

print(clamp(5, 0, 10))    -- 5
print(clamp(-3, 0, 10))   -- 0
print(clamp(99, 0, 10))   -- 10
```

The two `if` blocks are independent, which is fine because each one
returns. After the first one fires, the function exits. If neither
fires, the final `return x` runs.

**Common mistakes.**

- Forgetting that `clamp(99, 0, 10)` should be `10`, not `99`. Read
  the spec: *bounded by* means the output is forced to be inside the
  range.

## Challenge — Swap

**Problem.** A function that takes two values and returns them
swapped, plus a calling pattern that uses multi-assignment.

**How to think about it.** The function body is one line: `return b, a`.
The caller uses `x, y = swap(x, y)` to receive both values at once.

**Worked solution.**

```lua
local function swap(a, b)
    return b, a
end

local x = 1
local y = 2

print("Before: x=" .. x .. " y=" .. y)
x, y = swap(x, y)
print("After:  x=" .. x .. " y=" .. y)
```

Output:

    Before: x=1 y=2
    After:  x=2 y=1

This is exactly the same as the `a, b = b, a` trick from chapter 11,
just wrapped in a function. The function adds nothing in raw power,
but it gives the operation a *name*, which makes calling code
clearer.

**Common mistakes.**

- Writing `x, y = swap(x, y), 0` or some other tail. Multiple returns
  in the middle of a list are clipped to one value — only the first
  return ends up in `x`, the literal `0` ends up in `y`, and the
  second return is lost. To use both returns, the call has to be the
  last expression in the assignment.

## Done?

The next two chapters cover **tables**, the data structure that
powers everything from lists to Roblox object trees. After that:
**modules** for splitting code across files, and the Part 5
mini-project — a small text adventure.
