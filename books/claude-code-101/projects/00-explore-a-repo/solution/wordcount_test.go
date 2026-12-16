package main

import (
	"maps"
	"slices"
	"strings"
	"testing"
)

func TestCount(t *testing.T) {
	tests := []struct {
		name string
		in   string
		want map[string]int
	}{
		{"empty", "", map[string]int{}},
		{"one line", "the cat sat\n", map[string]int{"the": 1, "cat": 1, "sat": 1}},
		{"case", "The the THE\n", map[string]int{"the": 3}},
		{"punctuation", "Stop. Go, go!\n", map[string]int{"stop": 1, "go": 2}},
		{"apostrophe", "don't stop\n", map[string]int{"don't": 1, "stop": 1}},
		{"several lines", "a b\nb c\n", map[string]int{"a": 1, "b": 2, "c": 1}},
		{"no newline at end", "the cat saw the dog", map[string]int{"the": 2, "cat": 1, "saw": 1, "dog": 1}},
	}
	for _, tt := range tests {
		t.Run(tt.name, func(t *testing.T) {
			got, err := Count(strings.NewReader(tt.in))
			if err != nil {
				t.Fatal(err)
			}
			if !maps.Equal(got, tt.want) {
				t.Errorf("Count(%q) = %v, want %v", tt.in, got, tt.want)
			}
		})
	}
}

func TestTop(t *testing.T) {
	counts := map[string]int{"b": 2, "a": 2, "c": 5, "d": 1}
	got := Top(counts, 3)
	want := []Entry{{"c", 5}, {"a", 2}, {"b", 2}}
	if !slices.Equal(got, want) {
		t.Errorf("Top = %v, want %v", got, want)
	}
	if all := Top(counts, 0); len(all) != 4 {
		t.Errorf("Top(n=0) returned %d entries, want 4", len(all))
	}
}
