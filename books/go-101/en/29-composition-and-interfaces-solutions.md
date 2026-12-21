# 29. Composition and interfaces — Homework solutions

The `.go` solution files are in `exercises/29/homework/solutions/`.

## Problem 1 — Vehicle and Car

**Problem.** A `car` that drives through a pointer method promoted from its
embedded `vehicle`.

**How to think about it.** `drive` changes `km`, so it has a pointer receiver,
like `describe`. It belongs to `vehicle`, and embedding promotes it, so
`beetle.drive(120)` is short for `beetle.vehicle.drive(120)`. `beetle` is a
variable, so Go takes the location of its `vehicle` for you, and the change
lands in the car. `beetle.km` is the promoted field, so it reads the same
number.

**Worked solution.**

```go
package main

import "fmt"

type vehicle struct {
	name string
	km   int
}

func (v *vehicle) describe() {
	fmt.Printf("%s has driven %d km.\n", v.name, v.km)
}

func (v *vehicle) drive(km int) {
	v.km = v.km + km
}

type car struct {
	vehicle
}

func main() {
	beetle := car{vehicle: vehicle{name: "Beetle"}}
	beetle.describe() // Beetle has driven 0 km.

	beetle.drive(120)
	beetle.drive(30)
	beetle.describe()      // Beetle has driven 150 km.
	fmt.Println(beetle.km) // 150
}
```

Output:

    Beetle has driven 0 km.
    Beetle has driven 150 km.
    150

**Common mistakes.**

- Writing `func (v vehicle) drive(km int)`, without the `*`. It compiles, but
  each drive changes a copy, and the car still says `0 km`.
- Writing `car{name: "Beetle"}`. Promotion works for reading and calling, but not
  in a literal, and Go stops with
  `unknown field name in struct literal of type car`. Fill the embedded field:
  `car{vehicle: vehicle{name: "Beetle"}}`.

## Problem 2 — Replace the method

**Problem.** `car` gets its own `describe`, and a promoted `intro` shows which
`describe` it calls.

**How to think about it.** A method with the same name on the outer type wins,
so `beetle.describe()` prints the car line. `c.name` is promoted from the
vehicle, and `c.doors` is the car's own field. `intro` is different: the car has
no `intro`, so `beetle.intro()` runs vehicle's. Inside it, `v` is the vehicle
inside the car, and a vehicle does not know it is in a car, as the warning in
the chapter says. So `v.describe()` is vehicle's `describe`.

**Worked solution.**

```go
package main

import "fmt"

type vehicle struct {
	name string
}

func (v vehicle) describe() {
	fmt.Printf("%s is a vehicle.\n", v.name)
}

func (v vehicle) intro() {
	fmt.Printf("Here comes %s.\n", v.name)
	v.describe()
}

type car struct {
	vehicle
	doors int
}

func (c car) describe() {
	fmt.Printf("%s is a car with %d doors.\n", c.name, c.doors)
}

func main() {
	cart := vehicle{name: "Cart"}
	beetle := car{vehicle: vehicle{name: "Beetle"}, doors: 2}

	cart.describe()   // Cart is a vehicle.
	beetle.describe() // Beetle is a car with 2 doors.

	cart.intro()
	// intro is promoted from vehicle. Inside it, v is the vehicle inside the
	// car, so v.describe() is vehicle's describe: "Beetle is a vehicle."
	beetle.intro()
}
```

Output:

    Cart is a vehicle.
    Beetle is a car with 2 doors.
    Here comes Cart.
    Cart is a vehicle.
    Here comes Beetle.
    Beetle is a vehicle.

**Common mistakes.**

- Expecting the last line to be `Beetle is a car with 2 doors.` That would be
  true if the car were a kind of vehicle, as in languages with inheritance. In
  Go it contains one, and the vehicle's method only sees the vehicle. If the
  car should introduce itself as a car, give `car` its own `intro`.
- Leaving out `doors: 2` in the literal. The field takes its zero value, and the
  line says `0 doors`.

