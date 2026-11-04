// Chapter 18 example: break out of a bare for.
// Run with: go run exercises/18/05-break.go

package main

import "fmt"

func main() {
	n := 1
	for {
		if n*n > 100 {
			break
		}
		n++
	}
	fmt.Println("First number whose square is over 100 is", n)
}
