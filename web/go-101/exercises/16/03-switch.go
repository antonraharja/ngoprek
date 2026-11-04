// Chapter 16 example: switch compares one value with each case.
// Run with: go run exercises/16/03-switch.go

package main

import "fmt"

func main() {
	class := "Mage"

	switch class {
	case "Warrior":
		fmt.Println("Starts with a sword.")
	case "Mage":
		fmt.Println("Starts with a staff.")
	case "Rogue", "Thief":
		fmt.Println("Starts with a dagger.")
	default:
		fmt.Println("Starts with nothing.")
	}

	// Try changing class to "Warrior", "Thief", and "Cook" and run each time.
}
