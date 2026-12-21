// Homework 32, challenge: A search tool. Solution.
//
// Build with: go build -o search.exe exercises/32/homework/solutions/04-search.go  (Windows)
//         or: go build -o search exercises/32/homework/solutions/04-search.go      (Ubuntu)
// Run with:   go run exercises/32/homework/solutions/04-search.go -i the exercises/31/poem.txt

package main

import (
	"bufio"
	"flag"
	"fmt"
	"os"
	"strings"
)

var ignoreCase = flag.Bool("i", false, "ignore upper and lower case")

func usage() {
	fmt.Fprintln(os.Stderr, "usage: search [-i] WORD [FILE...]")
	fmt.Fprintln(os.Stderr, "Prints the lines that contain WORD. With no FILE, reads standard input.")
	flag.PrintDefaults()
}

// matches reports whether line contains word.
func matches(line string, word string) bool {
	if *ignoreCase {
		return strings.Contains(strings.ToLower(line), strings.ToLower(word))
	}
	return strings.Contains(line, word)
}

// search prints the matching lines of f, each starting with prefix, and
// returns how many lines matched.
func search(f *os.File, word string, prefix string) (int, error) {
	found := 0
	number := 0
	scanner := bufio.NewScanner(f)
	for scanner.Scan() {
		number++
		line := scanner.Text()
		if matches(line, word) {
			fmt.Printf("%s%d: %s\n", prefix, number, line)
			found++
		}
	}
	return found, scanner.Err()
}

func searchFile(name string, word string) (int, error) {
	f, err := os.Open(name)
	if err != nil {
		return 0, err
	}
	defer f.Close()

	return search(f, word, name+":")
}

func main() {
	flag.Usage = usage
	flag.Parse()

	if flag.NArg() == 0 {
		usage()
		os.Exit(2)
	}
	word := flag.Arg(0)
	files := flag.Args()[1:]

	if len(files) == 0 {
		found, err := search(os.Stdin, word, "")
		if err != nil {
			fmt.Fprintln(os.Stderr, "search:", err)
			os.Exit(2)
		}
		if found == 0 {
			os.Exit(1)
		}
		return
	}

	total := 0
	failed := false
	for _, name := range files {
		found, err := searchFile(name, word)
		if err != nil {
			fmt.Fprintln(os.Stderr, "search:", err)
			failed = true
			continue
		}
		total += found
	}

	if failed {
		os.Exit(2)
	}
	if total == 0 {
		os.Exit(1)
	}
}
