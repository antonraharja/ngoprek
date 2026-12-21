# 21. Functions — Homework solutions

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

**Problem.** Return `true` or `false` for whether a number is even. No printing
inside the function.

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

## Done?

You can now write functions that take values and give results back. The
chapter continues in [Chapter 21a — Errors and input](21a-errors-and-input.html),
which explains the second value from `strconv.Atoi` and `ReadString`.
