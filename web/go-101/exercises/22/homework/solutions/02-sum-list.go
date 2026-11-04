package main

import "fmt"

func main() {
	scores := []int{12, 7, 24, 9, 30}

	total := 0
	for _, score := range scores {
		total += score
	}

	fmt.Println("Total:", total)
}
