// Solution to Chapter 28, Problem 1. Copy next to handlers_test.go in the
// audit repository and run: go test -run TestViewCountIsExact ./...
package main

import (
	"net/http"
	"strings"
	"sync"
	"testing"
)

func TestViewCountIsExact(t *testing.T) {
	_, srv := newTestServer(t)
	ana := newClient(t, srv)
	ana.register("ana")
	loc := ana.create("popular", "read me", true)

	var wg sync.WaitGroup
	for range 20 {
		wg.Go(func() {
			res, err := http.Get(srv.URL + loc)
			if err != nil {
				t.Error(err)
				return
			}
			res.Body.Close()
		})
	}
	wg.Wait()

	_, body := ana.get(loc) // the 21st view
	if !strings.Contains(body, " 21 views ") {
		t.Fatalf("want 21 views, page says: %q", body[strings.Index(body, `<p class="meta">`):strings.Index(body, "<pre>")])
	}
}
