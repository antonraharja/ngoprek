package main

import "fmt"

func main() {
	games := []string{"Minecraft", "Terraria", "Stardew Valley", "Hades", "Tetris"}

	for i, name := range games {
		fmt.Printf("%d. %s\n", i+1, name)
	}
}
