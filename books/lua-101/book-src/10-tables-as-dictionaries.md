# 10. Tables as dictionaries

The same table type used for lists also supports **named** keys. When
keys are names (strings) instead of positions (numbers), the table
behaves like a dictionary — a collection of facts about one thing.

## Creating a dictionary

The literal syntax uses `key = value` inside the braces:

```lua
local player = {
    name = "Anton",
    level = 7,
    hp = 95,
    alive = true,
}
```

The trailing comma after the last pair is optional. It is good style
because it makes adding a new field a one-line diff later.

Access the values with **dot notation** or **bracket notation**:

```lua
print(player.name)        -- Anton
print(player["level"])    -- 7
```

`player.name` and `player["name"]` are identical. Use dot notation
when the key is a simple word; use brackets when the key is in a
variable or has spaces in it:

```lua
local field = "hp"
print(player[field])   -- 95   -- dot would not work here
```

## Adding and changing fields

Assigning to a key that does not exist creates it. Assigning to a
key that does exist replaces it. Assigning `nil` deletes it:

```lua
player.mana = 30         -- new field
player.hp = 100          -- replace
player.alive = nil       -- delete
```

After those three lines, `player` has `name`, `level`, `hp`, `mana`.

## Looping with `pairs`

`pairs` is the iterator for dictionaries. It yields every key and
value, in **unspecified order**:

```lua
for key, value in pairs(player) do
    print(key, value)
end
```

The output prints every field, but the order is not guaranteed to
match the order you wrote. If you need a specific order, store the
keys in a list and loop the list — or use `ipairs` with a list shape
instead.

::: warn
On a list, `pairs` does include the numeric keys, but it does not
guarantee order. For lists, always use `ipairs`. For dictionaries,
use `pairs`.
:::

## Checking if a key exists

A missing key looks up as `nil`. That gives you an easy check:

```lua
if player.email then
    print(player.email)
else
    print("No email on file.")
end
```

The `if` works because `nil` is falsy and any non-nil value is truthy.

## Nested tables

A value in a table can be another table. This is the standard way
to build structured data:

```lua
local player = {
    name = "Anton",
    position = { x = 0, y = 5, z = -3 },
    inventory = {"sword", "potion", "map"},
}

print(player.position.x)          -- 0
print(player.inventory[1])        -- sword
```

In Roblox, the in-game world is one big nested table of this shape.
`game.Workspace.Players.Anton.Character` is a chain of dot lookups
that walks the tree. The skills from this chapter apply directly.

## Lists and dictionaries together

A single table can hold both numeric and named keys at once:

```lua
local quest = {
    "Speak to the elder",
    "Collect 5 herbs",
    "Return to camp",
    name = "Healer's Errand",
    reward = 50,
}

print(quest.name)        -- Healer's Errand
print(quest[1])          -- Speak to the elder
print(#quest)            -- 3   (only the list part counts)
```

`#` only sees the list part. `ipairs` only walks the list part.
`pairs` walks everything. This sounds tangled but is actually useful
— it lets a single table represent something that has both an
ordered list of items and some side facts about that list.

## Homework

::: homework
### Problem 1 — Player record

Open `exercises/10/homework/01-player-record.lua`. Build a player
table with at least these four keys: `name` (string), `class`
(string), `level` (number), `alive` (boolean). Then use a `for ... in
pairs(...)` loop to print every key and value, one pair per line.

### Problem 2 — Inventory weights

Open `exercises/10/homework/02-inventory-weights.lua`. A table maps
item names to their weights (numbers). Compute and print the total
weight of every item in the table.

### Problem 3 — Safe lookup

Open `exercises/10/homework/03-safe-lookup.lua`. Write `local function
lookup(dict, key)` that returns the value if the key exists, or the
string `"(not found)"` if it does not. Test it with three calls — one
that hits, one that misses, and one where the key is held in a
variable.

### Challenge — Word frequency

Open `exercises/10/homework/04-word-frequency.lua`. Given a list of
words (some repeated), build a dictionary that maps each unique word
to the number of times it appeared. Print the dictionary one pair
per line.
:::

Stuck or finished? Open the
[homework solutions page](10-tables-as-dictionaries-solutions.html).
