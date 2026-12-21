# 21. Functions

You have called functions since Chapter 7: `fmt.Println`, `strings.ToUpper`,
`strconv.Atoi`, `rand.IntN`. Now you write your own. A function names a chunk of
work you can reuse, which is the named step from Chapter 5 turned into code.

This chapter covers defining and calling functions, parameters, `return`,
multiple return values, guard checks, and where variables live. Chapter 21a
continues with errors and reading input.

## Defining and calling

The simplest definition:

```go
func greet() {
	fmt.Println("Hello!")
}

func main() {
	greet() // Hello!
	greet() // Hello!
}
```

Read it as: *define a function `greet` that takes nothing and runs its body when
called*. `func` starts the definition, the `()` holds what it takes, and the
body sits between `{` and `}`. Call it by writing its name with `()`.

Now you can see what the frame from Chapter 7 was. `func main() { ... }` is an
ordinary function definition, and `main` is the one Go calls for you when the
program starts. Every other function runs only when something calls it.

From here on, code blocks that define functions show `main` too, but still leave
out the `package` and `import` lines.

Functions go **outside** `main`, at the top level of the file, and their order
does not matter: `main` can call a function defined further down. A function
inside `main` does not compile:

```go
func main() {
	func greet() {
		fmt.Println("Hello!")
	}

	greet()
}
```

