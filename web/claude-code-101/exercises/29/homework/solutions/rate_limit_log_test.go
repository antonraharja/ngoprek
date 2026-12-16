// Solution to Chapter 29, Problem 3. Needs security_log_test.go from
// exercises/29/ in the same folder. Run: go test -run SecurityLogRateLimit ./...
package main

import (
	"net/http"
	"net/url"
	"testing"
)

func TestSecurityLogRateLimit(t *testing.T) {
	srv, logs := newLoggedServer(t)
	c := newClient(t, srv)
	form := url.Values{"name": {"budi"}, "password": {"wrong password"}}

	var codes []int
	for range 6 {
		code, _ := c.post("/login", form)
		codes = append(codes, code)
	}
	if codes[5] != http.StatusTooManyRequests {
		t.Fatalf("status codes %v, want the sixth to be 429", codes)
	}

	counts := map[string]int{}
	for _, e := range securityEvents(t, logs) {
		counts[e["event"].(string)]++
	}
	if counts["login_failed"] != 5 || counts["login_rate_limited"] != 1 {
		t.Errorf("got %v, want 5 login_failed and 1 login_rate_limited", counts)
	}
}
