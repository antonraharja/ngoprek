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
