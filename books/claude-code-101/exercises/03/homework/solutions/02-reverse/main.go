// Command reverse prints the lines of standard input in reverse order.
package main

import (
	"bufio"
	"fmt"
	"os"
	"slices"
)

func main() {
	var lines []string
	sc := bufio.NewScanner(os.Stdin)
	for sc.Scan() {
		lines = append(lines, sc.Text())
	}
	if err := sc.Err(); err != nil {
		fmt.Fprintln(os.Stderr, "reverse:", err)
		os.Exit(1)
	}
	slices.Reverse(lines)
	for _, line := range lines {
		fmt.Println(line)
	}
}
