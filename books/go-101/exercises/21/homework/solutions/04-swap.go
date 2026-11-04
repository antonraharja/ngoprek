package main

import "fmt"

func swap(a int, b int) (int, int) {
	return b, a
}

func main() {
	x := 1
	y := 2

	fmt.Printf("Before: x=%d y=%d\n", x, y)
	x, y = swap(x, y)
	fmt.Printf("After:  x=%d y=%d\n", x, y)
}
