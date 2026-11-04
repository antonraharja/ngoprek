// Chapter 18 example: a countdown with the condition-only for.
// Run with: go run exercises/18/02-countdown.go

package main

import "fmt"

func main() {
	count := 10
	for count > 0 {
		fmt.Println(count)
		count = count - 1
	}
	fmt.Println("Blast off!")
}
