# 29. Composition and interfaces

A dog and a cat have a lot in common: each has a name, and each can be
described. Only a few things differ. Writing the shared part twice would be a
waste, and it would drift out of step, like the two maps in Chapter 23.

Go gives you two tools for this. **Embedding** puts one struct inside another,
so that the outer one can use its fields and methods. **Interfaces** let
different types be treated alike, because they have the same methods. This
chapter covers both.

## The shared part

Start with a struct that holds what the family has in common:

```go
type animal struct {
	name string
}

func (a animal) describe() {
	fmt.Printf("%s is an animal.\n", a.name)
}
```

## Embedding

To put an `animal` inside a `dog`, list the type in the struct with no field
name:

```go
type dog struct {
	animal
}

func main() {
	rex := dog{animal: animal{name: "Rex"}}
	rex.describe()               // Rex is an animal.
	fmt.Println(rex.name)        // Rex
	fmt.Println(rex.animal.name) // Rex
}
```

This is **embedding**. A `dog` now contains an `animal`, in a field that takes
the name of its type. In a literal, you fill that field with
`animal: animal{...}`.

The fields and methods of the inner type are **promoted**: you can use them on
the dog directly. `rex.name` is short for `rex.animal.name`, and
`rex.describe()` is short for `rex.animal.describe()`. `dog` has no `describe`
of its own. Go looks for it on `dog`, does not find it, then finds it on the
embedded `animal`. A method with a pointer receiver is promoted in the same way.

## Adding behaviour only one type has

Give the outer type methods of its own. They belong to `dog`, and an `animal`
knows nothing about them:

```go
func (d dog) fetch() {
	fmt.Printf("%s fetches the ball.\n", d.name)
}

func main() {
	rex := dog{animal: animal{name: "Rex"}}
	rex.fetch() // Rex fetches the ball.
}
```

## Replacing a method

If the outer type has a method with the **same name** as a promoted one, the
outer one wins:

```go
func (d dog) describe() {
	fmt.Printf("%s is a dog.\n", d.name)
}

func main() {
	rex := dog{animal: animal{name: "Rex"}}
	rex.describe()        // Rex is a dog.
	rex.animal.describe() // Rex is an animal.
}
```

The `animal` is still in there, and its method is still there, as the last line
shows.

::: warn
Replacing a method only affects calls made on the outer type. A method of
`animal` that calls `a.describe()` always calls the `animal` one, even when the
`animal` is inside a `dog`. The inner type does not know what it is embedded in.
:::

## Calling the embedded version too

Sometimes you want to *add to* the inner method, not replace it: do what it
does, and then a bit more. Call it through the field:

```go
// Chapter 29 example: a dog that embeds an animal, and adds to its describe.
// Run with: go run exercises/29/01-animals.go

package main

import "fmt"

type animal struct {
	name string
}

func (a animal) describe() {
	fmt.Printf("%s is an animal.\n", a.name)
}

type dog struct {
	animal
}

func (d dog) describe() {
	d.animal.describe()
	fmt.Println("  ...specifically, a dog.")
}

func (d dog) fetch() {
	fmt.Printf("%s fetches the ball.\n", d.name)
}

func main() {
	rex := dog{animal: animal{name: "Rex"}}
	rex.describe()
	rex.fetch()

	// Try this: add a cat struct that embeds animal, give it its own describe
	// that says it is a cat, and add a meow method. Make one cat and call both.
}
```

Output:

    Rex is an animal.
      ...specifically, a dog.
    Rex fetches the ball.

::: try-this
Open `exercises/29/01-animals.go`. Add a `cat` struct that embeds `animal`, give
it its own `describe` that says it is a cat, and add a `meow` method. Make one
cat and call both.
:::

## An embedded type is not a parent

Go has no inheritance. A dog *contains* an animal, and that is all: a `dog` is a
different type from an `animal`, and Go will not accept one in place of the
other. This is `exercises/29/02-not-a-parent.go`:

```go
type animal struct {
	name string
}

type dog struct {
	animal
}

func show(a animal) {
	fmt.Println("Animal:", a.name)
}

func main() {
	rex := dog{animal: animal{name: "Rex"}}
	show(rex)
}
```

Running it stops with:

    # command-line-arguments
    exercises\29\02-not-a-parent.go:25:7: cannot use rex (variable of type dog) as animal value in argument to show

You can pass the animal inside: `show(rex.animal)`. But then `show` sees only an
animal, and has lost the dog. For the same reason, one `[]animal` cannot hold a
dog and a cat. To treat different types alike, you need an interface.

## Interfaces

An **interface** is a type defined by a set of methods. It says what a value
must be able to do, and nothing about what it is:

```go
type describer interface {
	describe()
}
```

Read it as: *a `describer` is anything that has a method `describe()`*. Any type
with that method **satisfies** the interface. There is no line where a type
declares that it does so. Having the method is enough.

A variable or parameter of an interface type can hold any value that satisfies
it. Calling a method through it runs the method of the value inside. This is
`exercises/29/03-interface.go`, where `dog` and `cat` each have their own
`describe`, and `parrot` gets the promoted one from `animal`:

```go
func introduce(d describer) {
	fmt.Print("Meet this one: ")
	d.describe()
}

func main() {
	rex := dog{animal: animal{name: "Rex"}}
	tom := cat{animal: animal{name: "Tom"}}
	polly := parrot{animal: animal{name: "Polly"}}

	introduce(rex)

	creatures := []describer{rex, tom, polly, animal{name: "Bug"}}
	for _, c := range creatures {
		c.describe()
	}
}
```

Output:

    Meet this one: Rex is a dog.
    Rex is a dog.
    Tom is a cat.
    Polly is an animal.
    Bug is an animal.

