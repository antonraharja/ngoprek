package main

// Chapter 18, Problem 1. Copy into the Snipbox directory. Uses the
// helpers newTestServer and create from handlers_test.go.

import (
	"net/http"
	"strings"
	"testing"
)

func TestBodyLengthLimit(t *testing.T) {
	srv := newTestServer(t)
	tests := []struct {
		name string
		body string
		want int
	}{
		{"at the limit", strings.Repeat("a", maxBody), http.StatusSeeOther},
		{"one over", strings.Repeat("a", maxBody+1), http.StatusUnprocessableEntity},
		// Characters, not bytes: 20000 two-byte characters are allowed.
		{"multibyte at the limit", strings.Repeat("é", maxBody), http.StatusSeeOther},
	}
	for _, tt := range tests {
		t.Run(tt.name, func(t *testing.T) {
			res := create(t, srv, "limit", tt.body)
			if res.StatusCode != tt.want {
				t.Errorf("got %d, want %d", res.StatusCode, tt.want)
			}
		})
	}
}
