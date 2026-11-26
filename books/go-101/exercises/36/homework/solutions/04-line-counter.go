package main

import (
	"fmt"
	"os"
	"strings"
	"sync"
)

// countLines returns how many lines the file has.
func countLines(path string) (int, error) {
	data, err := os.ReadFile(path)
	if err != nil {
		return 0, err
	}
	return strings.Count(string(data), "\n"), nil
}

// result holds the answer for one file.
type result struct {
	lines int
	err   error
}

func main() {
	files := []string{
		"exercises/36/01-one-after-another.go",
		"exercises/36/04-waitgroup.go",
		"exercises/36/07-one-slot-each.go",
		"exercises/36/missing.go",
	}

	results := make([]result, len(files))

	var wg sync.WaitGroup
	for i, path := range files {
		wg.Go(func() {
			n, err := countLines(path)
			results[i] = result{lines: n, err: err}
		})
	}
	wg.Wait()

	total := 0
	for i, path := range files {
		r := results[i]
		if r.err != nil {
			fmt.Printf("%s: %v\n", path, r.err)
			continue
		}
		fmt.Printf("%s: %d lines\n", path, r.lines)
		total += r.lines
	}
	fmt.Println("Total:", total, "lines")
}
