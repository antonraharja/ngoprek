// Chapter 22 example: strings.Fields and strings.Split give back slices.
// Run with: go run exercises/22/05-from-text.go

package main

import (
	"fmt"
	"strings"
)

func main() {
	words := strings.Fields("go north   now")
	fmt.Println(len(words)) // 3
	for _, word := range words {
		fmt.Println(word)
	}

	parts := strings.Split("red,green,blue", ",")
	for i, part := range parts {
		fmt.Println(i, part)
	}
}
