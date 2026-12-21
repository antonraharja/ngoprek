// Homework 35, problem 2: Days between.
//
// Take two dates from the command line, in the form 2025-08-17, and print how
// many days lie between them, with their weekdays:
//
//   go run exercises/35/homework/03-days-between.go 2025-08-17 2025-12-25
//   From Sunday 2025-08-17 to Thursday 2025-12-25: 130 days
//
// The answer is never negative: swap the dates if the second comes first.
// With the wrong number of arguments, print a usage line to os.Stderr and exit
// with code 2. For a date that does not parse, print a clear message to
// os.Stderr and exit with code 1.
//
// Run with: go run exercises/35/homework/03-days-between.go 2025-08-17 2025-12-25

package main

import "fmt"

const layout = "2006-01-02"

func main() {
	// TODO: read os.Args, parse both dates, and print the line.
	fmt.Println("TODO: days between", layout)
}
