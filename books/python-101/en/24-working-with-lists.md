# 24. Working with lists

Chapter 22 covered making a list and changing it one item at a time.
This chapter covers jobs that work on a whole list: putting it in
order, building a new list from an old one, keeping only some items,
and removing items safely while a loop goes through the list. Games
need all of these: a sorted high-score table, a list of the enemies
still alive, the coins not yet collected.

## Sorting: `.sort()` and `sorted()`

There are two ways to sort. `sorted(lst)` gives a **new** sorted list
and leaves the original alone. `lst.sort()` sorts the list itself and
gives nothing back:

```python
numbers = [30, 12, 7, 24]

ordered = sorted(numbers)
print(ordered)
print(numbers)

numbers.sort()
print(numbers)
```

Output:

```text
[7, 12, 24, 30]
[30, 12, 7, 24]
[7, 12, 24, 30]
```

Use `sorted` when you still need the original order, and `.sort()`
when you do not. Do not write `numbers = numbers.sort()`: `.sort()`
returns `None`, so the list would be lost.

Text sorts in alphabetical order, with one surprise. Every capital
letter comes before every lower-case letter, so `"Cherry"` sorts
before `"apple"`:

```python
names = ["banana", "Cherry", "apple"]
print(sorted(names))
```

Output:

```text
['Cherry', 'apple', 'banana']
```

On a dictionary, `sorted` gives its keys in order:
`sorted({"hp": 1, "attack": 2})` gives `['attack', 'hp']`.

### `reverse=` and `key=`

Both `sorted` and `.sort()` take two keyword arguments (Chapter 21).

`reverse=True` sorts from high to low:

```python
numbers = [7, 12, 24, 30]
numbers.sort(reverse=True)
print(numbers)
```

Output:

```text
[30, 24, 12, 7]
```

`key=` says what to sort *by*. You give it a function. Python calls
that function once on every item and sorts the items by the results.
With `key=len`, words are sorted by their length:

```python
words = ["banana", "fig", "apple", "kiwi"]
print(sorted(words, key=len))
```

Output:

```text
['fig', 'kiwi', 'apple', 'banana']
```

Write `len` without parentheses. `len` is the function itself, which
`sorted` will call for you; `len()` would be a call made right now,
with nothing to measure, and stops with a `TypeError`.

To sort text without the capital-letter surprise, sort by the
lower-case form of each item. `str.lower` is the `.lower()` method of
Chapter 12, named as a function:

```python
names = ["banana", "Cherry", "apple"]
print(sorted(names, key=str.lower))
```

Output:

```text
['apple', 'banana', 'Cherry']
```

The items keep their own spelling; only the order changes.

::: try-this
Open `exercises/24/01-sort.py` and run it. Change the line
`print(sorted(words, key=len))` so it sorts `words` by length, longest
first, by adding `reverse=True`. The new line of output is
`['banana', 'apple', 'kiwi', 'fig']`.
:::

## Building a new list: comprehensions

Often you need a new list made from every item of another list: every
score doubled, every number turned into text. The loop way:

```python
nums = [1, 2, 3, 4, 5]
doubled = []
for x in nums:
    doubled.append(x * 2)
print(doubled)
```

A **list comprehension** writes the same thing in one line:

```python
doubled = [x * 2 for x in nums]
print(doubled)
```

Both versions print the same list.

Output:

```text
[2, 4, 6, 8, 10]
```

Read it from the middle: "for each `x` in `nums`, put `x * 2` in the
new list". The square brackets say that the result is a list. The
loop version is just as correct; use the one you find easier to read.

A comprehension is the short way to turn numbers into strings before
`join` (Chapter 22a), which only accepts strings:

```python
scores = [7, 12, 24, 30]
texts = [str(n) for n in scores]
print(texts)
print(" ".join(texts))
```

Output:

```text
['7', '12', '24', '30']
7 12 24 30
```

## Keeping only some items: filtering

Add `if` and a condition at the end of a comprehension, and only the
items that pass the test go into the new list:

