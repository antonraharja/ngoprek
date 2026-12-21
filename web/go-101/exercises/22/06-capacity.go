// Chapter 22 example: length, capacity, and two appends that share items.
// Run with: go run exercises/22/06-capacity.go

package main

import "fmt"

func main() {
	fruits := []string{"apple", "banana", "cherry"}
	fmt.Println(len(fruits), cap(fruits)) // 3 3

	fruits = fruits[:2]
	fmt.Println(len(fruits), cap(fruits)) // 2 3

	// fruits has spare room, so both appends write into the same storage.
	more := append(fruits, "kiwi")
	other := append(fruits, "lime")
	fmt.Println(more)  // [apple banana lime]
	fmt.Println(other) // [apple banana lime]

	// The safe habit: assign the result back to the same variable.
	fruits = append(fruits, "kiwi")
	fmt.Println(fruits, len(fruits), cap(fruits)) // [apple banana kiwi] 3 3

	fruits = append(fruits, "lime")
	fmt.Println(fruits, len(fruits), cap(fruits)) // [apple banana kiwi lime] 4 6
}
