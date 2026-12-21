// Homework 31a, problem 1: Full paths in a folder. Solution.
//
// Run with: go run exercises/31/homework/solutions/05-list-paths.go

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

	files := 0
	folders := 0
	for _, entry := range entries {
		path := filepath.Join(folder, entry.Name())
		if entry.IsDir() {
			fmt.Println(path, "is a folder")
			folders++
		} else {
			fmt.Printf("%s (%s)\n", path, filepath.Ext(path))
			files++
		}
	}
	fmt.Printf("Files: %d, folders: %d\n", files, folders)
}
