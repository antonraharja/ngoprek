// Homework 32, problem 3: An upper-case filter. Solution.
//
// Run with: Get-Content exercises/31/poem.txt | go run exercises/32/homework/solutions/03-upper.go -n  (Windows)
//       or: cat exercises/31/poem.txt | go run exercises/32/homework/solutions/03-upper.go -n          (Ubuntu)

package main

import (
	"bufio"
	"flag"
	"fmt"
	"os"
	"strings"
)

func main() {
	numbers := flag.Bool("n", false, "number the lines")
	flag.Parse()

	scanner := bufio.NewScanner(os.Stdin)
	number := 0
	for scanner.Scan() {
		number++
		line := strings.ToUpper(scanner.Text())
		if *numbers {
			fmt.Printf("%3d  %s\n", number, line)
		} else {
			fmt.Println(line)
		}
	}

	err := scanner.Err()
	if err != nil {
		fmt.Fprintln(os.Stderr, "upper:", err)
		os.Exit(1)
	}
}
