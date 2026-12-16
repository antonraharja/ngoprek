// Command wordcount counts the words in files or standard input and
// prints them, most frequent first.
//
//	wordcount notes.txt draft.txt
//	cat notes.txt | wordcount -top 5
package main

import (
	"flag"
	"fmt"
	"io"
	"os"
)

func main() {
	top := flag.Int("top", 0, "print only the N most frequent words (0 prints all)")
	flag.Parse()

	if *top < 0 {
		fmt.Fprintln(os.Stderr, "wordcount: -top must not be negative")
		os.Exit(2)
	}

	total := map[string]int{}
	if flag.NArg() == 0 {
		if err := add(total, os.Stdin); err != nil {
			fmt.Fprintln(os.Stderr, "wordcount:", err)
			os.Exit(1)
		}
	}
	for _, name := range flag.Args() {
		if err := addFile(total, name); err != nil {
			fmt.Fprintln(os.Stderr, "wordcount:", err)
			os.Exit(1)
		}
	}

	for _, e := range Top(total, *top) {
		fmt.Printf("%6d %s\n", e.Count, e.Word)
	}
}

func addFile(total map[string]int, name string) error {
	f, err := os.Open(name)
	if err != nil {
		return err
	}
	defer f.Close()
	return add(total, f)
}

func add(total map[string]int, r io.Reader) error {
	counts, err := Count(r)
	if err != nil {
		return err
	}
	for w, n := range counts {
		total[w] += n
	}
	return nil
}
