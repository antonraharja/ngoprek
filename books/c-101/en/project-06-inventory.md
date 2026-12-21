# Part 7 mini-project: Inventory

A small shop keeps track of its stock: what it sells, how many of each,
and what it is all worth. This project builds that as a module in the
style of Chapter 35, with the Part 7 tools inside: structs that own
heap memory, an `enum` with a table of names, a growable array of
structs sorted with `qsort`, and an opaque type with a documented
interface. A command loop in `main.c` uses the module only through its
header.

## What to build

A program that keeps an inventory of items. Each item has:

- a **name**, unique in the inventory, of any length;
- a **category**: `food`, `drink`, `household` or `stationery`;
- a **quantity**: how many units are in stock;
- a **price** per unit, in rupiah.

The **value** of an item is its quantity times its price.

The program reads one command per line, after a `> ` prompt:

| Command | Does |
|---|---|
| `add <name>` | adds a new item; asks for the category, quantity and price |
| `remove <name>` | removes an item |
| `find <name>` | shows one item |
| `list` | shows every item in a table |
| `sort name`, `sort category`, `sort value` | sorts the items: by name; by category, then name; by value, highest first, then name |
| `total` | shows the number of items and their total value |
| `help` | lists the commands |
| `quit` | stops with `Goodbye.` |

Commands and names are read in lower case, and extra spaces are
ignored, as in the Text Adventure. The end of input (Ctrl+D) also stops
the program with `Goodbye.`, even in the middle of `add`.

A session with the finished program, compiled with
`-g -fsanitize=address`:

```bash
./inventory
```

Input:

```text
help
add Rice
food
20
12000
add green tea
drink
two
24
4500
add rice
add soap bar
cleaning
household
15
6000
add notebook
stationery
40
8500
add instant noodles
food
60
3500
list
sort value
list
find green tea
remove soap bar
remove soap bar
sort category
list
total
sell rice
quit
```

Output:

    Inventory. Type help for the commands.
    > help
    Commands:
      add <name>       add a new item (asks for the details)
      remove <name>    remove an item
      find <name>      show one item
      list             show every item
      sort <order>     sort by name, category or value
      total            show the number of items and their value
      help             show this list
      quit             stop
    > add Rice
    Category (food, drink, household, stationery): food
    Quantity: 20
    Price per unit: 12000
    Added rice.
    > add green tea
    Category (food, drink, household, stationery): drink
    Quantity: two
    Enter a whole number from 0 to 1000000.
    Quantity: 24
    Price per unit: 4500
    Added green tea.
    > add rice
    There is already an item called 'rice'.
    > add soap bar
    Category (food, drink, household, stationery): cleaning
    'cleaning' is not a category.
    Category (food, drink, household, stationery): household
    Quantity: 15
    Price per unit: 6000
    Added soap bar.
    > add notebook
    Category (food, drink, household, stationery): stationery
    Quantity: 40
    Price per unit: 8500
    Added notebook.
    > add instant noodles
    Category (food, drink, household, stationery): food
    Quantity: 60
    Price per unit: 3500
    Added instant noodles.
    > list
      #  Name             Category       Qty     Price       Value
      1  rice             food            20     12000      240000
      2  green tea        drink           24      4500      108000
      3  soap bar         household       15      6000       90000
      4  notebook         stationery      40      8500      340000
      5  instant noodles  food            60      3500      210000
    > sort value
    Sorted by value.
    > list
      #  Name             Category       Qty     Price       Value
      1  notebook         stationery      40      8500      340000
      2  rice             food            20     12000      240000
      3  instant noodles  food            60      3500      210000
      4  green tea        drink           24      4500      108000
      5  soap bar         household       15      6000       90000
    > find green tea
    green tea: drink, 24 at Rp4500, value Rp108000
    > remove soap bar
    Removed soap bar.
    > remove soap bar
    No item called 'soap bar'.
    > sort category
    Sorted by category.
    > list
      #  Name             Category       Qty     Price       Value
      1  instant noodles  food            60      3500      210000
      2  rice             food            20     12000      240000
      3  green tea        drink           24      4500      108000
      4  notebook         stationery      40      8500      340000
    > total
    4 items, total value Rp898000
    > sell rice
    Unknown command 'sell'. Type help for the commands.
    > quit
    Goodbye.

The run ends without a report from AddressSanitizer: every item and
every name was freed.

## File layout

Both versions are in `projects/06-inventory/`:

    starter/
        input.c
        input.h
        inventory.c
        inventory.h
        main.c
    finished/
        input.c
        input.h
        inventory.c
        inventory.h
        main.c

- **`inventory.h` / `inventory.c`**: the inventory module. The
  categories, the item struct, the opaque `struct inventory`, and its
  functions.
