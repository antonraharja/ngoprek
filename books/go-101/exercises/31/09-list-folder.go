// Chapter 31a example: listing what is in one folder with os.ReadDir.
// Run with: go run exercises/31/09-list-folder.go

package main

import (
	"fmt"
	"os"
	"path/filepath"
)

func main() {
	folder := filepath.Join("exercises", "31", "sample")

	entries, err := os.ReadDir(folder)
	if err != nil {
		fmt.Println("Error:", err)
		return
	}

	for _, entry := range entries {
		if entry.IsDir() {
			fmt.Println("[folder]", entry.Name())
		} else {
			fmt.Println("        ", entry.Name())
		}
	}
}
