// Part 3 mini-project: Character Sheet -- finished version.
//
// Run with: go run projects/02-character-sheet/finished.go

package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
	"strings"
)

func main() {
	reader := bufio.NewReader(os.Stdin)

	fmt.Print("Name:  ")
	text, _ := reader.ReadString('\n')
	name := strings.TrimSpace(text)

	fmt.Print("Class: ")
	text, _ = reader.ReadString('\n')
	class := strings.TrimSpace(text)

	fmt.Print("Level: ")
	text, _ = reader.ReadString('\n')
	level, _ := strconv.Atoi(strings.TrimSpace(text))

	fmt.Print("HP:    ")
	text, _ = reader.ReadString('\n')
	hp, _ := strconv.Atoi(strings.TrimSpace(text))

	fmt.Print("MP:    ")
	text, _ = reader.ReadString('\n')
	mp, _ := strconv.Atoi(strings.TrimSpace(text))

	power := hp + mp*2 + level*10

	border := "+" + strings.Repeat("-", 38) + "+"

	fmt.Println(border)
	fmt.Println("| CHARACTER SHEET" + strings.Repeat(" ", 22) + "|")
	fmt.Println(border)
	fmt.Printf("| Name : %s\n", name)
	fmt.Printf("| Class: %s\n", class)
	fmt.Printf("| Level: %d\n", level)
	fmt.Printf("| HP   : %d\n", hp)
	fmt.Printf("| MP   : %d\n", mp)
	fmt.Printf("| Power: %d\n", power)
	fmt.Println(border)
}
