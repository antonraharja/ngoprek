# 19. Nested loops — Homework solutions

The `.go` solution files are in `exercises/19/homework/solutions/`.

## Problem 1 — Rectangle of hashes

**Problem.** A 5-wide, 3-tall block of `#`.

**How to think about it.** Outer loop = rows (3). Inner loop = columns (5):
build a row of five `#`, then print it.

**Worked solution.**

```go
package main

import "fmt"

func main() {
	for row := 1; row <= 3; row++ {
		line := ""
		for col := 1; col <= 5; col++ {
			line += "#"
		}
		fmt.Println(line)
	}
}
```

Output:

    #####
    #####
    #####

## Problem 2 — Coordinate pairs

**Problem.** Print every `(x, y)` for x and y from 1 to 3.

**How to think about it.** For each `x`, go through every `y`. The body prints
one pair per line, so this one needs no string building.

**Worked solution.**

```go
package main

import "fmt"

func main() {
	for x := 1; x <= 3; x++ {
		for y := 1; y <= 3; y++ {
			fmt.Printf("(%d, %d)\n", x, y)
		}
	}
}
```

Output:

    (1, 1)
    (1, 2)
    (1, 3)
    (2, 1)
    (2, 2)
    (2, 3)
    (3, 1)
    (3, 2)
    (3, 3)

**Common mistakes.**

- Using `x` for both loops. The inner `x` hides the outer one, so the pairs come
  out as `(1, 1)`, `(2, 2)`, `(3, 3)`, three times over. Each loop needs its own
  name.

## Problem 3 — Times table

**Problem.** A 5×5 multiplication grid.

**How to think about it.** The same shape as the grid in the chapter, with both
loops ending at 5.

**Worked solution.**

```go
package main

import (
	"fmt"
	"strconv"
)

func main() {
	for row := 1; row <= 5; row++ {
		line := ""
		for col := 1; col <= 5; col++ {
			line += strconv.Itoa(row*col) + "\t"
		}
		fmt.Println(line)
	}
}
```

Output:

    1       2       3       4       5
    2       4       6       8       10
    3       6       9       12      15
    4       8       12      16      20
    5       10      15      20      25

**Common mistakes.**

- Writing `line += row * col`. A string and an int cannot be joined, so Go stops
  with a `mismatched types` error. Convert with `strconv.Itoa`.
- Writing `string(row * col)`. As Chapter 14 warned, that gives the character
  stored under that number, not the digits.

## Challenge — Right triangle

**Problem.** A 6-row triangle where row `n` has `n` stars, then upside down.

**How to think about it.** The inner loop runs `row` times in both triangles.
Only the outer loop changes: up from 1 to 6, then down from 6 to 1.

**Worked solution.**

```go
package main

import "fmt"

func main() {
	// growing
	for row := 1; row <= 6; row++ {
		line := ""
		for star := 1; star <= row; star++ {
			line += "*"
		}
		fmt.Println(line)
	}

	// shrinking
	for row := 6; row >= 1; row-- {
		line := ""
		for star := 1; star <= row; star++ {
			line += "*"
		}
		fmt.Println(line)
	}
}
```

Output:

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

The two differ only in the outer loop's direction:
`for row := 1; row <= 6; row++` up, `for row := 6; row >= 1; row--` down. The
inner loop is identical.

**Common mistakes.**

- Using a fixed end for the inner loop, like `star <= 6`, instead of
  `star <= row`. A fixed end gives a rectangle; the triangle comes from tying
  the inner count to the current row.

## Done?

You can build grids and shapes from loops inside loops. The last chapter of
Part 4, **Loop patterns**, names the jobs loops do most: adding up, counting,
searching, flagging, and reading input until it is right.
