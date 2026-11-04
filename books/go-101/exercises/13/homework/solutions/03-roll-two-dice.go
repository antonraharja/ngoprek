package main

import (
	"fmt"
	"math/rand"
)

func main() {
	die1 := rand.Intn(6) + 1
	die2 := rand.Intn(6) + 1
	total := die1 + die2

	fmt.Println("Die 1:", die1)
	fmt.Println("Die 2:", die2)
	fmt.Println("Total:", total)
}
