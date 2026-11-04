// Chapter 11 example: var with no value gives the zero value of the type.
// Run with: go run exercises/11/04-zero-values.go

package main

import "fmt"

func main() {
	var score int
	var price float64
	var alive bool
	var name string

	fmt.Println(score)
	fmt.Println(price)
	fmt.Println(alive)
	fmt.Println("[" + name + "]") // the brackets show the empty string
}
