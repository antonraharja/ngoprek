package main

import "fmt"

func main() {
	inventory := map[string]float64{
		"sword":  3.5,
		"shield": 5.0,
		"potion": 0.2,
		"map":    0.1,
		"coins":  0.05,
	}

	total := 0.0
	for _, weight := range inventory {
		total += weight
	}

	fmt.Printf("Total weight: %.2f\n", total)
}
