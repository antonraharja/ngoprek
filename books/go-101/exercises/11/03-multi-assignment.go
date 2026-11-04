// Chapter 11 example: multiple assignment and the swap.
// Run with: go run exercises/11/03-multi-assignment.go

package main

import "fmt"

func main() {
	name, level := "Keiko", 7
	fmt.Println(name, level)

	a, b := 1, 2
	a, b = b, a
	fmt.Println(a, b) // 2 1
}
