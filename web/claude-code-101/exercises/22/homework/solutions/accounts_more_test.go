// accounts_more_test.go: more tests for the accounts feature of Snipbox v2.
// Copy this file into the v2 directory and run: go test ./...
package main

import (
	"net/http"
	"net/url"
	"strings"
	"testing"
)

func TestLoginWrongPassword(t *testing.T) {
	_, srv := newTestServer(t)
	newClient(t, srv).register("ana")
	c := newClient(t, srv)
	code, h := c.post("/login", url.Values{"name": {"ana"}, "password": {"wrong password"}})
	if code != http.StatusUnauthorized {
		t.Fatalf("got %d, want 401", code)
	}
	if h.Get("Set-Cookie") != "" {
		t.Fatal("a failed login set a cookie")
	}
}

func TestSessionCookieFlags(t *testing.T) {
	_, srv := newTestServer(t)
	c := newClient(t, srv)
	_, h := c.post("/register", url.Values{"name": {"ana"}, "password": {"correct horse battery"}})
	cookie := h.Get("Set-Cookie")
	for _, want := range []string{"snipbox_session=", "HttpOnly", "SameSite=Lax", "Path=/"} {
		if !strings.Contains(cookie, want) {
			t.Errorf("Set-Cookie %q lacks %q", cookie, want)
		}
	}
}

func TestLogoutEndsSession(t *testing.T) {
	_, srv := newTestServer(t)
	ana := newClient(t, srv)
	ana.register("ana")
	// Keep the cookie, log out, then send the old cookie again.
	u, _ := url.Parse(srv.URL)
	old := ana.c.Jar.Cookies(u)
	ana.post("/logout", nil)

	stale := newClient(t, srv)
	stale.c.Jar.SetCookies(u, old)
	code, h := stale.post("/snippets", url.Values{"title": {"t"}, "body": {"b"}})
	if code != http.StatusSeeOther || h.Get("Location") != "/login" {
		t.Fatalf("old cookie after logout: got %d to %q, want 303 to /login", code, h.Get("Location"))
	}
}

func TestDeleteOverHTTP(t *testing.T) {
	_, srv := newTestServer(t)
	ana := newClient(t, srv)
	ana.register("ana")
	loc := ana.create("t", "b", true)

	budi := newClient(t, srv)
	budi.register("budi")
	if code, _ := budi.post(loc+"/delete", nil); code != http.StatusNotFound {
		t.Fatalf("delete by other user: got %d, want 404", code)
	}
	if code, _ := ana.post(loc+"/delete", nil); code != http.StatusSeeOther {
		t.Fatalf("delete by owner: got %d, want 303", code)
	}
	if code, _ := ana.get(loc); code != http.StatusNotFound {
		t.Fatalf("view after delete: got %d, want 404", code)
	}
}
