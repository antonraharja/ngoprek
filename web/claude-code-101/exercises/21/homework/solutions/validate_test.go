// validate_test.go: unit tests for validateSnippet (Chapter 21, Problem 3).
// Copy next to the handlers.go of this folder.
package main

import (
	"strings"
	"testing"
)

func TestValidateSnippet(t *testing.T) {
	tests := []struct {
		name, title, body string
		want              int
	}{
		{"valid", "t", "b", 0},
		{"empty title", "", "b", 1},
		{"blank body", "t", " \n\t", 1},
		{"both wrong", "", "", 2},
		{"title at limit", strings.Repeat("é", maxTitle), "b", 0},
		{"title over limit", strings.Repeat("é", maxTitle+1), "b", 1},
		{"body over limit", "t", strings.Repeat("a", maxBody+1), 1},
	}
	for _, tt := range tests {
		t.Run(tt.name, func(t *testing.T) {
			if got := validateSnippet(tt.title, tt.body); len(got) != tt.want {
				t.Errorf("got %q, want %d problems", got, tt.want)
			}
		})
	}
}
