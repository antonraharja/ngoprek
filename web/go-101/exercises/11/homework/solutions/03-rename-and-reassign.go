package main

import "fmt"

func main() {
	itemName := "Sword of Light"
	itemLevel := 12
	isEquipped := true

	fmt.Println("Before:", itemName, itemLevel, isEquipped)

	itemName = "Shield of Ages"
	itemLevel = 5
	isEquipped = false

	fmt.Println("After: ", itemName, itemLevel, isEquipped)
}
