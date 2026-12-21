// Homework 32, challenge: A search tool.
//
// usage: search [-i] WORD [FILE...]
//
// Print every line that contains WORD. For each FILE, print matching lines as
// "name:number: line". With no FILE, read standard input and print
// "number: line". The flag -i ignores upper and lower case.
//
// Exit codes, as many real search tools use them:
//
//	0  at least one line matched
//	1  no line matched
//	2  wrong usage, or a file could not be read
//
// A file that cannot be read prints an error to standard error, and the tool
// goes on with the next file. Build it with:
//
//	go build -o search.exe exercises/32/homework/04-search.go  (Windows)
//	go build -o search exercises/32/homework/04-search.go      (Ubuntu)
//
// Run with: go run exercises/32/homework/04-search.go -i the exercises/31/poem.txt

package main

import "fmt"

func main() {
	// TODO: write the tool, in place of this line:
	fmt.Println("TODO: replace this line")
}
