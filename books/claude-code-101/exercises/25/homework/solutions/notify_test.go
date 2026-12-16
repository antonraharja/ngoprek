// Solution to Chapter 25, Problem 3. Copy next to handlers_test.go in the
// starter and run: go test -run TestNotifyHangs ./...
package main

import (
	"net/http"
	"net/http/httptest"
	"testing"
	"time"
)

// TestNotifyHangs shows that notify waits as long as the webhook does.
// It passes on the starter. Once the webhook client has a timeout shorter
// than one second, it fails: turn it around then (see the solutions page).
func TestNotifyHangs(t *testing.T) {
	release := make(chan struct{})
	hook := httptest.NewServer(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		<-release // never answer while the test runs
	}))
	defer hook.Close()
	defer close(release) // runs first: lets the handler return so Close does not block

	t.Setenv("SNIPBOX_WEBHOOK_URL", hook.URL)
	a, _ := newTestServer(t)

	done := make(chan struct{})
	go func() {
		a.notify(Snippet{ID: 1, Owner: "ana", Title: "hello"})
		close(done)
	}()
	select {
	case <-done:
		t.Fatal("notify returned; the webhook never answered, so it should still wait")
	case <-time.After(time.Second):
	}
}
