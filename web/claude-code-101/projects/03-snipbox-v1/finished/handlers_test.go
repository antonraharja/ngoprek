package main

import (
	"io"
	"net/http"
	"net/http/httptest"
	"net/url"
	"strings"
	"testing"
)

func newTestServer(t *testing.T) *httptest.Server {
	t.Helper()
	a, err := newApp(newTestStore(t))
	if err != nil {
		t.Fatal(err)
	}
	srv := httptest.NewServer(a.routes())
	t.Cleanup(srv.Close)
	return srv
}

// noRedirect returns a client that reports redirects instead of following them.
func noRedirect() *http.Client {
	return &http.Client{CheckRedirect: func(*http.Request, []*http.Request) error {
		return http.ErrUseLastResponse
	}}
}

func get(t *testing.T, srv *httptest.Server, path string) (int, string) {
	t.Helper()
	res, err := http.Get(srv.URL + path)
	if err != nil {
		t.Fatal(err)
	}
	defer res.Body.Close()
	b, _ := io.ReadAll(res.Body)
	return res.StatusCode, string(b)
}

func create(t *testing.T, srv *httptest.Server, title, body string) *http.Response {
	t.Helper()
	res, err := noRedirect().PostForm(srv.URL+"/snippets", url.Values{"title": {title}, "body": {body}})
	if err != nil {
		t.Fatal(err)
	}
	res.Body.Close()
	return res
}

func TestHomeEmpty(t *testing.T) {
	srv := newTestServer(t)
	code, body := get(t, srv, "/")
	if code != http.StatusOK || !strings.Contains(body, "No snippets.") {
		t.Fatalf("got %d %q", code, body)
	}
}

func TestCreateAndView(t *testing.T) {
	srv := newTestServer(t)
	res := create(t, srv, "Greeting", "hello, world")
	if res.StatusCode != http.StatusSeeOther {
		t.Fatalf("create: got %d, want 303", res.StatusCode)
	}
	loc := res.Header.Get("Location")
	code, body := get(t, srv, loc)
	if code != http.StatusOK || !strings.Contains(body, "hello, world") {
		t.Fatalf("view %s: got %d %q", loc, code, body)
	}
	code, body = get(t, srv, loc+"/raw")
	if code != http.StatusOK || body != "hello, world" {
		t.Fatalf("raw: got %d %q", code, body)
	}
}

func TestBodyIsEscaped(t *testing.T) {
	srv := newTestServer(t)
	res := create(t, srv, "xss", "<script>alert(1)</script>")
	_, body := get(t, srv, res.Header.Get("Location"))
	if strings.Contains(body, "<script>alert(1)") {
		t.Fatal("snippet body was not escaped")
	}
}

func TestCreateValidation(t *testing.T) {
	srv := newTestServer(t)
	tests := []struct {
		name, title, body string
	}{
		{"empty title", "", "body"},
		{"empty body", "title", "   "},
		{"long title", strings.Repeat("a", maxTitle+1), "body"},
	}
	for _, tt := range tests {
		t.Run(tt.name, func(t *testing.T) {
			res := create(t, srv, tt.title, tt.body)
			if res.StatusCode != http.StatusUnprocessableEntity {
				t.Errorf("got %d, want 422", res.StatusCode)
			}
		})
	}
}

func TestViewNotFound(t *testing.T) {
	srv := newTestServer(t)
	for _, path := range []string{"/snippets/99", "/snippets/abc", "/snippets/0", "/snippets/99/raw"} {
		if code, _ := get(t, srv, path); code != http.StatusNotFound {
			t.Errorf("%s: got %d, want 404", path, code)
		}
	}
}
