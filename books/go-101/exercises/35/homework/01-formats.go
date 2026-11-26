// Homework 35, problem 1: Date formats.
//
// Print the time t in these five ways, one per line:
//
//   2025-08-17
//   17/08/2025
//   Sunday, 17 August 2025
//   14:05
//   2:05 PM
//
// Use t.Format with a layout for each line. Do not type the numbers yourself.
//
// Run with: go run exercises/35/homework/01-formats.go

package main

import (
	"fmt"
	"time"
)

func main() {
	t := time.Date(2025, time.August, 17, 14, 5, 0, 0, time.UTC)

	// TODO: print the five lines, in place of this placeholder line:
	fmt.Println("TODO: format", t.Year())
}
