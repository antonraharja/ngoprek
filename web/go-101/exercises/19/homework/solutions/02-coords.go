package main

import "fmt"

func main() {
	for x := 1; x <= 3; x++ {
		for y := 1; y <= 3; y++ {
			fmt.Printf("(%d, %d)\n", x, y)
		}
	}
}
