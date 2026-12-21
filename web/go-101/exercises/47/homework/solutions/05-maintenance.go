// Homework 47a, problem 2: Closed for maintenance. (solution)
//
// Run with: go run exercises/47/homework/solutions/05-maintenance.go
//      or: go run exercises/47/homework/solutions/05-maintenance.go -maintenance
// Then run curl.exe http://localhost:8080/ (curl on Ubuntu).

package main

import (
	"flag"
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

// maintenance returns a handler that answers every request with 503 while on
// is true, and passes every request on to next while it is false.
func maintenance(next http.Handler, on bool) http.Handler {
	if !on {
		return next
	}
	return http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		http.Error(w, "Closed for maintenance. Back soon.", http.StatusServiceUnavailable)
	})
}

func handleHome(w http.ResponseWriter, r *http.Request) {
	fmt.Fprintln(w, "Welcome to the shop.")
}

func main() {
	closed := flag.Bool("maintenance", false, "answer every request with 503")
	flag.Parse()

	mux := http.NewServeMux()
	mux.HandleFunc("GET /{$}", handleHome)

	// logRequests is on the outside, so it also logs the 503 answers.
	slog.Info("server starting", "addr", "localhost:8080", "maintenance", *closed)
	err := http.ListenAndServe("localhost:8080", logRequests(maintenance(mux, *closed)))
	slog.Error("server stopped", "err", err)
	os.Exit(1)
}
