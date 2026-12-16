package main

import (
	"cmp"
	"slices"
)

// Entry is one word and how often it occurs.
type Entry struct {
	Word  string
	Count int
}

// Top returns the n most frequent words, most frequent first. Words with
// the same count are in alphabetical order. n == 0 returns all words.
func Top(counts map[string]int, n int) []Entry {
	entries := make([]Entry, 0, len(counts))
	for w, c := range counts {
		entries = append(entries, Entry{Word: w, Count: c})
	}
	slices.SortFunc(entries, func(a, b Entry) int {
		if a.Count != b.Count {
			return cmp.Compare(b.Count, a.Count)
		}
		return cmp.Compare(a.Word, b.Word)
	})
	if n > 0 && n < len(entries) {
		entries = entries[:n]
	}
	return entries
}
