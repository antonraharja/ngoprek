# 22a. More about lists — Homework solutions

The `.py` solution files are in `exercises/22/homework/solutions/`.

## Problem 1 — Sum the list

**Problem.** Add up a list with a loop, then check the result with
`sum`, and print the lowest and highest values.

**How to think about it.** This is the running-total pattern from
Chapter 20: a variable that starts at `0` before the loop, and grows by
one item in each round. After the loop it holds the total. `sum` does
the same in one call, so the two numbers must agree.

**Worked solution.**

```python
scores = [12, 7, 24, 9, 30]

total = 0
for value in scores:
    total = total + value

print(f"Total: {total}")
print(f"Check: {sum(scores)}")
print(f"Lowest: {min(scores)}")
print(f"Highest: {max(scores)}")
```

Output:

```text
Total: 82
Check: 82
Lowest: 7
Highest: 30
```

**Common mistakes.**

- Forgetting `total = 0` before the loop. `total = total + value` then
  stops with a `NameError`, because `total` does not exist yet.
- Putting `total = 0` inside the loop. The total is reset in every
  round, and the program prints only the last score, `30`.
- Putting the `print` inside the loop. It then prints a running total
  after every item instead of one total at the end.

## Problem 2 — Slices

**Problem.** Print four slices of a list and join it into one line.

**How to think about it.** Write the indexes under the items first:
`Meadow` is 0 and `Sky` is 5, or -1 from the end. Then each slice is a
start and a stop, where the stop is not included. "Except the first and
the last" starts at 1 and stops before -1.

**Worked solution.**

```python
levels = ["Meadow", "Forest", "Cave", "Lava", "Castle", "Sky"]

print(levels[:3])
print(levels[-2:])
print(levels[1:-1])
print(levels[::-1])
print(" > ".join(levels))
```

Output:

```text
['Meadow', 'Forest', 'Cave']
['Castle', 'Sky']
['Forest', 'Cave', 'Lava', 'Castle']
['Sky', 'Castle', 'Lava', 'Cave', 'Forest', 'Meadow']
Meadow > Forest > Cave > Lava > Castle > Sky
```

**Common mistakes.**

- Writing `levels[0:2]` for the first three. The stop is not included,
  so this gives two items. The length of a slice is `stop - start`.
- Writing `levels.join(" > ")`. `join` is called on the separator
  string, with the list in the parentheses.

## Challenge — Reverse a list

**Problem.** `reverse(lst)` returns a new reversed list, built with a
loop, and leaves the original unchanged.

**How to think about it.** Start an empty list `result` inside the
function. Walk through `lst` from the first item to the last, and put
each item at the *front* of `result` with `insert(0, item)`. The first
item ends up last, and the last item ends up first. Because `result`
is a new list, `lst` is only read, never changed.

**Worked solution.**

```python
def reverse(lst):
    result = []
    for item in lst:
        result.insert(0, item)
    return result

fruits = ["apple", "banana", "cherry"]
print("Original:", fruits)

backwards = reverse(fruits)
print("Reversed:", backwards)
print("Original:", fruits)
print("Check:   ", fruits[::-1])
```

Output:

```text
Original: ['apple', 'banana', 'cherry']
Reversed: ['cherry', 'banana', 'apple']
Original: ['apple', 'banana', 'cherry']
Check:    ['cherry', 'banana', 'apple']
```

Another way is to loop over the positions from the last to the first,
`for i in range(len(lst) - 1, -1, -1):`, and `append(lst[i])`. The
stop `-1` is not included, so the last position used is `0`.

**Common mistakes.**

- Changing `lst` itself, for example with `lst.pop()` in a loop. The
  parameter is another name for the caller's list (see "Two names, one
  list"), so
  the caller's `fruits` is emptied.
- Writing `result = lst` and then changing `result`. That is an alias,
  not a new list, so the original changes too.

## Done?

Continue with [Chapter 23 — Dictionaries](23-dictionaries.html).
