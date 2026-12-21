// Chapter 31a example: function literals, functions with no name written where
// they are used.
// Run with: go run exercises/31/11-function-literal.go

package main

import "fmt"

// applyToAll calls change on every number and returns the results.
func applyToAll(numbers []int, change func(int) int) []int {
	results := []int{}
	for _, n := range numbers {
		results = append(results, change(n))
	}
	return results
}

func main() {
	// A function literal stored in a variable.
	double := func(n int) int {
		return n * 2
	}
	fmt.Println(double(4))

	numbers := []int{1, 2, 3}

	// Passing the variable to another function.
	fmt.Println(applyToAll(numbers, double))

	// Writing the literal right where it is passed.
	fmt.Println(applyToAll(numbers, func(n int) int {
		return n + 10
	}))

	// A literal can use and change the variables around it.
	count := 0
	addOne := func() {
		count++
	}
	addOne()
	addOne()
	addOne()
	fmt.Println("count:", count)
}
