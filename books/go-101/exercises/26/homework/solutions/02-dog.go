package main

import "fmt"

type dog struct {
	name string
}

func (d dog) bark() {
	fmt.Printf("%s: Woof!\n", d.name)
}

func (d dog) greet(other dog) {
	fmt.Printf("%s sniffs %s.\n", d.name, other.name)
}

func main() {
	rex := dog{name: "Rex"}
	lassie := dog{name: "Lassie"}

	rex.bark()    // Rex: Woof!
	lassie.bark() // Lassie: Woof!

	rex.greet(lassie) // Rex sniffs Lassie.
	lassie.greet(rex) // Lassie sniffs Rex.
}
