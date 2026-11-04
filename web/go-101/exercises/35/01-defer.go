// Chapter 35 example: defer runs a call when the function ends.
// Run with: go run exercises/35/01-defer.go

package main

import "fmt"

func check(n int) {
	fmt.Println("Start")
	defer fmt.Println("End")

	if n < 0 {
		fmt.Println("Negative, so return early")
		return
	}
	fmt.Println("Not negative")
}

func main() {
	check(5)
	check(-5)
}
