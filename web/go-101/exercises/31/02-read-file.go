// Chapter 31 example: reading a whole file with os.ReadFile.
// Run with: go run exercises/31/02-read-file.go

package main

import (
	"fmt"
	"os"
)

func main() {
	data, err := os.ReadFile("exercises/31/poem.txt")
	if err != nil {
		fmt.Println("Error:", err)
		return
	}

	fmt.Println("Bytes read:", len(data))
	fmt.Print(string(data))

	// Try this: change the file name to poem.tx, and run it again.
}
