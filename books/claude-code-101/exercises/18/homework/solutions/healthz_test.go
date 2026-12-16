package main

// Chapter 18, Problem 3. Copy into the Snipbox directory.

import (
	"net/http"
	"strings"
	"testing"
)

func TestHealthz(t *testing.T) {
	srv := newTestServer(t)
	code, body := get(t, srv, "/healthz")
	if code != http.StatusOK || body != "ok\n" {
		t.Fatalf("got %d %q, want 200 \"ok\\n\"", code, body)
	}
}

func TestNewSnippetForm(t *testing.T) {
	srv := newTestServer(t)
	code, body := get(t, srv, "/snippets/new")
	if code != http.StatusOK {
		t.Fatalf("got %d, want 200", code)
	}
	for _, want := range []string{`action="/snippets"`, `name="title"`, `name="body"`} {
		if !strings.Contains(body, want) {
			t.Errorf("form does not contain %s", want)
		}
	}
}
