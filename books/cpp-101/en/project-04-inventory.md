# Part 5 mini-project: Inventory

Build the stock list of a small shop, as a program with a struct, a
class and several files.

## What to build

Input:

```text
add rice 20 14000
add eggs 30 2500
add rice 5 14500
remove eggs 12
remove eggs 50
list
quit
```

Output:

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

Follow the session above line by line before you start. After the
second `add rice`, there are 25 pieces of rice at the new price of
14500, so its value is 25 × 14500 = 362500. The eggs went from 30 to
18. The second `remove eggs` asked for 50 and was refused, so the 18
stayed. The total is the sum of the two values.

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

```cpp
// All the items of the shop. Names are unique.
#pragma once

#include "item.h"

#include <string>
#include <vector>

class Inventory {
public:
    // Adds pieces. A new name creates an item; a known one gets the
    // new price. False if the quantity or the price is not valid.
    bool add(const std::string& name, int quantity, long long price);

    // Takes pieces out; an item that reaches 0 is erased. False for an
    // unknown name, a quantity of 0 or less, or more than there is.
    bool remove(const std::string& name, int quantity);

    long long total_value() const;
    const std::vector<Item>& items() const { return items_; }

private:
    std::vector<Item> items_;
};
```

The comments above each function are the contract: what it does and
when it returns `false`. Your job in `inventory.cpp` is to make the
bodies keep that contract. `main.cpp` will rely on it.

The starter compiles and runs, but it knows only `quit`:

Input:

```text
add rice 20 14000
quit
```

Output:

    Commands: add NAME QUANTITY PRICE, remove NAME QUANTITY, list, quit
    > add rice 20 14000
    Unknown command: add
    > Unknown command: rice
    > Unknown command: 20
    > Unknown command: 14000
    > quit
    0 items

`add` is unknown, and so are `rice`, `20` and `14000`: the loop reads
one word at a time, and each one ends up as a command. Stage 1 handles
`add` and its three values; stage 6 makes an unknown command skip the
rest of its line.

## Design choices

Some decisions are already made in the two headers. Each has a
reason.

- **A struct for `Item`, a class for `Inventory`.** Any combination of
  a name, a quantity and a price is a valid item on its own. The rules
  ("names are unique", "no quantity of 0") are about the whole
  collection, so the class that holds the collection protects them.
- **The price is a `long long`, in whole rupiah.** No decimals, so no
  rounding errors. `long long` because the total value of a shop can
  pass 2147483647, the largest `int`.
- **`items()` returns a `const` reference to the vector.** `main.cpp`
  can read every item for the list, without a copy, but cannot change
  one. Every change goes through `add` and `remove`, which check it.
- **`add` and `remove` return `bool`.** The class reports whether it
  worked. `main.cpp` decides what to tell the user. Two different
  messages for two different mistakes are easy to add later, in one
  place.

## Why the class does not print

`Inventory::add` returns `false` when something is wrong. It does not
say so itself. That keeps the rules of the shop apart from the way you
talk to the user. The same class could later be used by a program with
windows and buttons, or by an automatic test.

There is a practical side too. A class that prints is hard to check:
you would have to read the screen. A class that returns `true` or
`false` can be checked by a few lines of code. Chapter 29 shows how to
write such checks as tests.

## Build it in stages

Compile and run after every stage. A small step that works is worth
more than a large one that might.

**Stage 1: `add` for new names.** In `inventory.cpp`, make `add` refuse
a quantity of 0 or less and a negative price. For a name that is not in
the vector yet, add a new `Item`. In `main.cpp`, handle the command
`add`: read the name, the quantity and the price with `std::cin`, and
call `inventory.add`. Test with two different items. The message at the
end of the starter, `2 items`, shows that it worked before you have a
`list`.

**Stage 2: `list`.** Print a header and one line per item, with
`std::format` and fixed widths, as in the session above. Print the
value of each line as quantity × price. Leave the total at 0 for now.
Test that the columns line up with a 12-letter name and a large price.
A width is a minimum, not a limit: a longer name is printed in full and
pushes the rest of its line to the right. Once
`list` works, delete the line at the end of `main.cpp` that prints the
number of items; the finished program does not print it.

