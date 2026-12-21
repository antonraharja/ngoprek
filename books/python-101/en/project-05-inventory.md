# Part 6 mini-project: Inventory

This project uses chapters 26 to 30: classes, `__init__`, methods, a
list of objects inside another object, and, as an optional last step,
inheritance. `Item` and `Inventory` manage a bag of loot.

## What to build

Two classes in one module file:

**`Item`**: one thing you can carry.

- `Item(name, weight, value)`: stores the three attributes.
- Attributes: `name` (string), `weight` (number, in kg), `value` (number,
  in gold).
- `describe()`: returns a one-line summary such as
  `"sword (3.5kg, 50 gold)"`.

**`Inventory`**: a container of items.

- `Inventory()`: starts with an empty list.
- Attribute: `items` (a list of `Item` objects).
- `add(item)`: adds an item to the list.
- `remove(name)`: removes the first item with that name and returns it,
  or returns `None` if no item matches.
- `show()`: prints each item's `describe()` on its own line, then a
  totals line.
- `total_weight()`: returns the sum of the weights.
- `total_value()`: returns the sum of the values.

`main.py`:

1. Creates a few items.
2. Creates an inventory and adds them.
3. Shows the inventory.
4. Removes one item by name.
5. Shows it again.

When it works, `main.py` prints:

Output:

```text
Inventory (3 items):
  - sword (3.5kg, 50 gold)
  - shield (5.0kg, 30 gold)
  - potion (0.2kg, 5 gold)
  Totals: 8.70kg, 85 gold

(removed sword)

Inventory (2 items):
  - shield (5.0kg, 30 gold)
  - potion (0.2kg, 5 gold)
  Totals: 5.20kg, 35 gold
```

## Files

Both versions are in `projects/05-inventory/`, each with two files:

- `inventory.py`: defines the `Item` and `Inventory` classes. In
  `starter/` every method body is a `# TODO:` comment and `pass`.
- `main.py`: imports both classes with
  `from inventory import Item, Inventory` and runs the five steps above.
  It is already complete in `starter/`.

Run the starter from your working folder:

```bash
python projects/05-inventory/starter/main.py
```

Python finds `inventory.py` because it sits in the same folder as
`main.py` (Chapter 25).

Before you fill in anything, the starter prints only two empty lines.
That is expected: `show()` does nothing yet, and `remove()` returns
`None`, so `(removed sword)` is not printed. As you fill in the methods,
the output grows into the one above.

Build in this order, running `main.py` after each step. Steps 1 to 3
change nothing on screen, because only `show` prints. For those steps,
add a temporary line at the end of `main.py` to check your work, and
delete it when `show` works:

1. `Item.__init__` and `Item.describe`. Temporary line:
   `print(sword.describe())`, which prints `sword (3.5kg, 50 gold)`.
2. `Inventory.__init__` and `Inventory.add`. Temporary line:
   `print(len(bag.items))`, which prints `3`.
3. `total_weight` and `total_value`. Temporary line:
   `print(bag.total_weight(), bag.total_value())`, which prints `8.7 85`.
4. `show`.
5. `remove`.

## Hints

- Both classes use `__init__` to set their attributes on `self`. Create
  the list in `Inventory.__init__`, not in the class body (Chapter 27).
- `Item.describe` returns the string instead of printing it, so
  `Inventory.show` decides how each line is displayed:
  `print("  - " + item.describe())`.
- `{self.weight:.1f}` shows one decimal place (Chapter 12).
- The totals line:
  `f"  Totals: {self.total_weight():.2f}kg, {self.total_value()} gold"`.
- `Inventory.remove(name)` loops with `for i, item in enumerate(self.items):`.
  When `item.name == name`, `return self.items.pop(i)` removes it and
  returns it in one step. The `return` ends the loop right away, so the
  list is not changed while the loop goes on (Chapter 28). After the
  loop, `return None`.
- The method is called `show`, not `list`: `list` is the name of a
  built-in (Chapter 30).

## Optional: a Weapon item

Add a child class of `Item` in `inventory.py` (Chapter 29):

```python
class Weapon(Item):
    def __init__(self, name, weight, value, damage):
        super().__init__(name, weight, value)
        self.damage = damage

    def describe(self):
        return super().describe() + f", {self.damage} damage"
```

In `main.py`, import it with `from inventory import Item, Weapon, Inventory`
and make the sword a weapon: `sword = Weapon("sword", 3.5, 50, 8)`. Nothing
in `Inventory` changes, because a weapon is still an item. The first lines
of the output become:

Output:

```text
Inventory (3 items):
  - sword (3.5kg, 50 gold), 8 damage
  - shield (5.0kg, 30 gold)
  - potion (0.2kg, 5 gold)
  Totals: 8.70kg, 85 gold
```

## What is fair game

Anything from Parts 2 to 6: variables, control flow, functions,
modules, lists, dictionaries, classes, methods and inheritance.

## Done?

When the scenario runs cleanly from `main.py`, you are done. Next:
[Mini-project: Monster Battle](project-05a-monster-battle.html).
