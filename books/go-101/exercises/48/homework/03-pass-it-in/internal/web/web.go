// Package web counts visitors.
//
// TODO: the count, its mutex, the logger and the greeting are package-level
// variables, so every user of this package shares them. Replace them with the
// fields of a struct App, made by New(logger, greeting). Handler and the two
// functions below become methods of *App, and Setup goes away.
package web

import (
	"fmt"
	"log/slog"
	"net/http"
	"sync"
)

var mu sync.Mutex // protects visits
var visits int
var logger *slog.Logger
var greeting string

// Setup sets the logger and the greeting. Call it before Handler.
func Setup(l *slog.Logger, g string) {
	logger = l
	greeting = g
}

// Handler returns the routes.
func Handler() http.Handler {
	mux := http.NewServeMux()
	mux.HandleFunc("GET /{$}", handleHome)
	return mux
}

func handleHome(w http.ResponseWriter, r *http.Request) {
	n := nextVisit()
	logger.Info("visit", "number", n)
	fmt.Fprintf(w, "%s You are visitor number %d.\n", greeting, n)
}

// nextVisit adds one to the count and returns it.
func nextVisit() int {
	mu.Lock()
	defer mu.Unlock()

	visits++
	return visits
}
