// Chapter 26 example: a struct keeps one quest's values together, and a map of
// structs replaces two maps that could drift out of step.
// Run with: go run exercises/26/01-quest.go

package main

import "fmt"

type quest struct {
	name   string
	reward int
	steps  []string
}

func main() {
	errand := quest{
		name:   "Healer's Errand",
		reward: 50,
		steps:  []string{"Speak to the elder", "Collect 5 herbs", "Return to camp"},
	}

	fmt.Println(errand.reward)     // 50
	fmt.Println(errand.steps[0])   // Speak to the elder
	fmt.Println(len(errand.steps)) // 3

	errand.reward = 60
	fmt.Println(errand.reward) // 60

	// Fields left out of the literal get their zero values.
	blank := quest{name: "Unwritten"}
	fmt.Printf("%q %d %d\n", blank.name, blank.reward, len(blank.steps))

	// One map, one struct per quest.
	quests := map[string]quest{
		"Healer's Errand": errand,
		"Lost Cat":        {name: "Lost Cat", reward: 5, steps: []string{"Find the cat"}},
	}
	fmt.Println(quests["Lost Cat"].reward) // 5
}
