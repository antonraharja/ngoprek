// Chapter 32 example: checking the arguments, with errors on stderr and an exit code.
// Run with: go run exercises/32/02-greet.go Keiko Arif

package main

import (
	"fmt"
	"os"
)

func main() {
	if len(os.Args) < 2 {
		fmt.Fprintln(os.Stderr, "usage: greet NAME...")
		os.Exit(1)
	}

	for _, name := range os.Args[1:] {
		fmt.Printf("Hello, %s!\n", name)
	}
}
