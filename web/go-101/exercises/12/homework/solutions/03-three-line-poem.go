package main

import "fmt"

func main() {
	fmt.Println("Code is poetry,\nbugs are typos,\nfix them and ship.")
	// One call still produced three lines because the string itself contains
	// two \n characters, and each one starts a new line in the terminal.
}
