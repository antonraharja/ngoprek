# 25. Packages and modules

Every program you have written so far has lived in one file. Real programs grow
past that. Go splits programs across files using **packages**: a package is a
folder of `.go` files that belong together, and it can expose functions and
variables for other packages to use.

This chapter also answers two old questions: what `package main` really means,
and why a capital first letter is special.

## A folder is one package

Every `.go` file starts with a `package` line, and all the files in one folder
must have the same one. They then act as one package: a function in one file can
call a function in another, with no import between them.

Here is `exercises/25/examples/01-one-package/`. It has three files. `greet.go`:

```go
// Chapter 25 example: the second file of package main.

package main

import "fmt"

func hello(name string) {
	fmt.Printf("Hello, %s!\n", name)
}

func bye(name string) {
	fmt.Printf("Goodbye, %s.\n", name)
}
```

`main.go`:

```go
// Chapter 25 example: one package, split across two files.
//
// Run from this folder:
//   cd exercises/25/examples/01-one-package
//   go run .

package main

func main() {
	hello("Keiko")
	bye("Keiko")
}
```

The third file, `go.mod`, is explained below. Three things to notice:

- `main.go` calls `hello` with no import. They are in the same package.
- `main.go` has no `import "fmt"`, because it does not use `fmt`. Imports belong
  to each file, not to the package.
- `greet.go` does no work by itself. It only defines functions.

Up to now you have run one file at a time. To run a whole package, **go into its
folder** and use `go run .`, where the dot means "the package in this folder".
From your working folder (`C:\Workspace\Go` on Windows, `~/Workspace/Go` on
Ubuntu):

```bash
cd exercises/25/examples/01-one-package
go run .
```

Output:

    Hello, Keiko!
    Goodbye, Keiko.

The rule from Chapter 6 about running everything from the working folder does
not apply here. To go back up to your `Go` folder afterwards, this folder is
four levels down:

```bash
cd ../../../..
```

::: warn
`go run main.go` compiles only the file you name, so it cannot see `greet.go`.
Inside that folder, it stops.

Output:

    # command-line-arguments
    .\main.go:10:2: undefined: hello
    .\main.go:11:2: undefined: bye

On Ubuntu, the path starts with `./` instead of `.\`.

The functions exist, but Go was not told about their file. Use `go run .`.
:::

## What `package main` really means

Chapter 7 said that `package main` marks a file as a program you can run. Now
the rest of that sentence makes sense. Go has two kinds of package:

- **`package main`** makes a program. It must have a `func main()`, and that is
  where the program starts.
- **Any other package name** makes a library: a collection of code for other
  packages to import. `fmt` and `strings` are libraries. A library has no
  `func main`, and you cannot run it. Trying, with `go run ./greet` in the
  module's folder, gives an error.

  Output:

      package twopackages/greet is not a main package

So the frame you have been copying says: *this package is a program, and it
starts here*.

## Using a package with `import`

To make a library of your own, put it in its own folder, with its own package
name. Here is `exercises/25/examples/02-two-packages/`:

    02-two-packages/
        go.mod
        main.go
        greet/
            greet.go

`greet/greet.go`:

```go
// Chapter 25 example: package greet, in its own folder.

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
// Chapter 25 example: a program that imports a package of your own.
//
// Run from this folder:
//   cd exercises/25/examples/02-two-packages
//   go run .

package main

import "twopackages/greet"

func main() {
	greet.Hello("Keiko")
	greet.Bye("Keiko")
}
```

Run it from its folder:

```bash
cd exercises/25/examples/02-two-packages
go run .
```

Output:

    Hello, Keiko!
    Goodbye, Keiko.

`import "twopackages/greet"` does two things:

1. It finds the package. `twopackages` is the name of this module, which
   `go.mod` sets, and `greet` is the folder inside it.
2. It gives you the name `greet`, so that you can write `greet.Hello`, just as
   `import "fmt"` gives you `fmt.Println`.

The name to use comes from the `package` line, which by convention matches the
folder. That is also why `import "math/rand/v2"` gives you `rand.IntN`: the
package is called `rand`, and the `/v2` at the end only marks its version, as
Chapter 13 said.

::: note
A package is compiled once, however many files import it. If two files both
import `greet`, they share the same package, and any variable in it. Importing
does not run the package's functions. Only calling them does. (A package can
also have setup code that runs when it is imported, but this book does not use
it.)
:::

An import you do not use stops the program, as Chapter 10 showed for `fmt`.

Output:

    # twopackages
    .\main.go:9:8: "twopackages/greet" imported and not used

## Why a capital letter is special

Chapters 5 and 11 told you to start your names with a lower case letter, and
promised an explanation. Here it is. **A name that starts with a capital letter
is exported**: other packages can use it. A name that starts with a lower case
letter is private to its package.

That is why you have always written `fmt.Println` with a capital `P`, and why
`greet.go` above has `Hello` and not `hello`. It is also why the two functions
in `01-one-package` can be lower case: they are only used inside their own
package.

This is a rule of the language and not a habit. If `main.go` calls
`greet.hello`, Go stops.

Output:

    # twopackages
    .\main.go:12:8: undefined: greet.hello (but have Hello)

Inside `package main`, nothing imports your names, so lower case is the right
choice. That is why this book has used it all along. The first letter also
applies to variables and constants at the top of a package, as you will see in
the mini-project.

## Short names with `import` aliases

There is no way to import a single function from a package. Every use has the
package name in front of it, and that tells a reader where it came from. But you
can give the package a shorter name for one file, by writing it before the path:

```go
import (
	"fmt"

	mh "mathmodule/mathhelpers"
)

