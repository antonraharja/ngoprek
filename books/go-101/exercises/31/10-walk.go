// Chapter 31a example: visiting every file under a folder with filepath.WalkDir.
// Run with: go run exercises/31/10-walk.go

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

	err := filepath.WalkDir(root, func(path string, d fs.DirEntry, err error) error {
		if err != nil {
			return err
		}
		if d.IsDir() {
			fmt.Println("[folder]", path)
			return nil
		}

		info, err := d.Info()
		if err != nil {
			return err
		}
		fmt.Printf("%8d %s\n", info.Size(), path)
		files++
		total += info.Size()
		return nil
	})
	if err != nil {
		fmt.Println("Error:", err)
		return
	}

	fmt.Printf("%d files, %d bytes\n", files, total)
}
