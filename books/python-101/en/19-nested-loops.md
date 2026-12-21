# 19. Nested loops

A loop repeats a block. What if that block holds *another* loop? That is
a **nested loop**: the inner loop runs all the way through on *every*
turn of the outer one. Nested loops build grids, tables, and anything
else with rows and columns.

## A loop inside a loop

Put one `for` inside another. The inner loop finishes before the outer
one moves on:

```python
for outer in range(1, 4):
    for inner in range(1, 3):
        print(outer, inner)
```

Output:

```text
1 1
1 2
2 1
2 2
3 1
3 2
```

Follow the order. While `outer` is `1`, the inner loop runs through `1`
and `2`. Then `outer` becomes `2` and the inner loop runs again from the
start. That is `3 × 2 = 6` runs of the `print`.

::: warn
Give the two loop variables **different** names. If both are `i`, the
outer loop still runs all three turns, because `for` takes its next
number from the range, not from `i`. But after the inner loop ends, `i`
holds the inner loop's last value, so any line after the inner loop
that uses `i` gets the wrong number. `row`/`col` or `i`/`j` are common
pairs.
:::

::: try-this
Open `exercises/19/02-same-name.py`. Both loops use `i`. Run it and
look at the line printed after each inner loop. Then rename the outer
variable to `row`, print `row` on that line, and run it again.
:::

## Building a row at a time

One value per line rarely suits a grid. The usual trick: the **outer**
loop handles rows; the **inner** loop builds one string, which is
printed when the row is done. `"\t"` is the tab character from
Chapter 12; it lines the numbers up in columns.

```python
for row in range(1, 4):
    line = ""
    for col in range(1, 4):
        line = line + str(row * col) + "\t"
    print(line)
```

The result is a 3×3 multiplication grid.

Output:

```text
1	2	3	
2	4	6	
3	6	9	
```

Notice `line = ""` sits *inside* the outer loop but *outside* the
inner one. It starts empty for each row, fills up in the inner loop,
and is printed after it.

::: try-this
Open `exercises/19/01-grid.py`. Change `row * col` to `row + col` to
make an addition grid. Which number appears most often?
:::

## A triangle with a changing inner range

The inner range can depend on the outer variable. Run it from `1` to
`row` and you get a triangle:

```python
for row in range(1, 5):
    line = ""
    for star in range(1, row + 1):
        line = line + "*"
    print(line)
```

Output:

```text
*
**
***
****
```

Row 1 runs `range(1, 2)`, once; row 4 runs `range(1, 5)`, four times.
The shape comes from the numbers.

## How many times does the block run?

Multiply the counts. An outer loop of 10 around an inner loop of 10 runs
the inner block `10 × 10 = 100` times. The number grows fast: three
nested loops of 100 each run the innermost block a million times.

## Homework

Homework files are in `exercises/19/homework/`.

::: homework
### Problem 1 — Rectangle of hashes

Open `exercises/19/homework/01-rectangle.py`. With nested loops, print
a rectangle of `#` 5 wide and 3 tall:

```text
#####
#####
#####
```

Chapter 12's `"#" * 5` builds a row in one step; here, build it with
an inner loop to practice nesting.

### Problem 2 — Coordinate pairs

Open `exercises/19/homework/02-coords.py`. Print every `(x, y)` pair
for `x` and `y` from 1 to 3, one per line: `(1, 1)`, `(1, 2)`, and so
on. Nine lines.

### Problem 3 — Times table with headers

Open `exercises/19/homework/03-times-table.py`. Print the
multiplication grid from `1×1` to `5×5` with labels, a tab after each
value. The first line is a header: `x`, then the numbers 1 to 5. Every
row after it starts with its row number, then the five products:

```text
x	1	2	3	4	5	
1	1	2	3	4	5	
2	2	4	6	8	10	
3	3	6	9	12	15	
4	4	8	12	16	20	
5	5	10	15	20	25	
```

### Challenge — Right-aligned triangle

Open `exercises/19/homework/04-triangle.py`. Print a triangle of `*`
6 rows tall that leans on the right edge: row `n` has `6 - n` spaces,
then `n` stars.

```text
     *
    **
   ***
  ****
 *****
******
```

Build each row with inner loops, one for the spaces and one for the
stars, not with `*` on strings. For a stretch, then print it upside
down: 6 stars on the first row, 1 on the last, still on the right
edge.
:::

Stuck or finished? Open the
[homework solutions page](19-nested-loops-solutions.html).
