// Chapter 13 example: this file does not compile, on purpose.
// Read the error, then fix the line it names with a conversion.
// Run with: go run exercises/13/05-mixed-types.go

package main

import "fmt"

func main() {
	level := 7
	bonus := 1.5
	fmt.Println(level * bonus)
}
