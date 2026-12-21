// Chapter 22 example: two slice variables can share the same items.
// Run with: go run exercises/22/03-sharing.go

package main

import "fmt"

func doubleAll(numbers []int) {
	for i := range numbers {
		numbers[i] = numbers[i] * 2
	}
}

func addBonusWrong(numbers []int) {
	numbers = append(numbers, 100)
}

func addBonus(numbers []int) []int {
	return append(numbers, 100)
}

func main() {
	a := []int{1, 2, 3}
	b := a
	b[0] = 99
	fmt.Println(a[0]) // 99, the change shows through a too

	c := make([]int, len(a))
	copy(c, a)
	c[0] = 0
	fmt.Println(a[0]) // 99, a real copy leaves a unchanged
	fmt.Println(c[0]) // 0

	scores := []int{10, 20}
	doubleAll(scores)
	fmt.Println(scores) // [20 40]

	addBonusWrong(scores)
	fmt.Println(scores) // [20 40]

	scores = addBonus(scores)
	fmt.Println(scores) // [20 40 100]

	// Removing from the middle moves items within the shared storage.
	fruits := []string{"apple", "banana", "cherry"}
	other := fruits

	fruits = append(fruits[:1], fruits[2:]...)
	fmt.Println(fruits) // [apple cherry]
	fmt.Println(other)  // [apple cherry cherry]
}
