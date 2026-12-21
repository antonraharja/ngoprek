// Homework 47b, challenge: Ship it. (solution)
//
// Run from this folder:
//   cd exercises/47/homework/solutions/04-ship-it
//   go run .
//
// Build it:
//   go build -ldflags "-X main.version=1.0.0" -o hello.exe .
//   (on Ubuntu: -o hello)

package main

import (
	"bytes"
	"embed"
	"flag"
	"fmt"
	"html/template"
	"log/slog"
	"net/http"
	"os"
	"time"
)

// version is replaced when building with -ldflags "-X main.version=...".
var version = "dev"

//go:embed templates
var files embed.FS

var pages *template.Template

// envOr returns the environment variable called name, or fallback when it is
// not set.
func envOr(name, fallback string) string {
	value, ok := os.LookupEnv(name)
	if !ok {
		return fallback
	}
	return value
}

func handleHome(w http.ResponseWriter, r *http.Request) {
	var page bytes.Buffer
	err := pages.ExecuteTemplate(&page, "hello.html", version)
	if err != nil {
		slog.Error("template failed", "err", err)
		http.Error(w, "The page could not be built.", http.StatusInternalServerError)
		return
	}

	w.Header().Set("Content-Type", "text/html; charset=utf-8")
	page.WriteTo(w)
}

func main() {
	addr := flag.String("addr", envOr("HELLO_ADDR", "localhost:8080"),
		"address to listen on (env HELLO_ADDR)")
	showVersion := flag.Bool("version", false, "print the version and stop")
	flag.Parse()

	if *showVersion {
		fmt.Println("hello", version)
		return
	}

	parsed, err := template.ParseFS(files, "templates/hello.html")
	if err != nil {
		slog.Error("could not parse the template", "err", err)
		os.Exit(1)
	}
	pages = parsed

	mux := http.NewServeMux()
	mux.HandleFunc("GET /{$}", handleHome)

	srv := &http.Server{
		Addr:              *addr,
		Handler:           mux,
		ReadHeaderTimeout: 5 * time.Second,
		ReadTimeout:       10 * time.Second,
		WriteTimeout:      10 * time.Second,
		IdleTimeout:       60 * time.Second,
	}

	slog.Info("server starting", "addr", srv.Addr, "version", version)
	err = srv.ListenAndServe()
	slog.Error("server stopped", "err", err)
	os.Exit(1)
}
