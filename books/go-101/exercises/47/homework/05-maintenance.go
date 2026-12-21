// Homework 47a, problem 2: Closed for maintenance.
//
// This server already logs every request with logRequests. Add a second
// wrapper:
//   - maintenance(next http.Handler, on bool) http.Handler
//   - when on is true, it answers every request itself, with status 503
//     (http.StatusServiceUnavailable) and the text
//     "Closed for maintenance. Back soon.", and does not call next
//   - when on is false, it passes every request on to next
//   - a -maintenance flag turns it on
// Wrap the router so that the log line of a closed request says status=503.
//
// You need the flag package. Write the code that uses it first. When you
// save, VS Code adds the import for you. An import added by hand before any
// code uses it is removed again when you save.
//
// Run with: go run exercises/47/homework/05-maintenance.go
//      or: go run exercises/47/homework/05-maintenance.go -maintenance
// Then run curl.exe http://localhost:8080/ (curl on Ubuntu).

package main

import (
	"fmt"
	"log/slog"
	"net/http"
	"os"
	"time"
)

// statusRecorder is a ResponseWriter that remembers the status code.
type statusRecorder struct {
	http.ResponseWriter
	status int
}

func (r *statusRecorder) WriteHeader(status int) {
	r.status = status
	r.ResponseWriter.WriteHeader(status)
}

// logRequests returns a handler that runs next, then logs one line about the
// request.
func logRequests(next http.Handler) http.Handler {
	return http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		start := time.Now()
		recorder := &statusRecorder{ResponseWriter: w, status: http.StatusOK}

		next.ServeHTTP(recorder, r)

		slog.Info("request", "method", r.Method, "path", r.URL.Path,
			"status", recorder.status, "took", time.Since(start))
	})
}

// TODO: write maintenance(next http.Handler, on bool) http.Handler.

func handleHome(w http.ResponseWriter, r *http.Request) {
	fmt.Fprintln(w, "Welcome to the shop.")
}

func main() {
	// TODO: add the -maintenance flag.

	mux := http.NewServeMux()
	mux.HandleFunc("GET /{$}", handleHome)

	// TODO: wrap mux with maintenance too.
	slog.Info("server starting", "addr", "localhost:8080")
	err := http.ListenAndServe("localhost:8080", logRequests(mux))
	slog.Error("server stopped", "err", err)
	os.Exit(1)
}
