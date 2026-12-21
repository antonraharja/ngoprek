// Chapter 47a example: a handler that wraps another one, to log every request.
// Run with: go run exercises/47/09-wrap-handler.go
// Then, in a second terminal, run curl.exe http://localhost:8080/ and
// curl.exe http://localhost:8080/nothing (curl on Ubuntu).

package main

import (
	"fmt"
	"log/slog"
	"net/http"
	"os"
	"time"
)

// statusRecorder is a ResponseWriter that remembers the status code. It
// embeds the real ResponseWriter, so every other method still works.
type statusRecorder struct {
	http.ResponseWriter
	status int
}

// WriteHeader notes the status, then passes it on to the real ResponseWriter.
func (r *statusRecorder) WriteHeader(status int) {
	r.status = status
	r.ResponseWriter.WriteHeader(status)
}

// logRequests returns a handler that runs next, then logs one line about the
// request: its method, path, status, and how long it took.
func logRequests(next http.Handler) http.Handler {
	return http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		start := time.Now()
		recorder := &statusRecorder{ResponseWriter: w, status: http.StatusOK}

		next.ServeHTTP(recorder, r)

		slog.Info("request", "method", r.Method, "path", r.URL.Path,
			"status", recorder.status, "took", time.Since(start))
	})
}

func handleHome(w http.ResponseWriter, r *http.Request) {
	fmt.Fprintln(w, "Hello from a wrapped handler.")
}

func main() {
	mux := http.NewServeMux()
	mux.HandleFunc("GET /{$}", handleHome)

	slog.Info("server starting", "addr", "localhost:8080")
	err := http.ListenAndServe("localhost:8080", logRequests(mux))
	slog.Error("server stopped", "err", err)
	os.Exit(1)
}
