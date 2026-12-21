# 24. Working with lists — Homework solutions

The `.py` solution files are in `exercises/24/homework/solutions/`.

## Problem 1 — Shopping line

**Problem.** Keep the items not yet bought, sort them, and print them
on one comma-separated line.

**How to think about it.** Three steps, in order. First filter: a
comprehension with the condition `item not in bought` keeps only what
is still needed. Then sort that new list. Then `join` it with `", "`.
The items are already strings, so `join` can take the list directly.

**Worked solution.**

```python
to_buy = ["milk", "eggs", "bread", "apples", "rice"]
bought = ["eggs", "rice"]

still_needed = [item for item in to_buy if item not in bought]
still_needed.sort()
print(", ".join(still_needed))
```

Output:

```text
apples, bread, milk
```

**Common mistakes.**

- Removing the bought items from `to_buy` inside a `for` loop over
  `to_buy`. With two bought items next to each other, the loop skips
  one (see "Removing items while looping").
- Calling `join` the wrong way round: `still_needed.join(", ")`. The
  separator is the string you call `.join` on, and the list goes in the
  parentheses.

## Problem 2 — High to low

**Problem.** Print the numbers from highest to lowest, then the
original list, unchanged.

**How to think about it.** The original must keep its order, so use
`sorted`, which gives a new list, with `reverse=True`. `join` needs
strings, so turn each number into a string with a comprehension
first.

**Worked solution.**

```python
nums = [30, 12, 7, 24]

high_to_low = sorted(nums, reverse=True)
print(" ".join([str(n) for n in high_to_low]))
print(nums)
```

Output:

```text
30 24 12 7
[30, 12, 7, 24]
```

**Common mistakes.**

- Using `nums.sort(reverse=True)`. The numbers print in the right
  order, but `nums` is changed, so the second line is wrong.
- Writing `" ".join(high_to_low)` with the numbers. `join` stops with
  `TypeError: sequence item 0: expected str instance, int found`.
- Writing `high_to_low = nums.sort(reverse=True)`. `.sort()` returns
  `None`, so `high_to_low` is `None`.

## Problem 3 — Leaderboard

**Problem.** Sort names alphabetically with capitals not first, and
print a numbered list.

**How to think about it.** A plain sort gives
`['Ada', 'Dan', 'ben', 'cara']`, because capitals come before
lower-case letters. Sorting by the lower-case form of each name,
`key=str.lower`, compares `"ben"` with `"dan"` instead of `"Dan"`.
`enumerate(players, 1)` numbers the result.

**Worked solution.**

```python
players = ["ben", "Dan", "Ada", "cara"]
players.sort(key=str.lower)

for number, name in enumerate(players, 1):
    print(f"{number}. {name}")
```

Output:

```text
1. Ada
2. ben
3. cara
4. Dan
```

**Common mistakes.**

- Writing `key=str.lower()`. The parentheses call the method at once,
  with no string to work on, and Python stops with a `TypeError`. Give
  the function without parentheses, and `sort` calls it on each name.
- Turning every name into lower case first, with
  `[name.lower() for name in players]`. The order is right, but the
  names lose their own spelling: `Ada` prints as `ada`.

## Challenge — Top three

**Problem.** Drop the negative scores, sort high to low, and print the
top three.

**How to think about it.** Do not remove the negative scores from
`scores` inside a loop; build a new list that keeps the scores that
are `0` or more. Sort that list with `reverse=True`. The top three are
then the first three items, which is the slice `[:3]` (Chapter 22a).
Turn them into strings and join them.

**Worked solution.**

```python
scores = [30, -5, 12, 45, 7, -1, 24, 50]

valid = [s for s in scores if s >= 0]
valid.sort(reverse=True)

top = valid[:3]
print(" ".join([str(s) for s in top]))
```

Output:

```text
50 45 30
```

**Common mistakes.**

- Sorting without `reverse=True` and taking `[:3]`. That gives the
  three lowest scores. Either sort high to low, or take the last three
  with `[-3:]` and reverse them.
- Filtering with `s > 0`. The problem says only negative scores are
  errors, so a score of `0` must stay.
- Sorting and slicing without filtering. Here the result looks right,
  but with fewer than three valid scores a negative score would end up
  in the top three.

## Done?

You can now sort lists, build new lists from old ones, filter them,
and remove items safely. The last chapter of Part 5,
[Chapter 25 — Modules and import](25-modules-and-import.html), shows
how to split a program across files.
