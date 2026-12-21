# 22. Lists

So far each variable has held one value. A game needs to keep many
values together: the items in a bag, the enemies on the screen, the
high scores. A **list** holds any number of values in one variable,
in order.

## Creating a list

Write the values in square brackets, with commas between them:

```python
fruits = ["apple", "banana", "cherry"]
print(fruits)
print(len(fruits))
```

Output:

```text
['apple', 'banana', 'cherry']
3
```

Each value in a list is an **item**. `len` gives the number of items,
as it gives the number of characters of a string (Chapter 12). A list
can hold numbers, strings, `True` and `False`, or a mix.

`[]` is an **empty list**, a list with no items yet. `len([])` is `0`.
Games often start with an empty list and fill it while the program
runs:

```python
inventory = []
```

## Positions

Every item has a position, its **index**, counted from `0`, as with
the characters of a string in Chapter 14:

```python
fruits = ["apple", "banana", "cherry"]
print(fruits[0])
print(fruits[1])
print(fruits[2])
print(fruits[-1])
```

Output:

```text
apple
banana
cherry
cherry
```

| Position | `0` | `1` | `2` |
|---|---|---|---|
| Item | `"apple"` | `"banana"` | `"cherry"` |
| From the end | `-3` | `-2` | `-1` |

A list with three items has positions `0`, `1` and `2`. The last
position is always `len(fruits) - 1`, and `fruits[-1]` is a short way
to write the last item.

Reading a position that does not exist stops the program.
`exercises/22/04-index-error.py` reads `fruits[3]`:

```python
fruits = ["apple", "banana", "cherry"]
print(fruits[3])
```

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/22/04-index-error.py", line 9, in <module>
    print(fruits[3])
          ~~~~~~^^^
IndexError: list index out of range
```

On Windows the path starts with `C:\Workspace\Python\` instead, with
`\` between folders. `index out of range` means the position is past
the end of the list (or before the start, for a negative position).

::: try-this
Run `exercises/22/04-index-error.py` and read the error. Change `3` to
the position of the last item and run it again. Then try `-4`.
:::

## Changing an item

Assign to a position to replace the item there:

```python
fruits = ["apple", "banana", "cherry"]
fruits[1] = "blueberry"
print(fruits)
```

Output:

```text
['apple', 'blueberry', 'cherry']
```

The list keeps its length; only the item at position `1` changes. This
is the difference from a string or a tuple (Chapter 21a): a list can
be changed after it is made.

## Looping over a list

A `for` loop runs its body once for each item, in order. The loop
variable holds the current item:

```python
fruits = ["apple", "blueberry", "cherry"]
for fruit in fruits:
    print(fruit)
```

Output:

```text
apple
blueberry
cherry
```

When you also need the position, use `enumerate`. Each round it gives
a pair, the position and the item, which the loop unpacks into two
variables (unpacking is in Chapter 21a). A second argument sets the
first number; `1` gives numbering for people:

```python
for number, fruit in enumerate(fruits, 1):
    print(f"{number}. {fruit}")
```

Output:

```text
1. apple
2. blueberry
3. cherry
```

Without the `1`, counting starts at `0`.

::: try-this
Open `exercises/22/01-list-loop.py` and run it. Add a fourth fruit to
the first line and run it again. The length and both loops change
without any other edit.
:::

## Adding items

`.append(value)` adds an item at the end:

```python
fruits = ["apple", "banana"]
fruits.append("cherry")
print(fruits)
```

Output:

```text
['apple', 'banana', 'cherry']
```

`.insert(position, value)` puts an item at a position and moves the
items from there one place to the right:

```python
fruits.insert(0, "apricot")
print(fruits)
```

Output:

```text
['apricot', 'apple', 'banana', 'cherry']
```

`append` and `insert` are **methods**: functions that belong to a value
and are called with a dot after it, like `.upper()` on a string in
Chapter 12. A list method changes the list itself.

## Removing items

There are four ways to remove an item. Pick by what you know: the
position, or the value.

| Code | Removes | Gives back |
|---|---|---|
| `fruits.pop()` | the last item | the removed item |
| `fruits.pop(i)` | the item at position `i` | the removed item |
| `fruits.remove(value)` | the first item equal to `value` | nothing |
| `del fruits[i]` | the item at position `i` | nothing |

```python
fruits = ["apricot", "apple", "banana", "cherry", "date"]

last = fruits.pop()
print("Popped:", last)
print(fruits)

fruits.pop(0)
fruits.remove("banana")
print(fruits)

del fruits[0]
print(fruits)
```

Output:

```text
Popped: date
['apricot', 'apple', 'banana', 'cherry']
['apple', 'cherry']
['cherry']
```

After a removal, the items after it move one place to the left, so
their positions change. `.remove` with a value that is not in the list
stops the program with `ValueError: list.remove(x): x not in list`,
and `pop` or `del` with a position that does not exist gives an
`IndexError`.

## Checking with `in`

`value in fruits` is `True` if the list has an item equal to `value`.
`not in` is the opposite. This is the same `in` as for strings in
Chapter 14, and it is case-sensitive too:

```python
fruits = ["apple", "cherry"]
print("cherry" in fruits)
print("Cherry" in fruits)
print("banana" not in fruits)
```

Output:

```text
True
False
True
```

Check with `in` before `.remove`, and the `ValueError` cannot happen:

```python
if "banana" in fruits:
    fruits.remove("banana")
```

::: try-this
Open `exercises/22/02-insert-remove.py` and run it. Before each
`print`, predict what the list will look like. Then add a line that
removes `"grape"` and read the error. Put an `if ... in` check around
it so the program runs to the end.
:::

Chapter 22a continues with totals, slices, joining a list into text,
and what happens when two names point at the same list.

## Homework

::: homework
### Problem 1 — Favorite games

Open `exercises/22/homework/01-favorite-games.py`. Create a list of
five game names. With a `for` loop over `enumerate(games, 1)`, print
each as `1. Minecraft`, `2. Roblox`, and so on.

### Problem 2 — Insert and remove

Open `exercises/22/homework/03-insert-remove.py`. The starter has a
short list. Print the list at the start and after each step:

1. Append a new item.
2. Insert another item at position 0.
3. Remove the last item with `.pop()`.
4. Remove the item at position 1.
5. Remove `"cherry"` by its value.

### Challenge — Guest list

Open `exercises/22/homework/05-guest-list.py`. The starter has a list
of names that asked to come to a party, with some names repeated, and
a list of names that are not invited. Start with an empty list
`guests`. Loop over the requests and append each name to `guests`
only if it is not already in `guests` and not in the not-invited
list. Print `guests`. Then one guest cancels: remove `"Budi"` with
`.remove`, and print the list and its length.
:::

Stuck or finished? Open the
[homework solutions page](22-lists-solutions.html).
