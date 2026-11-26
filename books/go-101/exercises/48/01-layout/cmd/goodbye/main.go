// Chapter 48 example: the second program, which shares package greet.
//
// Run from the module folder:
//   cd exercises/48/01-layout
//   go run ./cmd/goodbye -name Keiko

package main

import (
	"flag"
	"fmt"

	"layout/internal/greet"
)

func main() {
	name := flag.String("name", "", "who to say goodbye to")
	flag.Parse()

	fmt.Println(greet.Goodbye(*name))
}
