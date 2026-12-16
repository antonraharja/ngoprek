// Tests that security events reach the log, and that secrets do not.
// Copy next to handlers_test.go in projects/05-snipbox-audit/finished
// (or later versions) and run: go test -run SecurityLog ./...
package main

import (
	"bytes"
	"encoding/json"
	"log/slog"
	"net/http/httptest"
	"net/url"
	"strings"
	"sync"
	"testing"
)

// syncBuffer is a bytes.Buffer that the server goroutines and the test
// can use at the same time.
type syncBuffer struct {
	mu  sync.Mutex
	buf bytes.Buffer
}

func (b *syncBuffer) Write(p []byte) (int, error) {
	b.mu.Lock()
	defer b.mu.Unlock()
	return b.buf.Write(p)
}

func (b *syncBuffer) String() string {
	b.mu.Lock()
	defer b.mu.Unlock()
	return b.buf.String()
}

// newLoggedServer is newTestServer with a JSON log written to a buffer.
func newLoggedServer(t *testing.T) (*httptest.Server, *syncBuffer) {
	t.Helper()
	logs := &syncBuffer{}
	a, err := newApp(newTestStore(t), slog.New(slog.NewJSONHandler(logs, nil)), false)
	if err != nil {
		t.Fatal(err)
	}
	srv := httptest.NewServer(a.routes())
	t.Cleanup(srv.Close)
	return srv, logs
}

// securityEvents returns the security entries of the log.
func securityEvents(t *testing.T, logs *syncBuffer) []map[string]any {
	t.Helper()
	var out []map[string]any
	for _, line := range strings.Split(strings.TrimSpace(logs.String()), "\n") {
		var e map[string]any
		if err := json.Unmarshal([]byte(line), &e); err != nil {
			t.Fatalf("log line is not JSON: %q", line)
		}
		if e["msg"] == "security" {
			out = append(out, e)
		}
	}
	return out
}

func TestSecurityLogFailedLogin(t *testing.T) {
	srv, logs := newLoggedServer(t)
	newClient(t, srv).register("ana")

	const password = "not the right password"
	newClient(t, srv).post("/login", url.Values{"name": {"ana"}, "password": {password}})

	var found bool
	for _, e := range securityEvents(t, logs) {
		if e["event"] == "login_failed" && e["user"] == "ana" && e["ip"] != "" {
			found = true
		}
	}
	if !found {
		t.Errorf("no login_failed entry for ana in:\n%s", logs.String())
	}
	if strings.Contains(logs.String(), password) {
		t.Error("the password is in the log")
	}
}

func TestSecurityLogNoSessionToken(t *testing.T) {
	srv, logs := newLoggedServer(t)
	c := newClient(t, srv)
	c.register("ana")

	u, _ := url.Parse(srv.URL)
	for _, cookie := range c.c.Jar.Cookies(u) {
		if strings.Contains(logs.String(), cookie.Value) {
			t.Errorf("cookie %s is in the log", cookie.Name)
		}
	}
}
