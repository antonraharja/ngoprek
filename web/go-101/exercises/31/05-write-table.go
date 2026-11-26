// Chapter 31 example: writing a file piece by piece with a bufio.Writer.
// It writes table.txt in the folder you run it from.
// Run with: go run exercises/31/05-write-table.go

package main

import (
	"bufio"
	"fmt"
	"os"
)

func writeTable(name string, n int) error {
	f, err := os.Create(name)
	if err != nil {
		return err
	}
	defer f.Close()

	w := bufio.NewWriter(f)
	for i := 1; i <= 10; i++ {
		fmt.Fprintf(w, "%2d x %d = %3d\n", i, n, i*n)
	}

	err = w.Flush()
	if err != nil {
		return err
	}
	return f.Close()
}

func main() {
	err := writeTable("table.txt", 7)
	if err != nil {
		fmt.Println("Error:", err)
		return
	}
	fmt.Println("Wrote table.txt")
}
