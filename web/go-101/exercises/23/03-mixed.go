// Chapter 23 example: two maps with the same keys. One holds a slice for each
// quest, and the other holds a number for each quest.
// Run with: go run exercises/23/03-mixed.go

package main

import "fmt"

func main() {
	questSteps := map[string][]string{
		"Healer's Errand": {
			"Speak to the elder",
			"Collect 5 herbs",
			"Return to camp",
		},
	}
	questRewards := map[string]int{
		"Healer's Errand": 50,
	}

	name := "Healer's Errand"

	fmt.Println(name)                  // Healer's Errand
	fmt.Println(questRewards[name])    // 50
	fmt.Println(questSteps[name][0])   // Speak to the elder
	fmt.Println(len(questSteps[name])) // 3

	for i, step := range questSteps[name] {
		fmt.Printf("%d. %s\n", i+1, step)
	}
}