One function, and one slice, for four different types. Each value answers with
its own method. The loop does not need to know which type each one is, and a new
type with a `describe` method works with no change here.

Interface names are often a verb plus `er`, as with `describer`. Keep interfaces
small. Many have just one method.

If a type lacks a method, Go stops before the program runs, and names what is
missing. `exercises/29/04-missing-method.go` passes a `rock`, which cannot
describe itself:

    # command-line-arguments
    exercises\29\04-missing-method.go:33:12: cannot use rock{…} (value of type rock) as describer value in argument to introduce: rock does not implement describer (missing method describe)

::: warn
A method with a pointer receiver belongs to the pointer. If `describe` has the
receiver `(c *cat)`, then `*cat` satisfies `describer`, and `cat` does not:

```go
type describer interface {
	describe()
}

type cat struct {
	name string
}

func (c *cat) describe() {
	fmt.Printf("%s is a cat.\n", c.name)
}

func main() {
	tom := cat{name: "Tom"}
	creatures := []describer{tom}
	fmt.Println(len(creatures))
}
```

    cannot use tom (variable of type cat) as describer value in array or slice literal: cat does not implement describer (method describe has pointer receiver)

The fix is to pass the pointer: `[]describer{&tom}`.
:::

## A real example: `fmt.Stringer`

The standard library is full of small interfaces. The `fmt` package declares
this one:

```go
type Stringer interface {
	String() string
}
```

When you print a value with `fmt.Println` or `%v`, `fmt` checks whether it has
this method, and uses its text if so. Here is `exercises/29/05-stringer.go`:

```go
// Chapter 29 example: fmt.Stringer, an interface from the standard library.
// Run with: go run exercises/29/05-stringer.go

package main

import "fmt"

type point struct {
	x int
	y int
}

func (p point) String() string {
	return fmt.Sprintf("(%d, %d)", p.x, p.y)
}

type size struct {
	w int
	h int
}

func main() {
	p := point{x: 3, y: 4}
	fmt.Println(p)                                   // (3, 4)
	fmt.Printf("Position: %v\n", p)                  // Position: (3, 4)
	fmt.Println([]point{{x: 1, y: 2}, {x: 5, y: 6}}) // [(1, 2) (5, 6)]

	// size has no String method, so it prints in the usual struct form.
	fmt.Println(size{w: 3, h: 4}) // {3 4}

	var s fmt.Stringer = p
	fmt.Println(s.String()) // (3, 4)
}
```

`point` never mentions `fmt.Stringer`. It has the method, and that is enough.
The name must be exactly `String`, with a capital letter, because `fmt` is
another package, and Chapter 25 explained that other packages can only see
exported names. A method called `string` is ignored.

## `error` is an interface

Chapter 21 said that an `error` holds `nil` or a description of the problem. Now
you can see what it is. It is declared like this:

```go
type error interface {
	Error() string
}
```

So any type with an `Error() string` method is an error, and `nil` means that
the interface holds nothing. That is why `fmt.Println(err)` prints the message:
`fmt` checks for this method too. Your own type can hold more than a message.
Here is `checkLevel` from Chapter 21 with one, in
`exercises/29/06-custom-error.go`:

```go
type levelError struct {
	level int
}

func (e levelError) Error() string {
	return fmt.Sprintf("level %d is not from 1 to 99", e.level)
}

func checkLevel(level int) error {
	if level < 1 || level > 99 {
		return levelError{level: level}
	}
	return nil
}

func main() {
	err := checkLevel(7)
	fmt.Println(err) // <nil>

	err = checkLevel(150)
	if err != nil {
		fmt.Println("Error:", err) // Error: level 150 is not from 1 to 99
	}
}
```

The caller checks `err != nil` as always. For most programs, `errors.New` and
`fmt.Errorf` are all you need.

## Asking for the real type

Sometimes you need the value inside an interface. A **type assertion** asks for
it, with the same `v, ok` shape as a map lookup:

```go
bad, ok := err.(levelError)
if ok {
	fmt.Println("The level was", bad.level) // The level was 150
}
```

`ok` is `false` if the interface holds some other type. A **type switch** does
the same for several types at once, and you will see one in other people's code.
Reach for these rarely. If you find yourself asking which type you have, a
method on the interface is usually the better answer.

## Homework

Homework starters are in `exercises/29/homework/`. Each one runs as it is and
prints a placeholder line.

::: homework
### Problem 1 — Vehicle and Car

Open `exercises/29/homework/01-vehicle.go`. It has a `vehicle` struct with a
`name` field and a `describe()` method that prints `<name> is a vehicle.`, and a
`car` that embeds it. Make a car in `main` and call `describe()`. It should use
the promoted method.

### Problem 2 — Replace the method

Open `exercises/29/homework/02-override.go`. Give `car` its own `describe()`
that prints `<name> is a car.` Confirm that a `vehicle` still says "vehicle",
and a `car` says "car".

### Problem 3 — Extend the embedded method

Open `exercises/29/homework/03-extend.go`. Give `car` a `describe()` that first
calls the `describe()` of its embedded `vehicle`, then prints
`  It has four wheels.` Both lines should appear.

### Challenge — Two kinds

Open `exercises/29/homework/04-two-kinds.go`. Build an `animal` struct with a
`name`, and two structs that embed it, `bird` and `fish`. Each has its own
`move()` that prints how it gets around (`flies`, `swims`). Declare an interface
`mover`, put one of each in a `[]mover`, and loop over it calling `move()`.
:::

Stuck or finished? Open the [homework solutions
page](29-composition-and-interfaces-solutions.html).
