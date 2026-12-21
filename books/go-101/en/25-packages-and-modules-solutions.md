# 25. Packages and modules — Homework solutions

Each problem has its own folder under `exercises/25/homework/solutions/`. To run
one, go into its folder:

```bash
cd exercises/25/homework/solutions/01-greet-module
go run .
```

## Problem 1 — Greet package

**Problem.** Finish a `greet` package that has `Hello` and `Bye`.

**How to think about it.** Two tiny functions, with one print line each. Their
names start with a capital letter, because `main` is in a different package.

**Worked solution.** `greet/greet.go`:

```go
package greet

import "fmt"

func Hello(name string) {
	fmt.Printf("Hello, %s!\n", name)
}

func Bye(name string) {
	fmt.Printf("Goodbye, %s.\n", name)
}
```

`main.go`:

```go
package main

import "greetmodule/greet"

func main() {
	greet.Hello("Keiko")
	greet.Bye("Keiko")
}
```

Output:

    Hello, Keiko!
    Goodbye, Keiko.

**Common mistakes.**

- Renaming `Hello` to `hello`. `main.go` then stops with
  `undefined: greet.Hello`.
- Running from the wrong folder. `cd` into the folder that holds `go.mod` and
  `main.go` first.
- Running `go run greet/greet.go`. A library cannot run. Go stops with
  `package command-line-arguments is not a main package`.

## Problem 2 — Math helpers

**Problem.** A package with `Double` and `Triple`.

**How to think about it.** The same shape as Problem 1, but the functions return
values instead of printing. The caller does the printing.

**Worked solution.** `mathhelpers/mathhelpers.go`:

```go
package mathhelpers

func Double(x int) int {
	return x * 2
}

func Triple(x int) int {
	return x * 3
}
```

`main.go`:

```go
package main

import (
	"fmt"

	mh "mathmodule/mathhelpers"
)

func main() {
	fmt.Println(mh.Double(7))            // 14
	fmt.Println(mh.Triple(7))            // 21
	fmt.Println(mh.Double(mh.Triple(5))) // 30
}
```

**Common mistakes.**

- Putting `fmt.Println` inside the package's functions. Returning values lets
  the caller decide what to do with them.

## Problem 3 — Counter

**Problem.** A package with `Increment`, `Get` and `Reset`. The counter must
stay between calls.

**How to think about it.** A variable at the top of the package, outside any
function, lives as long as the program. All three functions read and change that
same variable. It has a lower case name, so other packages can only reach it
through the three functions.

**Worked solution.** `counter/counter.go`:

```go
package counter

var count = 0

func Increment() {
	count++
}

func Get() int {
	return count
}

func Reset() {
	count = 0
}
```

`main.go`:

```go
package main

import (
	"fmt"

	"countermodule/counter"
)

func main() {
	counter.Increment()
	counter.Increment()
	counter.Increment()
	fmt.Println(counter.Get()) // 3

	counter.Reset()
	fmt.Println(counter.Get()) // 0
}
```

**Common mistakes.**

- Declaring `count` *inside* `Increment`. Every call makes a new one starting at
  `0`. Data that stays between calls must live outside the function.
- Writing `count := 0` at the top of the file. `:=` only works inside a
  function, as Chapter 21 showed.

## Challenge — String utilities

**Problem.** A package with three string functions.

**How to think about it.** `Shout` joins two strings. `Echo` builds a slice of
`n` copies and joins it. `ReverseWords` splits with `strings.Fields`, then uses
`slices.Reverse` from Chapter 24.

**Worked solution.** `stringutils/stringutils.go`:

```go
package stringutils

import (
	"slices"
	"strings"
)

func Shout(s string) string {
	return strings.ToUpper(s) + "!"
}

func Echo(s string, n int) string {
	copies := []string{}
	for range n {
		copies = append(copies, s)
	}
	return strings.Join(copies, " ")
}

func ReverseWords(s string) string {
	words := strings.Fields(s)
	slices.Reverse(words)
	return strings.Join(words, " ")
}
```

`main.go`:

```go
package main

import (
	"fmt"

	su "stringmodule/stringutils"
)

func main() {
	fmt.Println(su.Shout("hello"))                     // HELLO!
	fmt.Println(su.Echo("hi", 4))                      // hi hi hi hi
	fmt.Println(su.ReverseWords("one two three four")) // four three two one
}
```

`for range n` is the "do this n times" loop from Chapter 18. It needs Go 1.22
or newer, and the `go 1.25` line in `go.mod` covers that.

**Common mistakes.**

- Using `strings.Split(s, " ")` instead of `strings.Fields(s)`. Fields handles
  several spaces in a row; Split gives you empty strings between them.

## Done?

Part 5 is finished once the four homework programs run. The Part 5 mini-project,
a [Text Adventure](project-04-text-adventure.html), combines functions, slices,
maps and packages into a tiny game world.
