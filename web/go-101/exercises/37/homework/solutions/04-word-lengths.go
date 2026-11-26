package main

import (
	"fmt"
	"strings"
)

// wordLength is one word and how many letters it has.
type wordLength struct {
	word   string
	length int
}

// words sends each word of text on out, then closes out.
func words(text string, out chan<- string) {
	for _, w := range strings.Fields(text) {
		out <- w
	}
	close(out)
}

// lengths receives words from in, and sends each with its length to out.
func lengths(in <-chan string, out chan<- wordLength) {
	for w := range in {
		out <- wordLength{word: w, length: len(w)}
	}
	close(out)
}

func main() {
	text := "goroutines send values over channels to each other"

	wordsCh := make(chan string)
	lengthsCh := make(chan wordLength)

	go words(text, wordsCh)
	go lengths(wordsCh, lengthsCh)

	longest := wordLength{}
	for wl := range lengthsCh {
		fmt.Println(wl.word, wl.length)
		if wl.length > longest.length {
			longest = wl
		}
	}
	fmt.Println("Longest:", longest.word)
}
