// Chapter 16 example: this file does not compile, on purpose.
// Read the error, then move else up next to the closing brace.
// Run with: go run exercises/16/02-else-on-new-line.go

package main

import "fmt"

func main() {
	age := 16

	if age >= 18 {
		fmt.Println("You can vote.")
	}
	else {
		fmt.Println("Not old enough to vote yet.")
	}
}