```python
nums = [1, 2, 3, 4, 5]
evens = [x for x in nums if x % 2 == 0]
print(evens)
```

Output:

```text
[2, 4]
```

The loop version has the `if` inside the loop:

```python
evens = []
for x in nums:
    if x % 2 == 0:
        evens.append(x)
```

::: try-this
Open `exercises/24/02-comprehension.py` and run it. Add a
comprehension that gives the square of every number in `nums`, and
another that keeps only the scores above 10.
:::

## Removing items while looping

A game keeps a list of enemies and removes the ones whose HP is 0.
The first idea is to remove them inside the loop:

```python
hp = [30, 0, 0, 15]
for value in hp:
    if value == 0:
        hp.remove(value)
print(hp)
```

Output:

```text
[30, 0, 15]
```

One `0` is left. The loop goes through the list by position. When it
removes the `0` at position 1, the second `0` moves into position 1,
and the loop goes on to position 2, which is now `15`. The second `0`
is never looked at. Python gives no error; the result is just wrong.

The safe way is to leave the old list alone and build a new list of
the items to **keep**:

```python
hp = [30, 0, 0, 15]
alive = []
for value in hp:
    if value > 0:
        alive.append(value)
hp = alive
print(hp)
```

Output:

```text
[30, 15]
```

With a comprehension it is one line:

```python
hp = [value for value in hp if value > 0]
```

The same goes for a loop over a dictionary: build a new dictionary or
a list of the keys to remove, and change the dictionary after the
loop.

::: try-this
Open `exercises/24/03-remove-dead.py` and run it. Change the first
list to `[0, 0, 0, 0]` and predict what the wrong way leaves before you
run it again.
:::

## Joining two lists: `.extend()`

`a.extend(b)` adds every item of `b` to the end of `a`. Compare it
with `.append`, which adds its argument as one item, even when that
argument is a list:

```python
bag = ["torch", "rope"]
chest = ["coin", "map"]

bag.extend(chest)
print(bag)

other_bag = ["torch", "rope"]
other_bag.append(chest)
print(other_bag)
```

Output:

```text
['torch', 'rope', 'coin', 'map']
['torch', 'rope', ['coin', 'map']]
```

`other_bag` now has three items, and the third is a whole list. `a + b`
gives a new list with the items of both and changes neither.

## Copying: `.copy()`

As Chapter 22a showed, `backup = bag` gives a second name for the same
list. `.copy()` gives a separate list with the same items:

```python
backup = bag.copy()
bag.remove("map")
print(bag)
print(backup)
```

Output:

```text
['torch', 'rope', 'coin']
['torch', 'rope', 'coin', 'map']
```

The copy is a new list, but the items in it are the same values. A
list of dictionaries copied with `.copy()` still shares each
dictionary: changing `backup[0]["score"]` also changes the original's
first dictionary.

::: try-this
Open `exercises/24/04-extend-copy.py` and run it. Change
`backup = bag.copy()` to `backup = bag` and run it again. Which line of
the output changes, and why?
:::

## Homework

::: homework
### Problem 1 — Shopping line

Open `exercises/24/homework/01-shopping-line.py`. The starter has a
list of items to buy and a list of items already bought. Build a new
list of the items not yet bought, sort it alphabetically, and print it
on one line separated by commas.

### Problem 2 — High to low

Open `exercises/24/homework/02-high-to-low.py`. Print the numbers
sorted from highest to lowest on one line, separated by spaces. Then
print the original list on its own line: it must still be in its
first order.

### Problem 3 — Leaderboard

Open `exercises/24/homework/03-leaderboard.py`. The player names are
typed in a mix of capital and lower-case first letters. Print them in
alphabetical order as a numbered list (`1. Ada`, `2. ben`, ...), with
every name in its own spelling and capitals not sorted first.

### Challenge — Top three

Open `exercises/24/homework/04-top-three.py`. The list of scores has
some negative numbers, which are errors. Build a new list without
them, sort it from highest to lowest, and print only the top three on
one line separated by spaces.
:::

Stuck or finished? Open the
[homework solutions page](24-working-with-lists-solutions.html).
