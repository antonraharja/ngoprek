// Homework 47b, problem 1: Embed the rules. (solution)
//
// Run with: go run exercises/47/homework/solutions/06-rules.go

package main

import (
	_ "embed"
	"fmt"
	"strings"
)

// rules holds the text of 06-rules.txt, read when the program is built.
//
//go:embed 06-rules.txt
var rules string

func main() {
	fmt.Print(rules)
	fmt.Printf("(%d lines)\n", strings.Count(rules, "\n"))
}
