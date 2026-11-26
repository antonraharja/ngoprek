// Chapter 31 example: writing a whole file with os.WriteFile.
// It writes greeting.txt in the folder you run it from.
// Run with: go run exercises/31/03-write-file.go

package main

import (
	"fmt"
	"os"
)

func main() {
	text := "Hello from Go!\nThis file was written by a program.\n"

	err := os.WriteFile("greeting.txt", []byte(text), 0644)
	if err != nil {
		fmt.Println("Error:", err)
		return
	}
	fmt.Println("Wrote greeting.txt")

	data, err := os.ReadFile("greeting.txt")
	if err != nil {
		fmt.Println("Error:", err)
		return
	}
	fmt.Print(string(data))
}
