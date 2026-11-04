// Chapter 21 example: this file does not compile, on purpose. := only works
// inside a function. Run it, read the error, then change the line to
//   var steps = 0
//
// Run with: go run exercises/21/04-outside-function.go

package main

import "fmt"

steps := 0

func main() {
	fmt.Println(steps)
}
