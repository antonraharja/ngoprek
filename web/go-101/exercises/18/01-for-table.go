// Chapter 18 example: a multiplication table with the three-part for.
// Run with: go run exercises/18/01-for-table.go

package main

import "fmt"

func main() {
	for i := 1; i <= 10; i++ {
		fmt.Printf("7 * %d = %d\n", i, 7*i)
	}

	// Try changing 7 to another number, or 10 to a different end.
}
