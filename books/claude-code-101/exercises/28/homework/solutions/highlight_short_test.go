// Solution to Chapter 28, Problem 3. Copy into the audit repository after
// the fix for finding 1 and run: go test -run TestHighlightShort -v ./...
package main

import (
	"html/template"
	"strings"
	"testing"
)

// highlightShort escapes the title, then marks the escaped query in it.
func highlightShort(title, q string) template.HTML {
	t := template.HTMLEscapeString(title)
	eq := template.HTMLEscapeString(q)
	return template.HTML(strings.ReplaceAll(t, eq, "<mark>"+eq+"</mark>"))
}

func TestHighlightShort(t *testing.T) {
	cases := []struct{ title, q string }{
		{"Tom & Jerry", "amp"},
		{"a < b", "lt"},
		{"<script>alert(1)</script>", "script"},
	}
	for _, c := range cases {
		t.Logf("title=%q q=%q\n  short: %s\n  fixed: %s", c.title, c.q, highlightShort(c.title, c.q), highlight(c.title, c.q))
	}
}
