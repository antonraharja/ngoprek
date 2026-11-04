// Chapter 11 example: the four types you need right now.
// Run with: go run exercises/11/02-types.go

package main

import "fmt"

func main() {
	fmt.Printf("%T\n", "hello") // string
	fmt.Printf("%T\n", 7)       // int
	fmt.Printf("%T\n", 3.14)    // float64
	fmt.Printf("%T\n", true)    // bool
}