**Stage 3: `add` for known names and the order.** If the name exists,
raise its quantity and set the new price. Keep the vector sorted by
name: sort it after adding a new item, with a projection as in Chapter
17. Test with the first three lines of the session at the top. The
rice must appear once, with 25 pieces.

**Stage 4: `total_value`.** A loop over the items, adding up
quantity × price. Print it in the last line of `list`. Check it with
the numbers from the session.

**Stage 5: `remove`.** Find the item. Refuse an unknown name, a
quantity of 0 or less, and more than there is. Otherwise reduce the
quantity, and erase the item when it reaches 0. In `main.cpp`, print a
message when `remove` returns `false`. Test four cases: an unknown name,
too many, part of the stock, and all of it.

**Stage 6: wrong input.** Type `add rice lots 100`. Reading the
quantity fails, and `std::cin` stays in its fail state (Chapter 8)
until it is cleared. Clear it and skip the rest of the line with
`clear` and `ignore`, as in Chapter 10, and print how the command is
used. Do the same for an unknown command, so that its other
words are not read as commands.

This is how the finished program answers the cases of stages 5 and 6:

Input:

```text
add salt 0 1000
add rice lots 100
remove tea 1
add tea 2 9000
remove tea 2
sell tea
list
quit
```

Output:

    Commands: add NAME QUANTITY PRICE, remove NAME QUANTITY, list, quit
    > add salt 0 1000
    The quantity must be above 0 and the price not below 0.
    > add rice lots 100
    Usage: add NAME QUANTITY PRICE
    > remove tea 1
    Cannot remove 1 x tea.
    > add tea 2 9000
    > remove tea 2
    > sell tea
    Unknown command: sell
    > list
    Item           Qty     Price       Value
    Total                                  0
    > quit

- `add salt 0 1000` is refused by the class. `main.cpp` explains why.
- `add rice lots 100` cannot be read at all. That is a problem of the
  input, not of the shop, so `main.cpp` handles it without calling the
  class.
- `remove tea 2` removes all the tea, so the item disappears and the
  list is empty again.
- `sell tea` is unknown. The rest of the line, `tea`, is skipped, so it
  is not taken as the next command.

## Hints

- Find an item with a projection:

    ```cpp
    auto item = std::ranges::find(items_, name, &Item::name);
    ```

    The result is an iterator. If it is `items_.end()`, there is no such
    item. Otherwise `item->quantity` reaches a member. The arrow is
    short for `(*item).quantity`, with the `*` on an iterator from
    Chapter 16. Chapter 21 uses `->` again, with pointers.
- `items_.erase(item)` removes the element the iterator points at.
- Write and test `add` and `list` first, then `remove`.
- Check the input to `remove` before you use the iterator. With an
  unknown name, `item` is `items_.end()`, and `item->quantity` would read
  past the end of the vector.
- `push_back` in `add` may move all the elements to new memory. An
  iterator from before it is then invalid, and using it is undefined
  behaviour. Sorting keeps iterators valid, but moves the items, so an
  old iterator may point at a different item. Finish all work with the
  iterator before you change the vector, or find the item again.
- `std::cin >> name >> quantity >> price` is `false` when any of the
  three fails. Use it as the condition of an `if`, as in Chapter 10.

## Testing checklist

Before you call it finished, try each of these and compare with the
requirements:

| Input | Expected |
|---|---|
| `add rice 20 14000`, then `add rice 5 14500` | one rice line, 25 pieces, price 14500 |
| `add salt 0 1000` | refused, nothing added |
| `add salt 3 -5` | refused, nothing added |
| `remove eggs 50` with 18 eggs | refused, still 18 |
| `remove eggs 18` with 18 eggs | eggs disappear from the list |
| `remove tea 1` with no tea | refused |
| `add rice lots 100` | usage message, the program keeps working |
| names added as `tea`, `eggs`, `rice` | listed as eggs, rice, tea |

## Ideas to extend it

- A command `low N` that shows items with fewer than N pieces.
- Replace the vector with a `std::map<std::string, Item>`. Only
  `inventory.h` and `inventory.cpp` should have to change much. What
  about `items()`?
- A command `price NAME PRICE` that changes only the price. Should it
  be a new member function, or can `add` with a quantity of 0 do it?
  Look at what `add` promises in its comment before you decide.

Next is [Chapter 21, Pointers and lifetime](21-pointers.html).
