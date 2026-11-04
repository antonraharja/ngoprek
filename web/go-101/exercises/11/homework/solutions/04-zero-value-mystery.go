// A zero value is what a Go variable holds when you declare it without
// giving it a value. Every type has one: 0 for numbers, false for bool,
// and the empty string for string. So a variable always holds a real value
// of its type. The type stays the same for the whole program.

package main

import "fmt"

func main() {
	var treasure string
	fmt.Printf("Before assignment: [%s] %T\n", treasure, treasure)

	treasure = "Gold Coin"
	fmt.Printf("After assignment:  [%s] %T\n", treasure, treasure)
}
