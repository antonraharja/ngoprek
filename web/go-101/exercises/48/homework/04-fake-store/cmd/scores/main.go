// Homework 48a, challenge: A fake store.
//
// main is finished. The TODOs are in internal/web/web.go and
// internal/web/web_test.go.
//
// Run from the module folder:
//   cd exercises/48/homework/04-fake-store
//   go run ./cmd/scores
// Test with: go test ./...

package main

import (
	"fmt"
	"log/slog"
	"net/http"
	"os"
	"time"

	"scores/internal/store"
	"scores/internal/web"
)

func main() {
	err := run()
	if err != nil {
		fmt.Fprintln(os.Stderr, "scores:", err)
		os.Exit(1)
	}
}

func run() error {
	logger := slog.New(slog.NewTextHandler(os.Stderr, nil))

	s, err := store.Open("scores.json")
	if err != nil {
		return err
	}
	app := web.New(s, logger)

	srv := &http.Server{
		Addr:              "localhost:8080",
		Handler:           app.Handler(),
		ReadHeaderTimeout: 5 * time.Second,
		ReadTimeout:       10 * time.Second,
		WriteTimeout:      10 * time.Second,
		IdleTimeout:       60 * time.Second,
	}
	logger.Info("server starting", "addr", srv.Addr)
	return srv.ListenAndServe()
}
