package main

import (
	"fmt"
	"slices"
)

func main() {
	players := []string{"Ben", "Ada", "Cara", "Dan"}
	slices.Sort(players)

	for i, name := range players {
		fmt.Printf("%d. %s\n", i+1, name)
	}
}
