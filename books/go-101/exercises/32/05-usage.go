// Chapter 32 example: flags and names together, with a usage message of our own.
// Run with: go run exercises/32/05-usage.go -shout Keiko Arif

package main

import (
	"flag"
	"fmt"
	"os"
	"strings"
)

func usage() {
	fmt.Fprintln(os.Stderr, "usage: greet [flags] NAME...")
	fmt.Fprintln(os.Stderr, "Greets each NAME. Flags:")
	flag.PrintDefaults()
}

func main() {
	flag.Usage = usage
	shout := flag.Bool("shout", false, "greet in capital letters")
	flag.Parse()

	if flag.NArg() == 0 {
		usage()
		os.Exit(2)
	}

	for _, name := range flag.Args() {
		greeting := fmt.Sprintf("Hello, %s!", name)
		if *shout {
			greeting = strings.ToUpper(greeting)
		}
		fmt.Println(greeting)
	}
}
