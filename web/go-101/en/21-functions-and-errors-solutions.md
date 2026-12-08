# 21. Functions and errors — Homework solutions

The `.go` solution files are in `exercises/21/homework/solutions/`.

## Problem 1 — Greet

**Problem.** A function `greet` that prints a greeting, called three times.

**How to think about it.** One parameter, one print line. The function goes
outside `main`, and `main` passes a string on each call.

**Worked solution.**

```go
package main

import "fmt"

func greet(name string) {
	fmt.Printf("Hello, %s!\n", name)
}

func main() {
	greet("Keiko")
	greet("Arif")
	greet("World")
}
```

Output:

    Hello, Keiko!
    Hello, Arif!
    Hello, World!

**Common mistakes.**

- Writing `return` and a return type where the function should print. The
  function prints directly, and the caller does not need a value back.
- Leaving out the parameter's type, as in `func greet(name) {`. Go reads `name`
  as a type it has never heard of, and stops with `undefined: name`.

## Problem 2 — isEven

**Problem.** Return `true` or `false` from `n%2 == 0`. No printing inside the
function.

**How to think about it.** `n%2 == 0` is already a bool. `return` it directly,
and let the caller print it.

**Worked solution.**

```go
package main

import "fmt"

func isEven(n int) bool {
	return n%2 == 0
}

func main() {
	fmt.Println(isEven(4))  // true
	fmt.Println(isEven(7))  // false
	fmt.Println(isEven(0))  // true
	fmt.Println(isEven(-2)) // true
}
```

That one line is the whole body: Go works out `n%2`, compares it with `0`, and
returns the bool.

**Common mistakes.**

- Writing the function as:

```go
func isEven(n int) bool {
	if n%2 == 0 {
		return true
	} else {
		return false
	}
}
```

Five lines for what the one above does. `n%2 == 0` is already a bool.

## Problem 3 — Clamp

**Problem.** `clamp` returns `x`, kept inside the range from `lo` to `hi`.

**How to think about it.** Two guard checks at the top handle the out-of-range
cases. Otherwise return `x` unchanged.

**Worked solution.**

```go
package main

import "fmt"

func clamp(x int, lo int, hi int) int {
	if x < lo {
		return lo
	}
	if x > hi {
		return hi
	}
	return x
}

func main() {
	fmt.Println(clamp(5, 0, 10))  // 5
	fmt.Println(clamp(-3, 0, 10)) // 0
	fmt.Println(clamp(99, 0, 10)) // 10
}
```

The two `if` blocks are independent because each returns: the first to fire
exits the function. Otherwise `return x` runs.

**Common mistakes.**

- Expecting `clamp(99, 0, 10)` to be `99`. The result is forced inside the
  range, so it is `10`.

## Challenge — Percent

**Problem.** A function that returns a number and an error, with two different
ways to fail, and a caller that checks the error.

**How to think about it.** There are three outcomes, so there are three
`return` lines. Check for bad text first, because the range check needs a real
number. On success the error is `nil`. In the failure cases the number does not
matter, so return `0`.

**Worked solution.**

```go
package main

import (
	"errors"
	"fmt"
	"strconv"
)

func parsePercent(text string) (int, error) {
	number, err := strconv.Atoi(text)
	if err != nil {
		return 0, err
	}
	if number < 0 || number > 100 {
		return 0, errors.New("percent must be 0 to 100")
	}
	return number, nil
}

func report(text string) {
	percent, err := parsePercent(text)
	if err != nil {
		fmt.Println("Error:", err)
		return
	}
	fmt.Println("Percent:", percent)
}

func main() {
	report("85")
	report("abc")
	report("150")
}
```

Output:

    Percent: 85
    Error: strconv.Atoi: parsing "abc": invalid syntax
    Error: percent must be 0 to 100

The first error comes from `strconv.Atoi`, and `parsePercent` only passes it on.
The second is your own. `report` handles both in the same way, because to the
caller they are both just an `error`.

**Common mistakes.**

- Using `number` before checking `err`. When `err` is not `nil`, `number` is `0`,
  which looks like a valid percent.
- Writing `percent := parsePercent(text)`. The function gives two values, so Go
  stops with
  `assignment mismatch: 1 variable but parsePercent returns 2 values`.
- Printing the error inside `parsePercent`. Return it, and let the caller decide
  what to do.

## Done?

The next two chapters cover **slices** and **maps**, Go's built-in ways to hold
many values. Then **packages** for splitting code across files, and the Part 5
mini-project: a text adventure.
