// Chapter 18 example: continue skips to the next round.
// Run with: go run exercises/18/06-continue.go

package main

import "fmt"

func main() {
	for i := 1; i <= 10; i++ {
		if i%2 == 0 {
			continue // skip even numbers
		}
		fmt.Println(i)
	}
}
