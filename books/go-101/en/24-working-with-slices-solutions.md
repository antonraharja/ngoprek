# 24. Working with slices — Homework solutions

The `.go` solution files are in `exercises/24/homework/solutions/`.

## Problem 1 — Shopping line

**Problem.** Print a slice of names on one comma-separated line.

**Worked solution.**

```go
package main

import (
	"fmt"
	"strings"
)

func main() {
	items := []string{"milk", "bread", "eggs", "apples"}
	fmt.Println(strings.Join(items, ", "))
}
```

Output:

    milk, bread, eggs, apples

**Common mistakes.**

- Building the line by hand with a loop and `+=`. It works, but `strings.Join`
  is the one-line tool for this, and it puts no separator after the last item.
- Passing the arguments backwards, as in `strings.Join(", ", items)`. The slice
  comes first. Go stops with
  `cannot use ", " (untyped string constant) as []string value in argument to strings.Join`.

## Problem 2 — High to low

**Problem.** Sort numbers from highest to lowest, then print them.

**How to think about it.** `slices.Sort`, then `slices.Reverse`. `strings.Join`
needs strings, so turn each number into text in a loop.

**Worked solution.**

```go
package main

import (
	"fmt"
	"slices"
	"strconv"
	"strings"
)

func main() {
	nums := []int{30, 12, 7, 24}
	slices.Sort(nums)
	slices.Reverse(nums)

	parts := []string{}
	for _, n := range nums {
		parts = append(parts, strconv.Itoa(n))
	}

	fmt.Println(strings.Join(parts, " "))
}
```

Output:

    30 24 12 7

**Common mistakes.**

- Calling only `slices.Sort`, which gives lowest to highest.
- Passing the `[]int` to `strings.Join`. Go stops with
  `cannot use nums (variable of type []int) as []string value in argument to strings.Join`.

## Problem 3 — Leaderboard

**Problem.** Sort names alphabetically and print a numbered list.

**How to think about it.** `slices.Sort` sorts text alphabetically. Then walk
the slice with `range`, printing the position plus 1, and the name.

**Worked solution.**

```go
package main

import (
	"fmt"
	"slices"
)

func main() {
	players := []string{"Ben", "Ada", "Cara", "Dan"}
	slices.Sort(players)

	for i, name := range players {
		fmt.Printf("%d. %s\n", i+1, name)
	}
}
```

Output:

    1. Ada
    2. Ben
    3. Cara
    4. Dan

## Challenge — Top three

**Problem.** Sort highest first and print the top three.

**How to think about it.** Sort, reverse, then loop over only the first three
with `scores[:3]`, turning each into text.

**Worked solution.**

```go
package main

import (
	"fmt"
	"slices"
	"strconv"
	"strings"
)

func main() {
	scores := []int{30, 12, 45, 7, 24, 50}
	slices.Sort(scores)
	slices.Reverse(scores)

	parts := []string{}
	for _, score := range scores[:3] {
		parts = append(parts, strconv.Itoa(score))
	}

	fmt.Println(strings.Join(parts, " "))
}
```

Output:

    50 45 30

**Common mistakes.**

- Printing the three numbers joined with `+` and no spaces, which gives
  `504530`. Use `strings.Join` with `" "`.
- Assuming there are at least three scores. On a slice with only two,
  `scores[:3]` can crash with
  `panic: runtime error: slice bounds out of range [:3] with capacity 2`. Real
  data can be short, so check `len(scores)` first if you cannot be sure.

## Done?

You now have Go's most useful slice tools: `slices.Sort`, `slices.Reverse`,
`slices.Index`, `slices.Contains`, `strings.Join` and `copy`, plus removing an
item with slicing and building a new slice with a loop. The last chapter of Part
5, **Packages and modules**, shows how to split a program across files.
