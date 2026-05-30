# 19. Nested loops

A loop repeats a block of code. What if that block contains *another*
loop? Then you have a **nested loop**, and the inner one runs all the
way through on *every* turn of the outer one. Nested loops are how you
build grids, tables, and anything with rows and columns.

## A loop inside a loop

Put one `for` inside another. The inner loop finishes completely before
the outer loop moves on:

```lua
for outer = 1, 3 do
    for inner = 1, 2 do
        print(outer, inner)
    end
end
```

Output:

    1   1
    1   2
    2   1
    2   2
    3   1
    3   2

Read the order carefully. `outer` is `1`, and the inner loop runs fully
(`1`, `2`). Then `outer` becomes `2`, and the inner loop runs fully
again. The inner loop runs `3 × 2 = 6` times in total.

::: warn
Use **different** names for the two loop variables. If both were `i`,
the inner loop would overwrite the outer one's counter and the outer
loop would misbehave. `row`/`col` or `i`/`j` are common pairs.
:::

## Building a row at a time

Printing one value per line is rarely what you want for a grid. The
usual trick: the **outer** loop handles rows, and inside it you build a
single string with the **inner** loop, then print the finished row once:

```lua
for row = 1, 3 do
    local line = ""
    for col = 1, 3 do
        line = line .. (row * col) .. "\t"
    end
    print(line)
end
```

Output (a 3×3 multiplication grid):

    1   2   3
    2   4   6
    3   6   9

Notice `local line = ""` sits *inside* the outer loop but *outside* the
inner loop. It is reset to empty at the start of each row, filled by the
inner loop, and printed once the row is complete.

::: try-this
Open `exercises/19/01-grid.lua`. It prints a 3×3 grid. Change the two
loop ranges to print a 5×5 grid instead, without touching anything
else.
:::

## A triangle with a changing inner range

The inner loop's range can depend on the outer variable. Letting the
inner loop run `1` to `row` makes a triangle:

```lua
for row = 1, 4 do
    local line = ""
    for star = 1, row do
        line = line .. "*"
    end
    print(line)
end
```

Output:

    *
    **
    ***
    ****

On row 1 the inner loop runs once; on row 4 it runs four times. The
shape falls right out of the maths.

## How many times does the body run?

For nested loops, multiply the counts. An outer loop of 10 around an
inner loop of 10 runs the inner body `10 × 10 = 100` times. This grows
fast: three loops of 100 each is a million runs. Nested loops are
powerful, but keep an eye on how big the numbers get.

## Homework

Homework files are in `exercises/19/homework/`.

::: homework
### Problem 1 — Rectangle of hashes

Open `exercises/19/homework/01-rectangle.lua`. Using nested loops, print
a rectangle of `#` characters that is 5 wide and 3 tall:

    #####
    #####
    #####

### Problem 2 — Coordinate pairs

Open `exercises/19/homework/02-coords.lua`. Print every `(x, y)` pair
for `x` from 1 to 3 and `y` from 1 to 3, one pair per line, like
`(1, 1)`, `(1, 2)`, and so on. Nine lines in total.

### Problem 3 — Times table

Open `exercises/19/homework/03-times-table.lua`. Print the full
multiplication grid from `1×1` to `5×5`: five rows, each with five
numbers separated by tabs.

### Challenge — Right triangle

Open `exercises/19/homework/04-triangle.lua`. Print a right-angled
triangle of `*` that is 6 rows tall, where row `n` has `n` stars. Then,
for a stretch, print it upside down (6 stars on the first row, 1 on the
last).
:::

Stuck or finished? Open the
[homework solutions page](19-nested-loops-solutions.html).
