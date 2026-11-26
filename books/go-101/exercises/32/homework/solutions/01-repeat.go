// Homework 32, problem 1: Repeat. Solution.
//
// Run with: go run exercises/32/homework/solutions/01-repeat.go -n 3 hello world

package main

import (
	"flag"
	"fmt"
	"os"
	"strings"
)

func main() {
	n := flag.Int("n", 2, "how many times to print the line")
	flag.Parse()

	if flag.NArg() == 0 {
		fmt.Fprintln(os.Stderr, "usage: repeat [-n N] WORD...")
		os.Exit(2)
	}
	if *n < 1 {
		fmt.Fprintf(os.Stderr, "repeat: -n must be 1 or more, not %d\n", *n)
		os.Exit(2)
	}

	line := strings.Join(flag.Args(), " ")
	for range *n {
		fmt.Println(line)
	}
}
