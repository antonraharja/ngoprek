package main

import (
	"context"
	"errors"
	"flag"
	"fmt"
	"log/slog"
	"net"
	"net/http"
	"os"
	"time"

	"expenses/internal/store"
	"expenses/internal/web"
)

// parseLevel turns a level name into a slog.Level.
func parseLevel(name string) (slog.Level, error) {
	switch name {
	case "debug":
		return slog.LevelDebug, nil
	case "info":
		return slog.LevelInfo, nil
	case "warn":
		return slog.LevelWarn, nil
	case "error":
		return slog.LevelError, nil
	}
	return 0, fmt.Errorf("log level must be debug, info, warn or error, not %q", name)
}

// newLogger builds a logger that writes to stderr as text or as JSON.
func newLogger(format string, levelName string) (*slog.Logger, error) {
	level, err := parseLevel(levelName)
	if err != nil {
		return nil, err
	}
	options := &slog.HandlerOptions{Level: level}
	switch format {
	case "text":
		return slog.New(slog.NewTextHandler(os.Stderr, options)), nil
	case "json":
		return slog.New(slog.NewJSONHandler(os.Stderr, options)), nil
	}
	return nil, fmt.Errorf("log format must be text or json, not %q", format)
}

// expenses serve [-addr host:port] [-file name] [-log-format text|json] [-log-level level]
//
// runServe starts the web server and runs until ctx is cancelled (Ctrl+C).
func runServe(ctx context.Context, args []string) error {
	flags := flag.NewFlagSet("serve", flag.ExitOnError)
	addr := flags.String("addr", defaultAddr(), "address to listen on (env EXPENSES_ADDR)")
	dataFile := flags.String("file", envOr("EXPENSES_FILE", "expenses.json"), "file to keep the expenses in (env EXPENSES_FILE)")
	logFormat := flags.String("log-format", envOr("EXPENSES_LOG_FORMAT", "text"), "text or json (env EXPENSES_LOG_FORMAT)")
	logLevel := flags.String("log-level", envOr("EXPENSES_LOG_LEVEL", "info"), "debug, info, warn or error (env EXPENSES_LOG_LEVEL)")
	flags.Parse(args)

	logger, err := newLogger(*logFormat, *logLevel)
	if err != nil {
		return err
	}

	expenses, err := store.Open(*dataFile)
	if err != nil {
		return fmt.Errorf("could not load the expenses: %w", err)
	}
	app, err := web.New(expenses, logger, version)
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

	// Listen first, so that a busy port is reported as an error before the
	// log says the server has started.
	listener, err := net.Listen("tcp", *addr)
	if err != nil {
		return err
	}

	serverErr := make(chan error, 1)
	go func() {
		serverErr <- srv.Serve(listener)
	}()
	logger.Info("server starting", "addr", *addr, "file", *dataFile,
		"expenses", len(expenses.List()), "version", version)

	select {
	case err := <-serverErr:
		return err
	case <-ctx.Done():
	}

	// Ctrl+C was pressed. Stop taking new requests, and give the ones that
	// are running up to ten seconds to finish.
	logger.Info("shutting down")
	shutdownCtx, cancel := context.WithTimeout(context.Background(), 10*time.Second)
	defer cancel()

	err = srv.Shutdown(shutdownCtx)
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
