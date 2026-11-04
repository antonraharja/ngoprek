// Chapter 27 example: this file compiles, then crashes on purpose. A nil
// pointer points at nothing, so it has no field to read.
// Run with: go run exercises/27/05-nil-panic.go

package main

import "fmt"

type character struct {
	name string
	hp   int
}

func main() {
	var keiko *character
	fmt.Println(keiko == nil) // true
	fmt.Println(keiko.hp)
}
