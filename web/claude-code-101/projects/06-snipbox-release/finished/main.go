// Command snipbox is a small web app for saving and sharing text snippets.
package main

import (
	"context"
	"errors"
	"flag"
	"fmt"
	"log/slog"
	"net/http"
	"os"
	"os/signal"
	"syscall"
	"time"
)

// version is set at build time: go build -ldflags "-X main.version=1.0.0"
var version = "dev"

type config struct {
	addr          string
	dbPath        string
	secureCookies bool
}

func main() {
	var cfg config
	flag.StringVar(&cfg.addr, "addr", "", "listen address, for example localhost:4000 (required)")
	flag.StringVar(&cfg.dbPath, "db", "", "path of the SQLite database file (required)")
	flag.BoolVar(&cfg.secureCookies, "secure-cookies", false, "send the session cookie only over HTTPS")
	showVersion := flag.Bool("version", false, "print the version and exit")
	flag.Parse()

	if *showVersion {
		fmt.Println(version)
		return
	}
	if cfg.addr == "" || cfg.dbPath == "" {
		fmt.Fprintln(os.Stderr, "snipbox: -addr and -db are required")
		flag.Usage()
		os.Exit(2)
	}

	logger := slog.New(slog.NewJSONHandler(os.Stdout, nil))
	if err := run(cfg, logger); err != nil {
		logger.Error("server stopped", "err", err)
		os.Exit(1)
	}
}

func run(cfg config, logger *slog.Logger) error {
	store, err := OpenStore(cfg.dbPath)
	if err != nil {
		return err
	}
	defer store.Close()

	app, err := newApp(store, logger, cfg.secureCookies)
	if err != nil {
		return err
	}

	srv := &http.Server{
		Addr:              cfg.addr,
		Handler:           app.routes(),
		ReadHeaderTimeout: 5 * time.Second,
		ReadTimeout:       10 * time.Second,
		WriteTimeout:      10 * time.Second,
		IdleTimeout:       60 * time.Second,
		ErrorLog:          slog.NewLogLogger(logger.Handler(), slog.LevelWarn),
	}

	ctx, stop := signal.NotifyContext(context.Background(), os.Interrupt, syscall.SIGTERM)
	defer stop()

	errCh := make(chan error, 1)
	go func() {
		logger.Info("listening", "addr", cfg.addr, "version", version)
		errCh <- srv.ListenAndServe()
	}()

	select {
	case err := <-errCh:
		if errors.Is(err, http.ErrServerClosed) {
			return nil
		}
		return err
	case <-ctx.Done():
	}

	logger.Info("shutting down")
	shutdownCtx, cancel := context.WithTimeout(context.Background(), 10*time.Second)
	defer cancel()
	return srv.Shutdown(shutdownCtx)
}
