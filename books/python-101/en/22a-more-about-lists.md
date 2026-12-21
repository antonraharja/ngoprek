# 22a. More about lists

This page continues Chapter 22. It covers totals, slices, joining a
list into one string, and what happens when two names point at the
same list.

## Totals: `len`, `min`, `max`, `sum`

Chapter 13 used `min(a, b)` and `max(a, b)` on two numbers. Both also
take a whole list, and `sum` adds up every number in a list:

```python
scores = [12, 7, 24, 9, 30]

print("Scores: ", len(scores))
print("Lowest: ", min(scores))
print("Highest:", max(scores))
print("Total:  ", sum(scores))
print("Average:", sum(scores) / len(scores))
```

Output:

```text
Scores:  5
Lowest:  7
Highest: 30
Total:   82
Average: 16.4
```

`sum` only works on numbers. `min` and `max` also work on a list of
strings, where they compare in alphabetical order. On an empty list,
`min` and `max` stop with a `ValueError`, and `sum([])` is `0`.

These do in one call what the loop patterns of Chapter 20 do by hand.
Writing the loop yourself is still worth knowing: it is how you find
something these functions do not cover, such as the longest name.

::: try-this
Open `exercises/22/05-min-max-sum.py` and run it. Add two more scores
to the list and run it again. Then add a line that prints how far the
highest score is above the lowest.
:::

## Slices

A slice takes a piece of a list, in the same way as a slice of a
string in Chapter 14. `letters[start:stop]` starts at index `start`
and stops before index `stop`:

```python
letters = ["a", "b", "c", "d", "e"]

print(letters[1:3])
print(letters[:2])
print(letters[2:])
print(letters[-2:])
```

Output:

```text
['b', 'c']
['a', 'b']
['c', 'd', 'e']
['d', 'e']
```

A slice is a new list. The list you sliced is not changed.

Two slices are used often:

- `letters[:]` leaves out both start and stop, so it is the whole
  list: a new list with the same items. This is one way to copy a
  list (see below).
- `letters[::-1]` is the whole list backwards. A slice can take a
  third number, the **step**, as `range` does in Chapter 18. A step of
  `-1` walks from the end to the start.

```python
print(letters[::-1])
```

Output:

```text
['e', 'd', 'c', 'b', 'a']
```

## Joining a list into one string

`.join` is a string method that glues the items of a list into one
string. You call it on the text that goes *between* the items:

```python
letters = ["a", "b", "c", "d", "e"]

print(", ".join(letters))
print(" - ".join(letters))
print("".join(letters))
```

Output:

```text
a, b, c, d, e
a - b - c - d - e
abcde
```

Every item must be a string. `", ".join([7, 12])` stops with
`TypeError: sequence item 0: expected str instance, int found`.
Chapter 24 shows a short way to turn a list of numbers into a list of
strings first.

`.join` is the opposite of `.split` from Chapter 14: `split` cuts a
string into a list, `join` glues a list into a string.

::: try-this
Open `exercises/22/06-slice-join.py` and run it. Add a slice that
gives `['b', 'c', 'd']`, and change the last line so the letters are
joined with `+` between them.
:::

## Two names, one list

Assigning a list to another variable does not copy it. Both names then
point at the **same** list:

```python
a = [1, 2, 3]
b = a
b[0] = 99
print(a)
```

Output:

```text
[99, 2, 3]
```

The change made through `b` shows in `a`, because there is only one
list. Two names for one value are called **aliases**. With numbers and
strings you never notice, because they cannot be changed in place; a
list can.

To get a second, separate list, copy it with `.copy()` or with the
slice `a[:]`:

```python
c = a.copy()
c[0] = 0
print(a)
print(c)
```

Output:

```text
[99, 2, 3]
[0, 2, 3]
```

The same happens when you pass a list to a function. The parameter is
another name for the caller's list, so a function that changes the
list changes the caller's list:

```python
def add_bonus(scores):
    scores.append(100)

my_scores = [10, 20]
add_bonus(my_scores)
print(my_scores)
```

Output:

```text
[10, 20, 100]
```

This is often what you want: a function `pick_up(inventory, item)` that
appends to the player's inventory. When a function should leave the
list alone, build a new list inside it and return that, or work on a
copy.

::: try-this
Open `exercises/22/03-reference.py` and run it. Change `b = a` to
`b = a[:]` and run it again: what does the first `print` show now?
Then write a function `clear_last(lst)` that calls `lst.pop()`, call
it on `my_scores`, and print `my_scores`.
:::

## Homework

::: homework
### Problem 1 — Sum the list

Open `exercises/22/homework/02-sum-list.py`. Add up the numbers in
`scores` with a `for` loop and a running total, and print
`Total: <sum>`. Then print `sum(scores)`, `min(scores)` and
`max(scores)` to check your loop.

### Problem 2 — Slices

Open `exercises/22/homework/06-slices.py`. Using slices of the
`levels` list, print the first three levels, the last two, every level
except the first and the last, and all levels in reverse order. Then
print all levels on one line, joined with `" > "`.

### Challenge — Reverse a list

Open `exercises/22/homework/04-reverse.py`. Define a function
`reverse(lst)` that returns a *new* list with the items in reverse
order, built with a loop (not with `[::-1]`). The original list must
not change. Print the original, the reversed list, and the original
again. Finish by printing your original list sliced with `[::-1]` to
check your answer.
:::

Stuck or finished? Open the
[homework solutions page](22a-more-about-lists-solutions.html).
After that, continue with [Chapter 23 — Dictionaries](23-dictionaries.html).