## Problem 3 — Extend String

**Problem.** `vehicle` and `car` each describe themselves through `String()`,
and the car's text builds on the vehicle's.

**How to think about it.** With only `vehicle.String()`, the method is
promoted, so a car is a `fmt.Stringer` too, and prints `Beetle, a vehicle`.
That is the step-1 result. Then `car` gets its own `String()`, which replaces
the promoted one, as `describe` did in Problem 2. To build on the inner text,
call it through the field, `c.vehicle.String()`, and add to the string it
returns. `String()` returns text, it does not print, so `fmt.Sprintf` builds
the result.

**Worked solution.**

```go
package main

import "fmt"

type vehicle struct {
	name string
}

func (v vehicle) String() string {
	return fmt.Sprintf("%s, a vehicle", v.name)
}

type car struct {
	vehicle
	seats int
}

func (c car) String() string {
	return fmt.Sprintf("%s with %d seats", c.vehicle.String(), c.seats)
}

func main() {
	bike := vehicle{name: "Bike"}
	beetle := car{vehicle: vehicle{name: "Beetle"}, seats: 4}

	fmt.Println(bike)   // Bike, a vehicle
	fmt.Println(beetle) // Beetle, a vehicle with 4 seats
}
```

Output:

    Bike, a vehicle
    Beetle, a vehicle with 4 seats

**Common mistakes.**

- Calling `c.String()` inside car's `String`. That calls the same method again,
  and again, until the program crashes with a stack overflow. Use
  `c.vehicle.String()`.
- Naming car's method `string`, with a small letter. `fmt` only uses a method
  that matches `String() string` exactly, so it still finds the promoted
  `vehicle.String()`, and the car's line stays `Beetle, a vehicle`.
- Printing inside `String()` with `fmt.Println` instead of returning the text.
  A `String()` method must return a string, and Go stops with
  `missing return`.

## Challenge — Two kinds

**Problem.** A `bird` and two `fish` in one slice, passed to one function that
needs a name and a way of moving from each.

**How to think about it.** A `[]animal` cannot hold them, because a bird is not
an animal. What they share is a set of methods, so the slice's type is an
interface with those methods. `label()` is the same for every creature, so it
goes on `animal`, and embedding promotes it to `bird` and `fish`. `move()`
differs, so each type has its own. A bird then has both methods, one promoted
and one its own, and that is all `mover` asks for. `parade` sees only `mover`,
so it can call nothing but `label()` and `move()`.

**Worked solution.**

```go
package main

import "fmt"

type mover interface {
	label() string
	move() string
}

type animal struct {
	name string
}

func (a animal) label() string {
	return a.name
}

type bird struct {
	animal
}

func (b bird) move() string {
	return "flies"
}

type fish struct {
	animal
}

func (f fish) move() string {
	return "swims"
}

func parade(creatures []mover) {
	for _, c := range creatures {
		fmt.Printf("%s %s.\n", c.label(), c.move())
	}
}

func main() {
	creatures := []mover{
		bird{animal: animal{name: "Robin"}},
		fish{animal: animal{name: "Nemo"}},
		fish{animal: animal{name: "Dory"}},
	}

	parade(creatures)
}
```

Output:

    Robin flies.
    Nemo swims.
    Dory swims.

Embedding shares the `name` field and the `label` method. The interface shares
the way of calling them. They do different jobs, and they often appear
together.

**Common mistakes.**

- Writing `c.name` in `parade`. `c` is a `mover`, and an interface only has its
  methods, so Go stops with `c.name undefined (type mover has no field or
  method name)`. Use `c.label()`.
- Putting an `animal` in the slice. It has `label` but no `move`, so Go stops
  with `animal does not implement mover (missing method move)`.

## Done?

You can share code with embedding, and treat different types alike with
interfaces. The chapter continues in [Chapter 29a — Errors as
interfaces](29a-errors-as-interfaces.html), with the interface you use most.