- **`input.h` / `input.c`**: reading a command, a line of text and a
  number. `read_command` is the one from the Text Adventure, now with
  `char *` parameters.
- **`main.c`**: the command loop. It decides what each command does
  and prints the results, and it knows the inventory only through
  `inventory.h`.

In your `~/c-work` folder, compile and run the starter with:

    gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o inventory projects/06-inventory/starter/main.c projects/06-inventory/starter/inventory.c projects/06-inventory/starter/input.c
    ./inventory

The starter compiles and runs as it is. `main.c`, `input.c`,
`input.h` and `inventory.h` are finished; so are the category
functions, `inventory_new`, `inventory_free`, `inventory_find`,
`inventory_count` and `inventory_item` in `inventory.c`. The work is
four functions in `inventory.c`, each marked `TODO`:

- `inventory_add`, with two helpers you write above it: `grow` and
  `copy_string`;
- `inventory_remove`;
- `inventory_sort`, with three compare functions and a table of them;
- `inventory_total_value`.

Until they are written, `add` prints a placeholder line and then
`Not enough memory.`, because the unfinished `inventory_add` returns
`false`. To run the finished version, use the same command with
`finished` in place of `starter`.

## The interface

Start by reading `inventory.h`. It is the design of the module, and
everything else follows from it. The types:

```c
enum category {
    CATEGORY_FOOD,
    CATEGORY_DRINK,
    CATEGORY_HOUSEHOLD,
    CATEGORY_STATIONERY,
    CATEGORY_COUNT
};

enum sort_order { SORT_BY_NAME, SORT_BY_CATEGORY, SORT_BY_VALUE, SORT_ORDER_COUNT };

// One kind of item. The inventory owns every item and its name: callers
// only read items, through the const pointers the functions return.
struct item {
    char *name;
    enum category category;
    int quantity;
    int price;              // per unit, in rupiah
};

struct inventory;
```

Two different choices are made here, on purpose:

- **`struct inventory` is opaque.** It owns memory (the array and every
  name), and it has rules: the names are unique, and `count` is the
  number of items in use. Only `inventory.c` can change it.
- **`struct item` is visible.** `main.c` needs to print every member
  of an item, and a getter for each would add four functions that do
  nothing. The functions hand out `const struct item *`, so `main.c` can
  read an item but not change it, and the comment says that the
  inventory owns it.

The functions, in the order they are used:

| Function | Returns |
|---|---|
| `inventory_new(void)` | a new inventory, or `NULL` |
| `inventory_free(inv)` | nothing; accepts `NULL` |
| `inventory_add(inv, name, category, quantity, price)` | `false` for a name already there, or no memory |
| `inventory_remove(inv, name)` | `false` when there is no such item |
| `inventory_find(inv, name)` | `const struct item *`, or `NULL` |
| `inventory_count(inv)` and `inventory_item(inv, index)` | the number of items, and item number `index` |
| `inventory_sort(inv, order)` | nothing |
| `inventory_total_value(inv)` | `long long` |
| `item_value(item)` | `long long`: quantity times price |
| `category_name(category)`, `category_from_name(name, &category)` | the name of a category, and the reverse |

`inventory_count` and `inventory_item` let `main.c` walk the items
without knowing how they are stored. The module does not print
anything: `main.c` decides what a list looks like, and another program
could use the same module with a different layout.

Read the comments on `inventory_find` and `inventory_item`: the pointer
they return is valid until the next change. The items are in a growable
array, and an add may `realloc` it to another address (Chapter 30). So
`main.c` uses each pointer at once and never keeps one across a
command.

## Hints

- **`struct inventory`** is the growable list of Chapter 32 with
  `struct item` elements: `items`, `count` and `capacity`. It is
  defined in the starter already.
- **`grow`** is the `grow` of the stack module in Chapter 35, for
  `struct item`: start with 4, double, `realloc` into `bigger`, and
  `sizeof *bigger` for the size of one item.
- **`inventory_add`** checks in an order that keeps the promise
  "changes nothing on failure": first the duplicate name
  (`find_index`), then room in the array (`grow`), then the copy of the
  name (`copy_string`). Only when all three succeeded does it fill
  `inv->items[inv->count]` and add 1 to `count`. A `grow` that
  succeeded before a failed copy leaves more capacity, which no caller
  can see.
- **`inventory_remove`** frees the name of the item first, then moves
  every later item one place down, the removal loop of Chapter 23,
  with struct assignment: `inv->items[i] = inv->items[i + 1];`. This
  copies the `name` pointer, which is right here: the item moves, and
  the name goes with it. Nothing is freed twice, because the last slot
  is no longer counted.
- **The compare functions** follow Chapter 33's sorting example: each
  takes two `const void *`, turns them into `const struct item *`, and
  returns -1, 1 or 0. For the category, compare the enum values with
  `<` and `>`, so the order is the order of the enum. For the value,
  the higher value comes first. When the main key is equal, use
  `strcmp` on the names, so the order is always the same.
