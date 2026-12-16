package main

// Chapter 18, Challenge. A regression test for the panic of Chapter 17:
// the home page with an empty result, with and without a search.

import (
	"net/http"
	"testing"
)

func TestHomeEmptyResult(t *testing.T) {
	srv := newTestServer(t)
	create(t, srv, "Hello", "hello world")
	for _, path := range []string{"/?q=nothing-matches", "/?q=%25"} {
		if code, _ := get(t, srv, path); code != http.StatusOK {
			t.Errorf("%s: got %d, want 200", path, code)
		}
	}
}
