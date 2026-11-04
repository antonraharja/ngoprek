// Homework 25, problem 2: main file. This file is finished. Work in
// mathhelpers/mathhelpers.go.
//
// Run from this folder:
//   cd exercises/25/homework/02-math-helpers
//   go run .

package main

import (
	"fmt"

	mh "mathmodule/mathhelpers"
)

func main() {
	fmt.Println(mh.Double(7))            // expect 14
	fmt.Println(mh.Triple(7))            // expect 21
	fmt.Println(mh.Double(mh.Triple(5))) // expect 30
}
