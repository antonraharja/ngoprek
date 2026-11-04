// Chapter 12 example: len gives the length of a string.
// Run with: go run exercises/12/01-length.go

package main

import "fmt"

func main() {
	fmt.Println(len("hello"))
	fmt.Println(len(""))
	greeting := "Welcome"
	fmt.Println(len(greeting))

	// Try adding a line below that prints the length of your name.
}
