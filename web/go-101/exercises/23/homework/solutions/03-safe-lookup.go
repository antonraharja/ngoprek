package main

import "fmt"

func lookup(player map[string]string, key string) string {
	value, ok := player[key]
	if !ok {
		return "(not found)"
	}
	return value
}

func main() {
	player := map[string]string{"name": "Keiko", "class": "Mage"}

	fmt.Println(lookup(player, "name"))  // Keiko
	fmt.Println(lookup(player, "email")) // (not found)

	key := "class"
	fmt.Println(lookup(player, key)) // Mage
}
