package main

import (
	"net/http"
	"strings"
	"testing"
)

// A search copied with spaces around it must still find the snippet.
func TestSearchIgnoresSurroundingSpaces(t *testing.T) {
	srv := newTestServer(t)
	create(t, srv, "Deploy notes", "systemctl restart snipbox")

	code, body := get(t, srv, "/?q=%20%20deploy%20")
	if code != http.StatusOK {
		t.Fatalf("got status %d, want 200", code)
	}
	if !strings.Contains(body, "Deploy notes") {
		t.Fatalf("search for %q did not list %q", "  deploy ", "Deploy notes")
	}
}
