# 20. Tables as dictionaries — Homework solutions

The `.lua` solution files are in `exercises/20/homework/solutions/`.

## Problem 1 — Player record

**Problem.** Build a player table; print each field with `pairs`.

**How to think about it.** A literal with the four required keys, a
`for k, v in pairs(...)` loop, one print line per pair.

**Worked solution.**

```lua
local player = {
    name = "Keiko",
    class = "Mage",
    level = 7,
    alive = true,
}

for key, value in pairs(player) do
    print(key, value)
end
```

The order of the printed lines depends on Lua's internal hashing and
will not always match the order you wrote.

**Common mistakes.**

- Wrapping the keys in quotes inside the literal: `{"name" = "Keiko"}`.
  Inside `{}`, named keys are written *without* quotes. With brackets
  the form is different: `{["name"] = "Keiko"}`. The bracketless form
  is the usual one.

## Problem 2 — Inventory weights

**Problem.** Sum the values in a dictionary.

**How to think about it.** This time `pairs` is needed because keys
are strings, not numbers. A running total like in chapter 19.

**Worked solution.**

```lua
local inventory = {
    sword = 3.5,
    shield = 5.0,
    potion = 0.2,
    map = 0.1,
    coins = 0.05,
}

local total = 0
for _, weight in pairs(inventory) do
    total = total + weight
end

print(string.format("Total weight: %.2f", total))
```

The `_` ignores the key (the item name) because the sum only needs
the values.

**Common mistakes.**

- Using `ipairs`. `ipairs` only walks numeric keys `1, 2, 3, ...`.
  For a dictionary it walks nothing.

## Problem 3 — Safe lookup

**Problem.** `lookup(dict, key)` returns the value or `"(not found)"`.

**How to think about it.** Look up `dict[key]`. If it is not `nil`,
return it. Otherwise return the placeholder string.

**Worked solution.**

```lua
local function lookup(dict, key)
    local value = dict[key]
    if value == nil then
        return "(not found)"
    end
    return value
end

local player = { name = "Keiko", level = 7 }

print(lookup(player, "name"))     -- Keiko
print(lookup(player, "email"))    -- (not found)

local key = "level"
print(lookup(player, key))         -- 7
```

The function works for any kind of key — strings (`"name"`), keys
held in a variable (`key`), or even numbers if the dict has numeric
keys.

**Common mistakes.**

- Using `if dict[key] then ... else ... end` and forgetting that
  `false` is falsy. A dict that stores `someKey = false` would be
  reported as "not found" by that shape, which is wrong. The explicit
  `value == nil` check avoids the trap.

## Challenge — Word frequency

**Problem.** Count occurrences of each word in a list.

**How to think about it.** Walk the list once. For each word, look
it up in a `counts` table. If it is not there yet, treat the count as
0. Add 1. Store it back.

The Lua idiom for *zero or current value* is `(counts[word] or 0)`.
`or` returns the left side if it is truthy, otherwise the right
side. So when `counts[word]` is `nil`, you get `0`.

**Worked solution.**

```lua
local words = {"apple", "banana", "apple", "cherry", "apple", "banana"}

local counts = {}
for _, word in ipairs(words) do
    counts[word] = (counts[word] or 0) + 1
end

for word, count in pairs(counts) do
    print(word, count)
end
```

Output (order may vary):

    apple    3
    banana   2
    cherry   1

**Common mistakes.**

- Writing `counts[word] = counts[word] + 1` without the `or 0`. The
  first time a word is seen, `counts[word]` is `nil`. `nil + 1` is an
  error.

## Done?

Next, **The table library** gives you ready-made tools for sorting and
joining lists, and the last chapter of Part 5 splits code across files
using **modules**. After that, the Part 5 mini-project — a Text
Adventure — uses tables, functions, and modules to put together a tiny game
world.
