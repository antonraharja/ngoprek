// Regression tests for the findings of Part 6.
// Copy this file next to handlers_test.go in the Snipbox module and run:
//
//	go test -race -run Regression ./...
//
// Every test fails on projects/05-snipbox-audit/starter and passes on
// projects/05-snipbox-audit/finished.
package main

import (
	"net/http"
	"net/url"
	"strings"
	"testing"
)

// Finding 1: titles in the list must be escaped, with and without a search.
func TestRegressionListEscapesTitle(t *testing.T) {
	_, srv := newTestServer(t)
	ana := newClient(t, srv)
	ana.register("ana")
	ana.create("<script>alert(1)</script>", "x", true)

	for _, path := range []string{"/", "/?q=script"} {
		_, body := ana.get(path)
		if strings.Contains(body, "<script>alert(1)") {
			t.Errorf("%s: title was not escaped", path)
		}
	}
}

// Findings 2 and 8: an unknown sort value must not reach the SQL text,
// and no database error may reach the client.
func TestRegressionSortParameter(t *testing.T) {
	_, srv := newTestServer(t)
	c := newClient(t, srv)
	for _, sort := range []string{"nosuchcol", "s.id; DROP TABLE users", "abs(-9223372036854775808)"} {
		code, body := c.get("/?sort=" + url.QueryEscape(sort))
		if code != http.StatusOK {
			t.Errorf("sort=%q: got %d, want 200", sort, code)
		}
		if strings.Contains(body, "SQL") {
			t.Errorf("sort=%q: database error sent to the client", sort)
		}
	}
}

// Finding 3: /raw must apply the same visibility rule as the page.
func TestRegressionRawHidesPrivate(t *testing.T) {
	_, srv := newTestServer(t)
	ana := newClient(t, srv)
	ana.register("ana")
	loc := ana.create("secret", "only for ana", false)

	budi := newClient(t, srv)
	budi.register("budi")
	visitor := newClient(t, srv)
	for name, c := range map[string]*testClient{"budi": budi, "visitor": visitor} {
		if code, _ := c.get(loc + "/raw"); code != http.StatusNotFound {
			t.Errorf("%s: got %d, want 404", name, code)
		}
	}
	if code, _ := ana.get(loc + "/raw"); code != http.StatusOK {
		t.Errorf("owner: got %d, want 200", code)
	}
}

// Finding 4: after login, redirect only to a path on this site.
func TestRegressionLoginRedirectStaysLocal(t *testing.T) {
	_, srv := newTestServer(t)
	newClient(t, srv).register("ana")

	tests := []struct{ next, want string }{
		{"https://evil.example.net/", "/"},
		{"//evil.example.net/", "/"},
		{`/\evil.example.net/`, "/"},
		{"javascript:alert(1)", "/"},
	}
	for _, tt := range tests {
		code, h := newClient(t, srv).post("/login", url.Values{
			"name": {"ana"}, "password": {"correct horse battery"}, "next": {tt.next},
		})
		if code != http.StatusSeeOther || h.Get("Location") != tt.want {
			t.Errorf("next=%q: got %d to %q, want 303 to %q", tt.next, code, h.Get("Location"), tt.want)
		}
	}
}

// Findings 6 and 7: no debug page, no export by a key in the URL.
func TestRegressionNoDebugOrExport(t *testing.T) {
	_, srv := newTestServer(t)
	c := newClient(t, srv)
	for _, path := range []string{"/debug/vars", "/export?key=sk-fake-7c1e9a40b2d84f6e93a5c0d1"} {
		if code, _ := c.get(path); code != http.StatusNotFound {
			t.Errorf("%s: got %d, want 404", path, code)
		}
	}
}
