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
