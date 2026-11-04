package main

import "fmt"

func main() {
	total := 0
	evens := 0
	hasNine := false

	for i := 1; i <= 20; i++ {
		total += i
		if i%2 == 0 {
			evens++
		}
		if i%9 == 0 {
			hasNine = true
		}
	}

	fmt.Println("total", total)
	fmt.Println("evens", evens)
	fmt.Println("divisible by 9", hasNine)
}