- **A table of compare functions**, indexed by `enum sort_order`:

  ```c
  typedef int (*compare_fn)(const void *a, const void *b);

  static const compare_fn COMPARERS[SORT_ORDER_COUNT] = {
      [SORT_BY_NAME] = compare_names,
      ...
  };
  ```

  The typedef is at the top of the starter. Then `inventory_sort` is one
  `qsort` call with `COMPARERS[order]`. Check `order` against
  `SORT_ORDER_COUNT` first, and do nothing for an empty inventory:
  its `items` may still be `NULL`.
- **`item_value`** casts the quantity to `long long` before
  multiplying. 60 000 units at Rp100 000 is 6 000 000 000, which does
  not fit in an `int`. `inventory_total_value` adds the values in a
  `long long` too.
- **The category table** in `inventory.c` uses designated initialisers,
  `[CATEGORY_FOOD] = "food"`, as in Chapter 33. `category_from_name`
  loops over the enum and compares each name with `strcmp`.

## Testing

Compile with `-g -fsanitize=address` from the start, as the command
above does. After each function you finish, test the commands that use
it, and the unusual cases:

- `add` with a name that is already there, an unknown category, and a
  quantity that is not a number;
- `remove` of the first item, the last item, the only item, and a name
  that is not there;
- `sort` and `list` on an empty inventory;
- more than four items, so that the array grows at least once;
- Ctrl+D in the middle of `add`.

A forgotten `free` in `inventory_remove` gives the right output, and a
leak report when the program ends:

```bash
./inventory
```

Input:

```text
add soap bar
household
15
6000
remove soap bar
quit
```

Output:

    Inventory. Type help for the commands.
    > add soap bar
    Category (food, drink, household, stationery): household
    Quantity: 15
    Price per unit: 6000
    Added soap bar.
    > remove soap bar
    Removed soap bar.
    > quit
    Goodbye.

    =================================================================
    ==301535==ERROR: LeakSanitizer: detected memory leaks

    Direct leak of 9 byte(s) in 1 object(s) allocated from:
        #0 0x7b5e2e92b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x5ce6d92317ca in copy_string projects/06-inventory/finished/inventory.c:50
        #2 0x5ce6d9231ce8 in inventory_add projects/06-inventory/finished/inventory.c:123
        #3 0x5ce6d9230cb4 in add projects/06-inventory/finished/main.c:94
        #4 0x5ce6d923130e in main projects/06-inventory/finished/main.c:158
        #5 0x7b5e2e42a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #6 0x7b5e2e42a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #7 0x5ce6d9230404 in _start (/home/budi/c-work/inventory+0x3404) (BuildId: 8155d0adcc4b8497f92b5ca6d41652658763536e)

    SUMMARY: AddressSanitizer: 9 byte(s) leaked in 1 allocation(s).

9 bytes is `soap bar` and its `'\0'`: the name that the removed item
owned. The report shows where the block was made (`copy_string`,
called from `inventory_add`), not where it should have been freed;
that is for you to work out.

::: note
Test with typed input, as above. When the input comes from a pipe
(`printf '...' | ./inventory`), `printf` output is kept in a buffer and
written in larger pieces, and when LeakSanitizer reports a leak it ends
the program before that buffer is written. The report is there, but
the program's own output is missing.
:::

You can also write a test program for the module, in the style of
`test_stack.c` in Chapter 35: `test_inventory.c` with one function per
behaviour, compiled with `inventory.c` instead of `main.c` and
`input.c`. It can check things that are slow to check by hand, such as
the order after each sort.

## What you cannot use yet

- Files (Chapter 36). The inventory is lost when the program ends. A
  `save` and a `load` command need `fopen` and friends.
- Command-line arguments (Chapter 37), such as the name of an
  inventory file to open.
- `strtol` (Chapter 38). `read_number` uses `sscanf`, which accepts
  `12abc` as 12.

## A stretch (optional)

- A `stock <name>` command that asks for a change in quantity
  (`-5` for five sold, `10` for ten delivered) and refuses a change
  that would make the quantity negative. It needs a new function in
  the module: write its comment and prototype in `inventory.h` first.
- A `low` command that lists the items with fewer than 10 units.
  Decide whether that belongs in the module or in `main.c`.
- Replace the growable array in `inventory.c` with a linked list
  (Chapter 34), kept in order of insertion. `main.c` and
  `inventory.h` must not change at all. Which function is hard to
  write for a list?

None of these is required to finish the project.

## Done?

When every command works as in the session above, the unusual cases
behave, and every run ends without a report from AddressSanitizer, the
project is complete. The next page is the
[Monster Battle](project-monster-battle.html) mini-project.
