package main

import "fmt"

func main() {
	limit := 1000

	first := -1
	for i := 1; i <= 20; i++ {
		if i*i*i > limit {
			first = i
			break
		}
	}

	if first == -1 {
		fmt.Println("No number up to 20 has a cube over", limit)
	} else {
		fmt.Println(first, "cubed is", first*first*first)
	}
}
