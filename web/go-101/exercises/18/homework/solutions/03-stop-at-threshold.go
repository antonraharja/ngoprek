package main

import "fmt"

func main() {
	i := 1
	total := 0

	for {
		total += i
		if total > 100 {
			break
		}
		i++
	}

	fmt.Printf("Stopped at i = %d with total = %d\n", i, total)
}
