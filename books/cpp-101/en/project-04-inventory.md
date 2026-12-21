# Part 5 mini-project: Inventory

Build the stock list of a small shop, as a program with a struct, a
class and several files.

## What to build

    Commands: add NAME QUANTITY PRICE, remove NAME QUANTITY, list, quit
    > add rice 20 14000
    > add eggs 30 2500
    > add rice 5 14500
    > remove eggs 12
    > remove eggs 50
    Cannot remove 50 x eggs.
    > list
    Item           Qty     Price       Value
    eggs            18      2500       45000
    rice            25     14500      362500
    Total                             407500
    > quit

Requirements:

- Adding an item that exists raises its quantity and sets the new price.
- Removing more than there is gives a message and changes nothing. An
  item with quantity 0 disappears.
- The list is sorted by name and shows the value of each item and the
  total.
- The class `Inventory` never reads input or prints. Only `main.cpp`
  does.

## Files

Both `starter/` and `finished/` in `projects/04-inventory/` have the
same four files:

| File | Holds |
|---|---|
| `item.h` | the struct `Item` |
| `inventory.h` | the class `Inventory` |
| `inventory.cpp` | its function bodies |
| `main.cpp` | the commands |

In the starter, `item.h` and `inventory.h` are complete. Read them
first. They describe what you have to build.

    $ cd projects/04-inventory/starter
    $ g++ -std=c++20 -Wall -Wextra -pedantic -o inventory main.cpp inventory.cpp
    $ ./inventory

## Why the class does not print

`Inventory::add` returns `false` when something is wrong. It does not
say so itself. That keeps the rules of the shop apart from the way you
talk to the user. The same class could later be used by a program with
windows and buttons, or by an automatic test.

## Hints

- Find an item with a projection:

    ```cpp
    auto item = std::ranges::find(items_, name, &Item::name);
    ```

    The result is an iterator. If it is `items_.end()`, there is no such
    item. Otherwise `item->quantity` reaches a member. The arrow is
    short for `(*item).quantity`.
- `items_.erase(item)` removes the element the iterator points at.
- Write and test `add` and `list` first, then `remove`.

## Ideas to extend it

- A command `low N` that shows items with fewer than N pieces.
- Replace the vector with a `std::map<std::string, Item>`. Only
  `inventory.h` and `inventory.cpp` should have to change much. What
  about `items()`?

Next is [Chapter 21, Pointers and lifetime](21-pointers.html).
