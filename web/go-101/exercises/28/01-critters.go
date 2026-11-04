// Chapter 28 example: a slice of structs, each acting on its own data.
// Run with: go run exercises/28/01-critters.go

package main

import "fmt"

type critter struct {
	name   string
	energy int
}

func (c *critter) play() {
	c.energy = c.energy - 1
	fmt.Printf("%s plays. Energy: %d\n", c.name, c.energy)
}

func (c *critter) isTired() bool {
	return c.energy <= 0
}

func main() {
	critters := []critter{
		{name: "Spark", energy: 3},
		{name: "Bolt", energy: 2},
		{name: "Nova", energy: 1},
	}

	for i := range critters {
		critters[i].play()
	}

	tired := 0
	for i := range critters {
		if critters[i].isTired() {
			tired = tired + 1
		}
	}
	fmt.Println("Tired critters:", tired)

	// Try this: add a second play loop before the count, and watch the
	// energies drop. Then write it as for _, c := range critters with
	// c.play() in the body, and see what the count says.
}
