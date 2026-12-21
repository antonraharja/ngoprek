// Chapter 23 example: range over a map visits the keys in a random order.
// Run it a few times. The first three lines may change, and the last does not.
// Run with: go run exercises/23/04-random-order.go

package main

import (
	"fmt"
	"slices"
)

func main() {
	hp := map[string]int{
		"Ada":  10,
		"Ben":  20,
		"Cara": 30,
		"Dan":  40,
		"Eve":  50,
	}

	for round := 1; round <= 3; round++ {
		for name := range hp {
			fmt.Print(name, " ")
		}
		fmt.Println()
	}

	names := []string{}
	for name := range hp {
		names = append(names, name)
	}
	slices.Sort(names)
	fmt.Println(names)
}
