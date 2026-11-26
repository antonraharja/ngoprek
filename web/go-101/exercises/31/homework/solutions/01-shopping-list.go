// Homework 31, problem 1: A shopping list file. Solution.
//
// Run with: go run exercises/31/homework/solutions/01-shopping-list.go

package main

import (
	"bufio"
	"fmt"
	"os"
)

func writeList(name string, items []string) error {
	f, err := os.Create(name)
	if err != nil {
		return err
	}
	defer f.Close()

	w := bufio.NewWriter(f)
	for i, item := range items {
		fmt.Fprintf(w, "%d. %s\n", i+1, item)
	}

	err = w.Flush()
	if err != nil {
		return err
	}
	return f.Close()
}

func main() {
	items := []string{"rice", "eggs", "tea", "bananas"}

	err := writeList("shopping.txt", items)
	if err != nil {
		fmt.Println("Error:", err)
		return
	}

	data, err := os.ReadFile("shopping.txt")
	if err != nil {
		fmt.Println("Error:", err)
		return
	}
	fmt.Print(string(data))
}
