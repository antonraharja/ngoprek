// Chapter 12 example: escape sequences and multi-line strings.
// Run with: go run exercises/12/04-escapes.go

package main

import "fmt"

func main() {
	fmt.Println("Line 1\nLine 2\nLine 3")
	fmt.Println("Name\tLevel\tHP")
	fmt.Println("She said \"hi\" and waved.")

	poem := `
Roses are red,
Violets are blue,
"Pick a number,"
said the program to you.
`

	fmt.Println(poem)
}
