// Chapter 13 example: converting between int and float64.
// Run with: go run exercises/13/04-conversions.go

package main

import "fmt"

func main() {
	level := 7
	bonus := 1.5
	fmt.Println(float64(level) * bonus) // 10.5

	total := 7
	count := 2
	fmt.Println(total / count)                   // 3
	fmt.Println(float64(total) / float64(count)) // 3.5

	price := 3.99
	fmt.Println(int(price)) // 3
}
