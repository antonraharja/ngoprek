// Homework 26, challenge: Room.
//
// The room struct and two rooms are provided. Give room two methods with value
// receivers:
//   exitNames() []string  -- the directions of its exits, in sorted order
//   describe()            -- prints:
//                              -- <name> --
//                              <description>
//                              Items here: <comma-separated items>  (only if there are items)
//                              Exits: <comma-separated exit names>
//
// describe calls exitNames. Then call describe on room 1 and on room 2.
//
// You need the slices and strings packages.
// Write the code that uses them first. When you save, VS Code adds the
// imports for you. An import added by hand before any code uses it is
// removed again when you save. The import block should end up as:
//   import (
//       "fmt"
//       "slices"
//       "strings"
//   )
//
// Run with: go run exercises/26/homework/04-room.go

package main

import "fmt"

type room struct {
	name        string
	description string
	exits       map[string]int
	items       []string
}

// TODO: define exitNames and describe here, outside main.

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

	// TODO: call describe on rooms[1] and rooms[2], in place of this
	// placeholder line:
	fmt.Println("TODO: replace this line", len(rooms))
}
