// Chapter 48 example: one of two programs in the same module.
//
// Run from the module folder:
//   cd exercises/48/01-layout
//   go run ./cmd/hello -name Keiko

package main

import (
	"flag"
	"fmt"

	"layout/internal/greet"
)

func main() {
	name := flag.String("name", "", "who to greet")
	flag.Parse()

	fmt.Println(greet.Hello(*name))
}
