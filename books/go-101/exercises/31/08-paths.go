// Chapter 31a example: the working directory, and building paths.
// Run with: go run exercises/31/08-paths.go

package main

import (
	"fmt"
	"os"
	"path/filepath"
)

func main() {
	dir, err := os.Getwd()
	if err != nil {
		fmt.Println("Error:", err)
		return
	}
	fmt.Println("Working directory:", dir)

	path := filepath.Join("exercises", "31", "poem.txt")
	fmt.Println("Path:", path)
	fmt.Println("Base:", filepath.Base(path))
	fmt.Println("Dir: ", filepath.Dir(path))
	fmt.Println("Ext: ", filepath.Ext(path))

	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("Error:", err)
		return
	}
	fmt.Println("Bytes:", len(data))
}
