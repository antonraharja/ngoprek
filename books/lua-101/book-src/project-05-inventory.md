# Part 6 mini-project: Inventory System

The fifth project applies everything from chapters 26 and 27:
methods, the colon syntax, the `.new` constructor pattern, and one
metatable per class. Two small classes — `Item` and `Inventory` —
work together to manage a bag of loot.

## What to build

Two classes that live in the same module file:

**`Item`** — represents one collectable thing.

- `Item.new(name, weight, value)` — constructor.
- Fields: `name` (string), `weight` (number), `value` (number).
- `Item:describe()` — returns a one-line summary like
  `"sword (3.5kg, 50g)"`.

**`Inventory`** — a container for items.

- `Inventory.new()` — constructor. Starts with an empty list.
- Field: `items` (a list of `Item` instances).
- `Inventory:add(item)` — append an item.
- `Inventory:remove(name)` — find and remove the first item with the
  given name. Returns the removed item or `nil` if no such item.
- `Inventory:list()` — print every item's `:describe()` on its own
  line, plus a footer with totals.
- `Inventory:totalWeight()` — return the sum of weights.
- `Inventory:totalValue()` — return the sum of values.

The `main.lua` file:

1. Creates a few items.
2. Creates an inventory, adds the items to it.
3. Lists the inventory.
4. Removes one item by name.
5. Lists again.
6. Prints the total weight and value as a final summary.

A sample run:

    Inventory (3 items):
      - sword (3.5kg, 50g)
      - shield (5.0kg, 30g)
      - potion (0.2kg, 5g)
      Totals: 8.70kg, 85g

    (removed sword)

    Inventory (2 items):
      - shield (5.0kg, 30g)
      - potion (0.2kg, 5g)
      Totals: 5.20kg, 35g

## File layout

The project uses two files. As with Part 5, `cd` into the project
folder before running:

    cd projects/05-inventory/starter
    lua main.lua

Files (in both `starter/` and `finished/`):

- `inventory.lua` — defines `Item` and `Inventory`. Returns a table
  with both classes:

      local M = {}
      M.Item = Item
      M.Inventory = Inventory
      return M

- `main.lua` — `require("inventory")`s the module, pulls the two
  classes out, and runs the scenario.

## Hints

- Both classes follow the same `__index` pattern from chapter 27.
  Two class tables, two metatables, two `.new` constructors.
- `Inventory:remove(name)` walks `self.items` with `ipairs` looking
  for an item whose `name` matches. Use `table.remove(self.items, i)`
  to drop it.
- `Inventory:list` is the right place to use `string.format` for
  the totals line: `"Totals: %.2fkg, %dg"`.

## What is fair game

Anything from Parts 2-6: variables, control flow, functions,
modules, tables, methods, metatables. Nothing more is needed.

## Done?

When the scenario above runs cleanly from `main.lua`, the project
is complete. Move on to
[Chapter 31 — From Lua to Luau](31-from-lua-to-luau.html). That
chapter is the bridge to Roblox Studio.
