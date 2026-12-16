package main

// Chapter 18, Problem 2. A stronger version of TestBodyIsEscaped.
// Replace the function of the same name in handlers_test.go with it.

import (
	"net/http"
	"strings"
	"testing"
)

func TestBodyIsEscaped(t *testing.T) {
	srv := newTestServer(t)
	res := create(t, srv, "xss", "<script>alert(1)</script>")
	code, body := get(t, srv, res.Header.Get("Location"))
	if code != http.StatusOK {
		t.Fatalf("got status %d, want 200", code)
	}
	if strings.Contains(body, "<script>alert(1)") {
		t.Error("snippet body was not escaped")
	}
	if !strings.Contains(body, "&lt;script&gt;alert(1)&lt;/script&gt;") {
		t.Error("escaped snippet body not found on the page")
	}
}
