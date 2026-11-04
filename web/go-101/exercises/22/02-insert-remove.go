// Chapter 22 example: adding and removing items.
// Run with: go run exercises/22/02-insert-remove.go

package main

import "fmt"

func main() {
	fruits := []string{"apple", "banana"}

	fruits = append(fruits, "cherry")
	fruits = append(fruits, "date")

	fruits = append([]string{"apricot"}, fruits...)

	fmt.Println(fruits) // [apricot apple banana cherry date]

	fruits = fruits[1:]
	fruits = fruits[:len(fruits)-1]

	fmt.Println(fruits) // [apple banana cherry]

	fruits = append(fruits[:1], fruits[2:]...)

	fmt.Println(fruits) // [apple cherry]
}
