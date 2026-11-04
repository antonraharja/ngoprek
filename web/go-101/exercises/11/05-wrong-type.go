// Chapter 11 example: this file does not compile, on purpose.
// Read the error, then fix the line it names.
// Run with: go run exercises/11/05-wrong-type.go

package main

import "fmt"

func main() {
	score := 0
	score = "fifty"
	fmt.Println(score)
}
