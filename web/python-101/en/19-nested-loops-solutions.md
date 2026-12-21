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

## Problem 3 — Times table with headers

**Problem.** A 5×5 multiplication grid with a header row and a header
column.

**How to think about it.** Two parts. The header row is one plain
loop: start the string with `"x\t"` and add each column number and a
tab. The grid is the nested loop from the chapter with both ranges
going to 5, but each row's string starts with the row number instead
of being empty. `range(1, 6)` stops before 6, so it gives 1 to 5.

**Worked solution.**

```python
header = "x\t"
for col in range(1, 6):
    header = header + str(col) + "\t"
print(header)

for row in range(1, 6):
    line = str(row) + "\t"
    for col in range(1, 6):
        line = line + str(row * col) + "\t"
    print(line)
```

Output:

```text
x	1	2	3	4	5	
1	1	2	3	4	5	
2	2	4	6	8	10	
3	3	6	9	12	15	
4	4	8	12	16	20	
5	5	10	15	20	25	
```

**Common mistakes.**

- Leaving out `str()`. `line + row * col` tries to join a string and a
  number, and Python stops with
  `TypeError: can only concatenate str (not "int") to str`.
- Printing the header inside the outer loop. It then appears above
  every row instead of once at the top.
- Starting each row with `line = ""`. The products are right, but the
  row numbers on the left are missing and the columns no longer sit
  under their headers.

## Challenge — Right-aligned triangle

**Problem.** A 6-row triangle on the right edge, where row `n` has
`6 - n` spaces and `n` stars, then upside down.

**How to think about it.** Each row is spaces followed by stars, so
the outer loop holds two inner loops in a row. The space count goes
down as the star count goes up, and the two always add up to 6:
`range(6 - row)` for the spaces, `range(row)` for the stars. To turn
the triangle upside down, make the outer loop count down instead of
up (a negative step, Chapter 18); the inner loops stay the same.

**Worked solution.**

```python
# growing
for row in range(1, 7):
    line = ""
    for space in range(6 - row):
        line = line + " "
    for star in range(row):
        line = line + "*"
    print(line)

# shrinking
for row in range(6, 0, -1):
    line = ""
    for space in range(6 - row):
        line = line + " "
    for star in range(row):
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

**Common mistakes.**

- Adding the stars before the spaces. The triangle then leans on the
  left edge, and the spaces at the end of each line cannot be seen.
- Using `range(6)` for the spaces. Every row gets six spaces, so the
  stars do not line up on the right.
- Writing `range(6, 0)` without the `-1`. The range is empty and the
  second part prints nothing.

## Done?

You can build grids and shapes from loops inside loops. The last chapter
of Part 4, **Loop patterns**, names the jobs loops do most: adding up,
counting, searching, and flagging.