func main() {
	fmt.Println(mh.Double(7))
	fmt.Println(mh.Triple(7))
}
```

For your own small packages, aliases are optional. Package names are short,
lower case, and one word, with no `_`. So a package of math helpers is
`mathhelpers`, not `math_helpers`.

## Modules and `go.mod`

A **module** is a folder of packages with a `go.mod` file at the top. The file
gives the module its name, and that name is the start of every import path
inside it. Here is `exercises/25/examples/02-two-packages/go.mod`:

    module twopackages

    go 1.25

The last line says the oldest version of Go that can build the module, and
which version of the language the code is written for.

A single file run with `go run <file>` needs no module, as Chapter 6 said,
because it imports only the standard library. As soon as you import a package of
your own, Go needs a `go.mod` to work out what the path means. The folders in
this chapter already have one. To start your own program, make a folder, go into
it, and run `go mod init` with a name of your choice:

```bash
mkdir mygame
cd mygame
go mod init mygame
```

Output:

    go: creating new go.mod: module mygame

The `go.mod` it writes has your installed version on its last line. You only do
this once per program.

Where you run things matters:

- `go run .` must run in the folder that holds `package main`. In a folder with
  no `go.mod` above it, it stops.

  Output:

      go: go.mod file not found in current directory or any parent directory; see 'go help modules'

- Running `go run exercises/25/examples/02-two-packages/main.go` from your `Go`
  folder fails too. Go looks for `go.mod` in the folder you are standing in, finds
  none, and stops with an error containing
  `package twopackages/greet is not in std`. So `cd` first.
- `go vet ./...` checks every package in the module, when you run it from the
  module's top folder. It prints nothing when it finds nothing.

## Private helpers inside a package

A function other packages should not call simply gets a lower case name. Here is
the package in
`exercises/25/examples/03-private-helper/mathhelpers/mathhelpers.go`:

```go
// Chapter 25 example: package mathhelpers.

package mathhelpers

func clamp(x int, lo int, hi int) int {
	if x < lo {
		return lo
	}
	if x > hi {
		return hi
	}
	return x
}

func Double(x int) int {
	return clamp(x*2, -100, 100)
}
```

`Double` is for everyone, and `clamp` is a helper for this package only. Files
in the same package can call it, and other packages cannot. Go enforces this:
calling `mathhelpers.clamp` from `main.go` stops the program.

Output:

    # privatehelper
    .\main.go:20:26: name clamp not exported by package mathhelpers

Keeping helpers private means you can change them later without breaking any
other package.

::: try-this
Go into `exercises/25/examples/03-private-helper` and run `go run .`, which
prints `14` and `100`. Then uncomment the last line of `main.go` and run it
again to see the error above.
:::

## Homework

Each Chapter 25 homework problem has its own module: a `go.mod`, a finished
`main.go`, and a package in a folder for you to complete. Open a terminal, `cd`
into the problem's folder, then run `go run .`. Each one runs as it is, but
prints placeholders or wrong answers until you finish the package. Run
`go vet ./...` there too.

::: homework
### Problem 1 — Greet package

Folder: `exercises/25/homework/01-greet-module/`.

Finish `greet/greet.go` so that `Hello(name)` prints `Hello, <name>!` and
`Bye(name)` prints `Goodbye, <name>.`. The `main.go` file is finished and
already calls both functions.

### Problem 2 — Math helpers

Folder: `exercises/25/homework/02-math-helpers/`.

Finish the package in `mathhelpers/mathhelpers.go`:

- `Double(x)` returns `x * 2`.
- `Triple(x)` returns `x * 3`.

`main.go` imports it with the alias `mh`, calls both, and prints the results.

### Problem 3 — Counter

Folder: `exercises/25/homework/03-counter/`.

Finish the package in `counter/counter.go`. It has three functions:

- `Increment()` increases the counter by 1.
- `Get()` returns the current value.
- `Reset()` sets the counter back to 0.

The counter itself is a variable at the top of the file, outside the functions.
It must stay between calls (think back to the scope section of Chapter 21). Give
it a lower case name, so that only the three functions can touch it.

### Challenge — String utilities

Folder: `exercises/25/homework/04-string-utils/`.

Finish the package in `stringutils/stringutils.go` with at least three
functions. Suggestions:

- `Shout(s)` returns `s` in upper case with `!` added.
- `Echo(s, n)` returns `s` repeated `n` times with spaces between.
- `ReverseWords(s)` returns the words of `s` in reverse order.

The last one is a stretch: split the string into words, and reverse the slice.
If that is too much, swap it for anything else of your own, and change `main.go`
to match.
:::

Stuck or finished? Open the [homework solutions
page](25-packages-and-modules-solutions.html).
