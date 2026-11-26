// Homework 32, problem 2: Sum. Solution.
//
// Run with: go run exercises/32/homework/solutions/02-sum.go 3 4 5

package main

import (
	"fmt"
	"os"
	"strconv"
)

func main() {
	if len(os.Args) < 2 {
		fmt.Fprintln(os.Stderr, "usage: sum NUMBER...")
		os.Exit(2)
	}

	total := 0
	for _, arg := range os.Args[1:] {
		number, err := strconv.Atoi(arg)
		if err != nil {
			fmt.Fprintf(os.Stderr, "sum: %q is not a whole number\n", arg)
			os.Exit(1)
		}
		total += number
	}
	fmt.Println(total)
}
