// Chapter 18 example: range over a number. This needs Go 1.22 or newer.
// Run with: go run exercises/18/07-range-number.go

package main

import "fmt"

func main() {
	for i := range 3 {
		fmt.Println("Round", i)
	}

	for range 2 {
		fmt.Println("Push-up")
	}
}
