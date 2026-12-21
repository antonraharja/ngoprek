// Homework 31a, challenge: A folder report. Solution.
//
// Run with: go run exercises/31/homework/solutions/04-folder-report.go

package main

import (
	"fmt"
	"io/fs"
	"path/filepath"
)

func main() {
	root := filepath.Join("exercises", "31", "sample")
	files := 0
	var total int64
	largestPath := ""
	var largestSize int64

	err := filepath.WalkDir(root, func(path string, d fs.DirEntry, err error) error {
		if err != nil {
			return err
		}
		if d.IsDir() {
			return nil
		}

		info, err := d.Info()
		if err != nil {
			return err
		}
		files++
		total += info.Size()
		if largestPath == "" || info.Size() > largestSize {
			largestPath = path
			largestSize = info.Size()
		}
		return nil
	})
	if err != nil {
		fmt.Println("Error:", err)
		return
	}

	fmt.Println("Files:  ", files)
	fmt.Println("Total:  ", total, "bytes")
	if files > 0 {
		fmt.Printf("Largest: %s (%d bytes)\n", largestPath, largestSize)
	}
}
