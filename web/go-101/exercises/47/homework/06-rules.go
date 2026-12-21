// Homework 47b, problem 1: Embed the rules.
//
// This program prints the rules of a game, which it reads from 06-rules.txt
// in this folder when it starts. Run from your Go folder, it finds the file.
// Built and started anywhere else, it does not. Change it so that:
//   - the text of 06-rules.txt is embedded in a string variable, rules, with
//     //go:embed, and os.ReadFile is gone
//   - it prints the rules, then a line such as "(5 lines)", with the number of
//     lines in the text
// Then build it into your Go folder, and start it from another folder.
//
// You need the embed and strings packages. A string variable does not use
// the name embed in the code, so add the line  _ "embed"  to the import
// block by hand. When you save, VS Code adds strings for you once code uses
// it.
//
// Run with: go run exercises/47/homework/06-rules.go

package main

import (
	"fmt"
	"os"
)

func main() {
	// TODO: embed the file instead of reading it here.
	data, err := os.ReadFile("exercises/47/homework/06-rules.txt")
	if err != nil {
		fmt.Fprintln(os.Stderr, "Error:", err)
		os.Exit(1)
	}
	fmt.Print(string(data))

	// TODO: print the number of lines, such as "(5 lines)".
}
