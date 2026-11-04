// Chapter 24 example: the tools from this chapter, one after another.
// Run with: go run exercises/24/02-slice-tools.go

package main

import (
	"fmt"
	"slices"
	"strconv"
	"strings"
)

func byLength(a string, b string) int {
	return len(a) - len(b)
}

func countOf(items []string, value string) int {
	count := 0
	for _, item := range items {
		if item == value {
			count++
		}
	}
	return count
}

func main() {
	// Sorting and reversing.
	scores := []int{30, 12, 7, 24}
	slices.Sort(scores)
	fmt.Println(scores) // [7 12 24 30]
	slices.Reverse(scores)
	fmt.Println(scores) // [30 24 12 7]

	// Sorting your own way.
	words := []string{"banana", "fig", "apple", "kiwi"}
	slices.SortFunc(words, byLength)
	fmt.Println(words) // [fig kiwi apple banana]

	// Joining text, and numbers turned into text first.
	fruits := []string{"apple", "banana", "cherry", "banana"}
	fmt.Println(strings.Join(fruits, ", ")) // apple, banana, cherry, banana

	parts := []string{}
	for _, score := range scores {
		parts = append(parts, strconv.Itoa(score))
	}
	fmt.Println(strings.Join(parts, " ")) // 30 24 12 7

	// Copying.
	backup := make([]string, len(fruits))
	copy(backup, fruits)

	// Searching and counting.
	fmt.Println(slices.Index(fruits, "banana"))    // 1
	fmt.Println(slices.Index(fruits, "grape"))     // -1
	fmt.Println(slices.Contains(fruits, "cherry")) // true
	fmt.Println(countOf(fruits, "banana"))         // 2

	// Removing by value, then checking the copy did not change.
	i := slices.Index(fruits, "cherry")
	if i != -1 {
		fruits = append(fruits[:i], fruits[i+1:]...)
	}
	fmt.Println(fruits) // [apple banana banana]
	fmt.Println(backup) // [apple banana cherry banana]

	// Building a new slice with a loop.
	evens := []int{}
	for _, n := range []int{1, 2, 3, 4, 5} {
		if n%2 == 0 {
			evens = append(evens, n)
		}
	}
	fmt.Println(evens) // [2 4]
}
