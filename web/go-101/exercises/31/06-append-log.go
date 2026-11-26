// Chapter 31 example: adding a line to the end of a file. Each run adds one.
// It writes log.txt in the folder you run it from.
// Run with: go run exercises/31/06-append-log.go

package main

import (
	"fmt"
	"os"
)

func appendLine(name string, line string) error {
	f, err := os.OpenFile(name, os.O_APPEND|os.O_CREATE|os.O_WRONLY, 0644)
	if err != nil {
		return err
	}
	defer f.Close()

	_, err = fmt.Fprintln(f, line)
	if err != nil {
		return err
	}
	return f.Close()
}

func main() {
	err := appendLine("log.txt", "The program ran.")
	if err != nil {
		fmt.Println("Error:", err)
		return
	}

	data, err := os.ReadFile("log.txt")
	if err != nil {
		fmt.Println("Error:", err)
		return
	}
	fmt.Print(string(data))
}
