// Chapter 17 example: this file does not compile, on purpose.
// Only a bool can go in an if. Read both errors, then change each
// condition into a comparison, such as name != "".
// Run with: go run exercises/17/01-not-a-bool.go

package main

import "fmt"

func main() {
	name := "Keiko"

	if name {
		fmt.Println("Hello, " + name)
	}

	if 1 {
		fmt.Println("One is not a bool.")
	}
}
