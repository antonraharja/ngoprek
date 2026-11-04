// Part 3 mini-project: Character Sheet -- starter.
//
// Finish this file so it prints a formatted character sheet at the end.
// See the chapter page (project-02-character-sheet.html) for the full spec.
//
// As it is, the file reads a name and prints one placeholder line. When
// you start reading numbers, add "strconv" to the import list.
//
// Run with: go run projects/02-character-sheet/starter.go

package main

import (
	"bufio"
	"fmt"
	"os"
	"strings"
)

func main() {
	reader := bufio.NewReader(os.Stdin)

	// The name prompt is done for you. Copy its shape for the others.
	fmt.Print("Name:  ")
	text, _ := reader.ReadString('\n')
	name := strings.TrimSpace(text)

	// TODO: prompt for class (text). text already exists, so this read
	// uses = rather than :=
	//   text, _ = reader.ReadString('\n')

	// TODO: prompt for level (whole number), using strconv.Atoi.

	// TODO: prompt for hp (whole number).

	// TODO: prompt for mp (whole number).

	// TODO: compute power := hp + mp*2 + level*10

	// TODO: print the character sheet. Use fmt.Printf for the labelled
	// lines and strings.Repeat for the borders. Replace this placeholder
	// line with those calls:
	fmt.Println("TODO: replace this line", name)
}
