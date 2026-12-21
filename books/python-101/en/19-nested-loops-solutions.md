# 19. Nested loops — Homework solutions

The `.py` solution files are in `exercises/19/homework/solutions/`.

## Problem 1 — Rectangle of hashes

**Problem.** A 5-wide, 3-tall block of `#`.

**How to think about it.** Outer loop = rows (3). Inner loop = columns
(5): build a row of five `#`, then print it.

**Worked solution.**

```python
for row in range(1, 4):
    line = ""
    for col in range(1, 6):
        line = line + "#"
    print(line)
```

Output:

```text
#####
#####
#####
```

**Common mistakes.**

- Putting `line = ""` before the outer loop. The string then never
  starts over, so the rows come out 5, 10 and 15 characters long.
- Mixing up the two ranges. `range(1, 6)` outside and `range(1, 4)`
  inside gives a rectangle 3 wide and 5 tall.

## Problem 2 — Coordinate pairs

**Problem.** Print every `(x, y)` for x and y from 1 to 3.

**How to think about it.** The outer loop picks `x`; for each `x`, the
inner loop goes through every `y`. An f-string (Chapter 11) puts the
two numbers between the brackets.

**Worked solution.**

```python
for x in range(1, 4):
    for y in range(1, 4):
        print(f"({x}, {y})")
```

Output:

```text
(1, 1)
(1, 2)
(1, 3)
(2, 1)
(2, 2)
(2, 3)
(3, 1)
(3, 2)
(3, 3)
```

**Common mistakes.**

- Reusing `x` for both loops. The f-string then prints the inner value
  twice, as in `(1, 1)`, `(2, 2)`, `(3, 3)`, ... Each loop needs its own
  variable.

## Problem 3 — Times table

**Problem.** A 5×5 multiplication grid.

**How to think about it.** This is the 3×3 grid from the chapter with
both ranges going to 5. `range(1, 6)` stops before 6, so it gives 1 to
5.

**Worked solution.**

```python
for row in range(1, 6):
    line = ""
    for col in range(1, 6):
        line = line + str(row * col) + "\t"
    print(line)
```

Output:

```text
1	2	3	4	5	
2	4	6	8	10	
3	6	9	12	15	
4	8	12	16	20	
5	10	15	20	25	
```

**Common mistakes.**

- Leaving out `str()`. `line + row * col` tries to join a string and a
  number, and Python stops with
  `TypeError: can only concatenate str (not "int") to str`.
- Writing `range(1, 5)`, which stops at 4 and gives a 4×4 grid.

## Challenge — Right triangle

**Problem.** A 6-row triangle where row `n` has `n` stars, then upside
down.

**How to think about it.** The inner loop runs `row` times, so the
number of stars follows the row number. To turn the triangle upside
down, make the outer loop count down instead of up (a negative step,
Chapter 18).

**Worked solution.**

```python
# growing
for row in range(1, 7):
    line = ""
    for star in range(1, row + 1):
        line = line + "*"
    print(line)

# shrinking
for row in range(6, 0, -1):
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
*****
******
******
*****
****
***
**
*
```

The two parts differ only in the outer loop's direction: `range(1, 7)`
up, `range(6, 0, -1)` down. The inner loop is the same.

**Common mistakes.**

- Using a fixed inner range `range(1, 7)` instead of `range(1, row + 1)`.
  A fixed inner range gives a rectangle; the triangle comes from tying
  the inner count to the current row.
- Writing `range(6, 0)` without the `-1`. The range is empty and the
  second part prints nothing.

## Done?

You can build grids and shapes from loops inside loops. The last chapter
of Part 4, **Loop patterns**, names the jobs loops do most: adding up,
counting, searching, and flagging.
