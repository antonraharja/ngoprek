// Homework 48, problem 3: Pass it in.
//
// The TODOs are in internal/web/web.go. Run the tests first: one fails,
// because both tests share one count.
//
// Run from the module folder:
//   cd exercises/48/homework/03-pass-it-in
//   go run ./cmd/visits
//   go run ./cmd/visits -greeting "Welcome!"
// Test with: go test ./...

package main

import (
	"flag"
	"log/slog"
	"net/http"
	"os"
	"time"

	"visits/internal/web"
)

func main() {
	addr := flag.String("addr", "localhost:8080", "address to listen on")
	greeting := flag.String("greeting", "Hello!", "the first words of every reply")
	flag.Parse()

	logger := slog.New(slog.NewTextHandler(os.Stderr, nil))

	// TODO: make an App with web.New, and use its Handler.
	web.Setup(logger, *greeting)

	srv := &http.Server{
		Addr:              *addr,
		Handler:           web.Handler(),
		ReadHeaderTimeout: 5 * time.Second,
		ReadTimeout:       10 * time.Second,
		WriteTimeout:      10 * time.Second,
		IdleTimeout:       60 * time.Second,
	}

	logger.Info("server starting", "addr", *addr)
	err := srv.ListenAndServe()
	logger.Error("server stopped", "err", err)
	os.Exit(1)
}
