// Chapter 11 example: declaring and using variables.
// Run with: go run exercises/11/01-variables.go

package main

import "fmt"

func main() {
	score := 0
	fmt.Println(score)

	score = 50
	fmt.Println(score)

	name := "Keiko"
	fmt.Println("Name:", name)
	fmt.Println("Name: " + name)
}
