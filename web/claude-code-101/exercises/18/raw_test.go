package main

// Chapter 18: the test written first for GET /snippets/{id}/raw.
// It uses the helpers newTestServer and create from handlers_test.go.
// The reference copy in projects/03-snipbox-v1/finished checks the raw
// view inside TestCreateAndView instead.

import (
	"io"
	"net/http"
	"testing"
)

func TestRawSnippet(t *testing.T) {
	srv := newTestServer(t)
	loc := create(t, srv, "Greeting", "<b>hello</b>").Header.Get("Location")

	res, err := http.Get(srv.URL + loc + "/raw")
	if err != nil {
		t.Fatal(err)
	}
	defer res.Body.Close()
	body, _ := io.ReadAll(res.Body)
	if res.StatusCode != http.StatusOK {
		t.Fatalf("got status %d, want 200", res.StatusCode)
	}
	if ct := res.Header.Get("Content-Type"); ct != "text/plain; charset=utf-8" {
		t.Errorf("got Content-Type %q, want text/plain; charset=utf-8", ct)
	}
	if string(body) != "<b>hello</b>" {
		t.Errorf("got body %q, want the snippet unchanged", body)
	}
}
