package web

import (
	"io"
	"log/slog"
	"net/http"
	"net/http/httptest"
	"testing"
)

// quietLogger returns a logger that throws its lines away.
func quietLogger() *slog.Logger {
	return slog.New(slog.NewTextHandler(io.Discard, nil))
}

// visit sends GET / to handler, and returns the body of the reply.
func visit(handler http.Handler) string {
	request := httptest.NewRequest("GET", "/", nil)
	recorder := httptest.NewRecorder()
	handler.ServeHTTP(recorder, request)
	return recorder.Body.String()
}

// TODO: once New exists, give each test its own App.

func TestFirstVisit(t *testing.T) {
	Setup(quietLogger(), "Hello!")
	handler := Handler()

	got := visit(handler)
	want := "Hello! You are visitor number 1.\n"
	if got != want {
		t.Errorf("got %q, want %q", got, want)
	}
}

func TestSecondVisit(t *testing.T) {
	Setup(quietLogger(), "Hi!")
	handler := Handler()

	visit(handler)
	got := visit(handler)
	want := "Hi! You are visitor number 2.\n"
	if got != want {
		t.Errorf("got %q, want %q", got, want)
	}
}
