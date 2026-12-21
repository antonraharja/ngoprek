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

## Problem 3 — Half a times table

**Problem.** The 5×5 multiplication grid, only on and below the diagonal.

**How to think about it.** Start from the grid in the chapter: the outer loop
handles rows, and the inner loop builds one row as a string. Then look at how
long each row is. Row 1 has one number and row 5 has five, so row `row` has
`row` numbers. That is the triangle trick from the chapter: the inner loop
stops at `row` instead of at 5.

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
		for col := 1; col <= row; col++ {
			line += strconv.Itoa(row*col) + "\t"
		}
		fmt.Println(line)
	}
}
```

Output:

    1
    2       4
    3       6       9
    4       8       12      16
    5       10      15      20      25

**Common mistakes.**

- Keeping `col <= 5` in the inner loop. That prints the full grid.
- Writing `col < row`. Row 1 then has no numbers at all, and each row misses
  its last one, the number on the diagonal.
- Writing `line += row * col`. A string and an int cannot be joined, so Go stops
  with a `mismatched types` error. Convert with `strconv.Itoa`.

## Challenge — Right-aligned triangle

**Problem.** A 6-row triangle where row `n` has `n` stars, lined up on the
right.

**How to think about it.** Each row is two pieces joined together: some spaces,
then some stars. Count them on paper first. Row 1 has 5 spaces and 1 star, row
2 has 4 and 2, row 6 has 0 and 6. Spaces and stars always add up to 6, so row
`row` has `6 - row` spaces. Inside the outer loop, use two inner loops one
after the other: the first adds the spaces to `line`, the second adds the
stars. Keeping the height in a variable means the `6` is written once.

**Worked solution.**

```go
package main

import "fmt"

func main() {
	height := 6

	for row := 1; row <= height; row++ {
		line := ""
		for space := 1; space <= height-row; space++ {
			line += " "
		}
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

Change `height` to `3` and the triangle shrinks with it, still lined up on the
right.

**Common mistakes.**

- Putting the space loop *inside* the star loop. It then runs once per star,
  and the rows come out with spaces between the stars.
- Starting the spaces at `row` instead of `height - row`. The spaces then grow
  as the stars grow, and the right edge is not straight.
- Forgetting that the space before the stars is a real character. A line of
  `"*"` with no spaces always lines up on the left.

## Done?

You can build grids and shapes from loops inside loops. The last chapter of
Part 4, **Loop patterns**, names the jobs loops do most: adding up, counting,
searching, flagging, and reading input until it is right.
