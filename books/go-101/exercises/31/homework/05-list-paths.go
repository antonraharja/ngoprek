// Homework 31a, problem 1: Full paths in a folder.
//
// List the folder exercises/31/sample with os.ReadDir. For each entry, build
// its full path with filepath.Join(folder, entry.Name()). Print a file as its
// path and its extension, and a folder as its path and "is a folder":
//
//	exercises/31/sample/readme.txt (.txt)
//	exercises/31/sample/recipes is a folder
//
// Then print how many files and folders there were, as "Files: 2, folders: 1".
//
// You will need to add "os" to the imports.
//
// Run with: go run exercises/31/homework/05-list-paths.go

package main

import (
	"fmt"
	"path/filepath"
)

func main() {
	folder := filepath.Join("exercises", "31", "sample")

	// TODO: read the folder and print each entry, in place of this line:
	fmt.Println("TODO: list", folder)
}
