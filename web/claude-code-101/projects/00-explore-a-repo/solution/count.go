package main

import (
	"bufio"
	"io"
	"strings"
	"unicode"
)

// Count reads text from r and returns how often each word occurs.
// A word is a run of letters, digits and apostrophes. Words are
// lowercased, so "The" and "the" are the same word.
func Count(r io.Reader) (map[string]int, error) {
	counts := map[string]int{}
	br := bufio.NewReader(r)
	var word strings.Builder
	for {
		ch, _, err := br.ReadRune()
		if err == io.EOF {
			break
		}
		if err != nil {
			return nil, err
		}
		if unicode.IsLetter(ch) || unicode.IsDigit(ch) || ch == '\'' {
			word.WriteRune(unicode.ToLower(ch))
			continue
		}
		// Any other character ends the current word.
		if word.Len() > 0 {
			counts[word.String()]++
			word.Reset()
		}
	}
	// The input may end in the middle of a word, with no separator after it.
	if word.Len() > 0 {
		counts[word.String()]++
	}
	return counts, nil
}
