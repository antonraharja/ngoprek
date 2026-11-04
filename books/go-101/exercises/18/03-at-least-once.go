// Chapter 18 example: a bare for with break at the end runs the body at
// least once.
// Run with: go run exercises/18/03-at-least-once.go

package main

import "fmt"

func main() {
	count := 1
	for {
		fmt.Println(count)
		count++
		if count > 5 {
			break
		}
	}
}
