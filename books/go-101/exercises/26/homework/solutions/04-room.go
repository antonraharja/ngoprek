package main

import (
	"fmt"
	"slices"
	"strings"
)

type room struct {
	name        string
	description string
	exits       map[string]int
	items       []string
}

func (r room) exitNames() []string {
	names := []string{}
	for direction := range r.exits {
		names = append(names, direction)
	}
	slices.Sort(names)
	return names
}

func (r room) describe() {
	fmt.Printf("-- %s --\n", r.name)
	fmt.Println(r.description)
	if len(r.items) > 0 {
		fmt.Println("Items here: " + strings.Join(r.items, ", "))
	}
	fmt.Println("Exits: " + strings.Join(r.exitNames(), ", "))
}

func main() {
	rooms := map[int]room{
		1: {
			name:        "Forest Path",
			description: "You are on a moss covered forest path. Birdsong drifts on the air.",
			exits:       map[string]int{"north": 2},
		},
		2: {
			name:        "Clearing",
			description: "A small clearing of wildflowers.",
			exits:       map[string]int{"south": 1, "east": 3},
			items:       []string{"torch"},
		},
	}

	rooms[1].describe()
	rooms[2].describe()
}
