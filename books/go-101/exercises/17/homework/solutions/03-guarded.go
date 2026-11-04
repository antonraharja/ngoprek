package main

import "fmt"

func main() {
	total := 90
	count := 0 // try 3 and 10 too

	if count > 0 && total/count > 20 {
		average := float64(total) / float64(count)
		fmt.Printf("High average: %.2f\n", average)
	} else {
		fmt.Println("no high average")
	}
}
