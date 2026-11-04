package main

import "fmt"

func reverse(items []string) []string {
	result := []string{}
	for i := len(items) - 1; i >= 0; i-- {
		result = append(result, items[i])
	}
	return result
}

func main() {
	fruits := []string{"apple", "banana", "cherry"}
	fmt.Println(fruits) // [apple banana cherry]

	backwards := reverse(fruits)
	fmt.Println(backwards) // [cherry banana apple]
	fmt.Println(fruits)    // [apple banana cherry]

	fmt.Println(reverse([]string{})) // []
}