Output:

    syntax error: unexpected name greet, expected (
    syntax error: non-declaration statement outside function body

The second line is only a result of the first. Move `greet` out of `main`, and
both go away.

## Parameters

A function takes inputs as **parameters** in the parentheses. Each one has a
name and a type:

```go
func greet(name string) {
	fmt.Printf("Hello, %s!\n", name)
}

func main() {
	greet("Keiko") // Hello, Keiko!
	greet("Arif")  // Hello, Arif!
}
```

`name` lives for one call, and the caller supplies its value, which is called
the **argument**. With more than one parameter, separate them with commas:

```go
func add(a int, b int) {
	fmt.Printf("%d + %d = %d\n", a, b, a+b)
}

func main() {
	add(3, 4) // 3 + 4 = 7
}
```

When neighbouring parameters have the same type, Go lets you write the type
once. You will see this in other people's code, and it means the same thing:

```go
func add(a, b int) {
```

The types are checked before the program runs. Passing the wrong type stops with
an error like the ones in Chapter 11:

```go
func add(a int, b int) {
	fmt.Printf("%d + %d = %d\n", a, b, a+b)
}

func main() {
	add(3, "four")
}
```

Output:

    cannot use "four" (untyped string constant) as int value in argument to add

## Every argument is required

Go has no optional parameters and no default values for them. A call must give
exactly the arguments the function asks for. Too few:

```go
func greet(name string) {
	fmt.Printf("Hello, %s!\n", name)
}

func main() {
	greet()
}
```

Output:

    not enough arguments in call to greet
    	have ()
    	want (string)

Too many stops in the same way, and the message says `too many arguments`, with
the same `have` and `want` lines to compare.

Output:

    too many arguments in call to greet
    	have (string, string)
    	want (string)

If you want a fallback value, write it yourself. A parameter is a variable
inside the function, so the check from Chapter 17 works on it. A second function
with a clear name can then supply the value:

```go
func greet(name string) {
	if name == "" {
		name = "World"
	}
	fmt.Printf("Hello, %s!\n", name)
}

func greetEveryone() {
	greet("")
}

func main() {
	greet("Keiko")  // Hello, Keiko!
	greetEveryone() // Hello, World!
}
```

## `return`: handing a value back

To produce a *value* instead of printing, use `return`, and write the type of
the value after the parentheses:

```go
func square(n int) int {
	return n * n
}

func main() {
	result := square(5)
	fmt.Println(result)        // 25
	fmt.Println(square(7))     // 49
	fmt.Println(square(3) + 1) // 10
}
```

`return` ends the function at once and hands the value back to the caller. A
function that promises a value must reach a `return` on every path. Otherwise:

```go
func isPositive(n int) bool {
	if n > 0 {
		return true
	}
}

func main() {
	fmt.Println(isPositive(5))
}
```

Output:

    missing return

Go reports it at the closing `}`, because that is where the function could end
with no value.

A function with no type after its parentheses gives back nothing, and Go will
not let you use its result as a value:

```go
func greet(name string) {
	fmt.Printf("Hello, %s!\n", name)
}

func main() {
	result := greet("Keiko")
	fmt.Println(result)
}
```

Output:

    greet("Keiko") (no value) used as value

::: try-this
Open `exercises/21/01-square.go`. Add a function `cube` that returns
`n * n * n`, then print `cube(3)`.
:::

## Multiple return values

A Go function can give back several values at once. List their types in
parentheses, and separate the values with commas in the `return`:

```go
func divide(a int, b int) (int, int) {
	return a / b, a % b
}

func main() {
	quotient, remainder := divide(17, 5)
	fmt.Println(quotient, remainder) // 3 2
}
```

You have been on the receiving end of this since Chapter 14, when `strconv.Atoi`
gave you two values. It is the same two-variable assignment you met in Chapter
11. You must take all of them, because one variable cannot hold two values:

```go
func divide(a int, b int) (int, int) {
	return a / b, a % b
}

func main() {
	result := divide(17, 5)
	fmt.Println(result)
}
```

Output:

    assignment mismatch: 1 variable but divide returns 2 values

If you want only some of them, put `_` in place of the others. That is all the
`_` in `text, _ :=` ever did:

```go
func divide(a int, b int) (int, int) {
	return a / b, a % b
}

func main() {
	_, remainder := divide(20, 6)
	fmt.Println(remainder) // 2
}
```

This is `exercises/21/02-divmod.go`.

## Early `return` for guard checks

Since `return` ends the function at once, it is handy for the easy cases first:

```go
func absolute(n int) int {
	if n >= 0 {
		return n
	}
	return -n
}

func main() {
	fmt.Println(absolute(5))  // 5
	fmt.Println(absolute(-7)) // 7
}
```

No `else` is needed. If the first branch matches, the function exits there, and
the line after the `if` never runs. This is a **guard**, or **early return**.

## Scope: where variables live

A variable created inside a function lives only for that call. Once the function
returns, it is gone:

```go
func counterStep() int {
	count := 0
	count = count + 1
	return count
}

func main() {
	fmt.Println(counterStep()) // 1
	fmt.Println(counterStep()) // 1
	fmt.Println(counterStep()) // 1
}
```

Every call gets a fresh `count`. Parameters work the same way: changing one
inside a function does not change the caller's variable. Other functions cannot
see it either:

```go
func setUp() {
	count := 0
	count = count + 1
}

func main() {
	setUp()
	fmt.Println(count)
}
```

Output:

    undefined: count

To keep a value between calls, declare it *outside* every function. All the
functions in the file can then use it:

```go
var steps = 0

func step() int {
	steps = steps + 1
	return steps
}

func main() {
	fmt.Println(step()) // 1
	fmt.Println(step()) // 2
	fmt.Println(step()) // 3
}
```

Chapter 11 said that `:=` only works inside a function, and this is where that
matters. Outside a function, you must write `var`.
`exercises/21/04-outside-function.go` has this mistake on purpose, and running
it stops.

Output:

    # command-line-arguments
    exercises\21\04-outside-function.go:11:1: syntax error: non-declaration statement outside function body

This is the Windows form of the path. On Ubuntu, Go writes it with `/`, as
in `exercises/21/04-outside-function.go:11:1:`.

Use a variable outside the functions when you need to. Most data is better
passed in as parameters and handed back with `return`, because then you can see
from the call what a function reads and changes. Chapter 26 shows a cleaner way
to keep related data together. These examples are in
`exercises/21/03-counter-scope.go`.

## Homework

Homework starters are in `exercises/21/homework/`. Each one runs as it is and
prints a placeholder line. Write your functions outside `main`.

::: homework
### Problem 1 — Greet

Open `exercises/21/homework/01-greet.go`. Write a function `greet` that takes a
`name` and prints `Hello, <name>!`. Call it with three different names.

### Problem 2 — isEven

Open `exercises/21/homework/02-is-even.go`. Write `isEven`, which takes an int
and **returns** (not prints) `true` or `false` for whether it is even. Call it
on a few values inside `fmt.Println` so the bools show.

### Problem 3 — Clamp

Open `exercises/21/homework/03-clamp.go`. Write
`clamp(x int, lo int, hi int) int`, which returns `lo` if `x` is below `lo`,
`hi` if above `hi`, and `x` otherwise. Test it with three calls covering each
case.
:::

Stuck or finished? Open the [homework solutions
page](21-functions-and-errors-solutions.html).

The chapter continues in [Chapter 21a — Errors and
input](21a-errors-and-input.html).
