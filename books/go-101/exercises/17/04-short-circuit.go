// Chapter 17 example: the first test guards the second.
// Run with: go run exercises/17/04-short-circuit.go

package main

import "fmt"

func main() {
	total := 90
	count := 0

	if count > 0 && total/count > 20 {
		fmt.Println("high average")
	} else {
		fmt.Println("no average to show")
	}

	// Try swapping the two sides of && and run again.
}
