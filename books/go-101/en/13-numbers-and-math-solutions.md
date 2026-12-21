# 13. Numbers and math — Homework solutions

The `.go` solution files are in `exercises/13/homework/solutions/`.

## Problem 1 — Rectangle area

**Problem.** Multiply width and height; print the result with a label.

**How to think about it.** Multiplication is `*`. Store the product in
a third variable, or use it directly inside `fmt.Println`.

**Worked solution.**

```go
package main

import "fmt"

func main() {
	width := 6
	height := 4

	area := width * height
	fmt.Println("Area:", area)
}
```

Output:

    Area: 24

**Common mistakes.**

- Writing `width x height` or `width times height`. Neither is Go; the
  multiplication operator is `*`.

## Problem 2 — Floor and ceil

**Problem.** Show `3.7`, `math.Floor(3.7)`, and `math.Ceil(3.7)` on
three lines, plus a comment explaining the difference.

**How to think about it.** `Floor` rounds *down*; `Ceil` rounds *up*. Both
return a float64 with a whole value. For positive numbers, `Floor` drops
the decimals; `Ceil` adds one unless the number is already whole.

**Worked solution.**

```go
package main

import (
	"fmt"
	"math"
)

func main() {
	x := 3.7

	fmt.Println(x)
	fmt.Println(math.Floor(x))
	fmt.Println(math.Ceil(x))

	// Floor rounds DOWN to a whole number; Ceil rounds UP.
}
```

Output:

    3.7
    3
    4

**Common mistakes.**

- Expecting `math.Floor` to *change* `x`. It does not. It gives you a new
  value and leaves the original alone.
- Forgetting the import. Go stops with `undefined: math`.
- Passing an int variable. `math.Floor` takes a float64, so Go stops with
  `cannot use n (variable of type int) as float64 value in argument to math.Floor`.

## Problem 3 — Roll two dice

**Problem.** Roll two six-sided dice independently. Print each plus
the total.

**How to think about it.** `rand.IntN(6) + 1` gives a number from
1 to 6. Call it twice — once per die — then add the two variables.

**Worked solution.**

```go
package main

import (
	"fmt"
	"math/rand/v2"
)

func main() {
	die1 := rand.IntN(6) + 1
	die2 := rand.IntN(6) + 1
	total := die1 + die2

	fmt.Println("Die 1:", die1)
	fmt.Println("Die 2:", die2)
	fmt.Println("Total:", total)
}
```

**Common mistakes.**

- Calling `rand.IntN(6) + 1` once and re-using the number for both
  dice. The two rolls must be separate calls.
- Forgetting the `+ 1`. `rand.IntN(6)` gives `0` to `5`, not `1` to `6`.
- Importing `"rand"`. The package's full name is `"math/rand/v2"`, and the
  code calls it `rand`.
- Writing `rand.Intn`, the spelling from the older `math/rand` package. Go
  stops with `undefined: rand.Intn (but have IntN)`.

## Challenge — Hypotenuse

**Problem.** Given two short sides of a right triangle, compute the
hypotenuse with `math.Sqrt`, and print all three values with the
hypotenuse shown to two decimals.

**How to think about it.** The maths is `c` = square root of `a*a + b*b`.
`a` and `b` are ints, so `a*a + b*b` is an int, and `math.Sqrt` takes a
float64. Convert the whole sum with `float64(...)`. For the display, use
`%.2f`.

**Worked solution.**

```go
package main

import (
	"fmt"
	"math"
)

func main() {
	a := 3
	b := 4

	c := math.Sqrt(float64(a*a + b*b))

	fmt.Println("a =", a)
	fmt.Println("b =", b)
	fmt.Printf("c = %.2f\n", c)
}
```

This run uses `a := 3` and `b := 4`.

Output:

    a = 3
    b = 4
    c = 5.00

**Common mistakes.**

- Leaving out the conversion. Go stops with
  `cannot use a * a + b * b (value of type int) as float64 value in argument to math.Sqrt`.
- Writing `a^2 + b^2`. `^` is not a power in Go. It compiles and gives the
  wrong number. Use `a*a`, or `math.Pow` on float64 values.
- Printing `c` with `fmt.Println` and seeing `5` instead of `5.00`. The
  maths is correct; `%.2f` controls the decimal places and always shows two.

## Done?

Two chapters to go before the mini-project: **Working with text** lets
you search, replace and format strings, and **Getting input** turns the
keyboard into values. Then the character sheet project ties Part 3 together.
