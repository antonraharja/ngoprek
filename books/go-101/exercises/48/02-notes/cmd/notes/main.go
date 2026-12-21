// Chapter 48 example: the notes server from Chapter 47b, split into packages.
// main only reads the settings and connects the parts.
//
// Run from the module folder:
//   cd exercises/48/02-notes
//   go run ./cmd/notes
// Run every test with: go test ./...
//
// Build it:
//   go build -ldflags "-X main.version=1.0.0" -o notes.exe ./cmd/notes
//   (on Ubuntu: -o notes)

package main

import (
	"context"
	"errors"
	"flag"
	"fmt"
	"io"
	"log/slog"
	"net/http"
	"os"
	"os/signal"
	"time"

	"notes/internal/store"
	"notes/internal/web"
)

// version is replaced when building with -ldflags "-X main.version=...".
var version = "dev"

func main() {
	ctx, stop := signal.NotifyContext(context.Background(), os.Interrupt)
	err := run(ctx, os.Args[1:], os.Stdout)
	stop()

	if err != nil {
		fmt.Fprintln(os.Stderr, "notes:", err)
		os.Exit(1)
	}
}

// run reads the settings, connects the parts, and serves until ctx is
// cancelled. It returns errors instead of printing them, so that main is the
// one place that handles them.
func run(ctx context.Context, args []string, out io.Writer) error {
	flags := flag.NewFlagSet("notes", flag.ExitOnError)
	addr := flags.String("addr", envOr("NOTES_ADDR", "localhost:8080"),
		"address to listen on (env NOTES_ADDR)")
	dataFile := flags.String("file", envOr("NOTES_FILE", "notes.json"),
		"file to keep the notes in (env NOTES_FILE)")
	logLevel := flags.String("log-level", envOr("NOTES_LOG_LEVEL", "info"),
		"debug, info, warn or error (env NOTES_LOG_LEVEL)")
	logFormat := flags.String("log-format", envOr("NOTES_LOG_FORMAT", "text"),
		"text or json (env NOTES_LOG_FORMAT)")
	showVersion := flags.Bool("version", false, "print the version and stop")
	flags.Parse(args)

	if *showVersion {
		fmt.Fprintln(out, "notes", version)
		return nil
	}

	logger, err := newLogger(*logFormat, *logLevel)
	if err != nil {
		return err
	}
	notes, err := store.Open(*dataFile)
	if err != nil {
		return fmt.Errorf("could not load the notes: %w", err)
	}
	app, err := web.New(notes, logger, version)
	if err != nil {
		return fmt.Errorf("could not read the template: %w", err)
	}

	srv := &http.Server{
		Addr:              *addr,
		Handler:           app.Handler(),
		ReadHeaderTimeout: 5 * time.Second,
		ReadTimeout:       10 * time.Second,
		WriteTimeout:      10 * time.Second,
		IdleTimeout:       60 * time.Second,
	}
	logger.Info("server starting", "addr", *addr, "file", *dataFile,
		"notes", len(notes.All()), "version", version)
	return serve(ctx, srv, logger)
}

// serve runs srv until ctx is cancelled, then gives the requests that are
// running up to ten seconds to finish.
func serve(ctx context.Context, srv *http.Server, logger *slog.Logger) error {
	serverErr := make(chan error, 1)
	go func() {
		serverErr <- srv.ListenAndServe()
	}()

	select {
	case err := <-serverErr:
		return err
	case <-ctx.Done():
	}

	logger.Info("shutting down")
	shutdownCtx, cancel := context.WithTimeout(context.Background(), 10*time.Second)
	defer cancel()

	err := srv.Shutdown(shutdownCtx)
	if err != nil {
		return fmt.Errorf("shutdown: %w", err)
	}
	err = <-serverErr
	if !errors.Is(err, http.ErrServerClosed) {
		return err
	}
	logger.Info("server stopped")
	return nil
}
