// Chapter 17 example: give an empty string a default value.
// Run with: go run exercises/17/03-default.go

package main

import "fmt"

func main() {
	chosen := ""

	move := chosen
	if move == "" {
		move = "rock"
	}
	fmt.Println(move)

	// Try changing chosen to "paper" and run again.
}
