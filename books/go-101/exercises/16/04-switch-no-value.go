// Chapter 16 example: switch with no value is a tidy if chain.
// Run with: go run exercises/16/04-switch-no-value.go

package main

import "fmt"

func main() {
	score := 73

	switch {
	case score >= 90:
		fmt.Println("Grade: A")
	case score >= 80:
		fmt.Println("Grade: B")
	case score >= 70:
		fmt.Println("Grade: C")
	case score >= 60:
		fmt.Println("Grade: D")
	default:
		fmt.Println("Grade: F")
	}
}
