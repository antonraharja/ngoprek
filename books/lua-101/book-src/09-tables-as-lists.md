# 09. Tables as lists

A **table** is Lua's one and only built-in data structure. With a few
small differences in how you use it, the same table can hold a list
of values, a dictionary of key-value pairs, or even both. This
chapter covers the *list* shape. The next chapter covers the
*dictionary* shape.

## Creating a list

A list is a table with values stored under the keys `1`, `2`, `3`,
and so on. The easiest way to make one is with curly braces:

```lua
local fruits = {"apple", "banana", "cherry"}
print(fruits[1])   -- apple
print(fruits[2])   -- banana
print(fruits[3])   -- cherry
```

Two surprises if you have seen other languages:

- **Indexing starts at 1**, not 0. The first item is at `[1]`. Roblox
  scripts follow the same convention.
- The square brackets `[...]` are used to look up a value. The number
  inside is the index.

The variable on the left, `fruits`, holds a reference to the table.
The values inside the braces become the items at positions 1, 2, 3.

## Length with `#`

The same `#` you used for strings works on lists. It returns the
number of items:

```lua
local fruits = {"apple", "banana", "cherry"}
print(#fruits)   -- 3
print(fruits[#fruits])   -- cherry  (the last one)
```

`fruits[#fruits]` reads the value at the position equal to the
length, which is the last position. This is a common pattern.

## Looping over a list

There are two natural ways to walk through a list.

### Numeric `for`

If you only need the items, a numeric `for` from `1` to `#t` works:

```lua
for i = 1, #fruits do
    print(i, fruits[i])
end
```

Output:

    1   apple
    2   banana
    3   cherry

### `ipairs`

`ipairs` is a built-in iterator that yields both the index and the
value, in order, starting at `1`:

```lua
for index, value in ipairs(fruits) do
    print(index, value)
end
```

Same output. `ipairs` is the more idiomatic choice for lists because
it makes the *intent* (iterating a list in order) obvious to a
reader.

::: try-this
Open `exercises/09/01-list-loop.lua`. Add a fourth fruit to the list
and re-run. Both `#fruits` and the loop should adjust automatically.
:::

## Adding and removing items

To append to a list, two options:

```lua
local fruits = {"apple", "banana"}

table.insert(fruits, "cherry")    -- appends to the end
fruits[#fruits + 1] = "date"      -- also appends; manual version

print(fruits[3])   -- cherry
print(fruits[4])   -- date
```

`table.insert(t, pos, value)` inserts at a specific position and
shifts later items right:

```lua
table.insert(fruits, 1, "apricot")  -- new first item
print(fruits[1])   -- apricot
print(fruits[2])   -- apple  (shifted from 1 to 2)
```

`table.remove(t, pos)` removes the value at `pos` and shifts later
items left. With no `pos`, it removes the last item:

```lua
table.remove(fruits, 1)   -- drops "apricot"
table.remove(fruits)      -- drops the new last item
```

::: warn
Setting a slot to `nil` (`fruits[2] = nil`) does **not** shift later
items. It leaves a hole in the list. After that, `#fruits` and
`ipairs` may stop counting at the hole. Use `table.remove` to drop a
value from a list cleanly.
:::

## Tables are passed by reference

Tables behave differently from numbers and strings in one important
way. Assigning a table to another variable does **not** make a copy:

```lua
local a = {1, 2, 3}
local b = a       -- b refers to the SAME table
b[1] = 99
print(a[1])       -- 99   (the change shows through a too)
```

Both `a` and `b` are names for one table. To make a real copy, you
have to loop and build a new table — there is no built-in
`table.copy`. You will not need to copy tables often.

## Homework

::: homework
### Problem 1 — Favourite games

Open `exercises/09/homework/01-favourite-games.lua`. Create a list of
five game names. Use a `for ... in ipairs(...) do` loop to print
each one in the shape `1. Roblox`, `2. Minecraft`, and so on.

### Problem 2 — Sum the list

Open `exercises/09/homework/02-sum-list.lua`. A list of numbers is
declared at the top. Compute and print the sum.

### Problem 3 — Insert and remove

Open `exercises/09/homework/03-insert-remove.lua`. The starter has a
short list. Do four things, with a `print` of the full list after
each step:

1. Append a new item.
2. Insert another item at position 1.
3. Remove the last item.
4. Remove the item at position 2.

### Challenge — Reverse a list

Open `exercises/09/homework/04-reverse.lua`. Define a `local function
reverse(list)` that returns a *new* list with the items in reverse
order. The original list must not be modified. Test it on a list of
strings and print both before and after.
:::

Stuck or finished? Open the
[homework solutions page](09-tables-as-lists-solutions.html).
