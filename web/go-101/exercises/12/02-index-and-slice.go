// Chapter 12 example: indexing and slicing a string.
// Run with: go run exercises/12/02-index-and-slice.go

package main

import "fmt"

func main() {
	word := "dragon"

	fmt.Println(word[0])   // 100, the byte for d
	fmt.Println(word[0:3]) // dra
	fmt.Println(word[3:])  // gon

	// Try printing just the first letter, then just the last letter,
	// each as text. Use slicing and len(word).
}
