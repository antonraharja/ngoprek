// Chapter 47b example: the notes server, ready to hand to someone. It logs with
// slog, reads its settings from flags and environment variables, has time
// limits, stops cleanly on Ctrl+C, and has its page and stylesheet inside it.
//
// Run from this folder:
//   cd exercises/47/08-notes-server
//   go run .
//
// Build it with a version number:
//   go build -ldflags "-X main.version=1.0.0" -o notes.exe .
//   (on Ubuntu: -o notes)

package main

import (
	"bytes"
	"context"
	"embed"
	"encoding/json"
	"errors"
	"flag"
	"fmt"
	"html/template"
	"log/slog"
	"net/http"
	"os"
	"os/signal"
	"slices"
	"strings"
	"sync"
	"time"
	"unicode/utf8"
)

// version is replaced when building with -ldflags "-X main.version=...".
var version = "dev"

//go:embed templates static
var files embed.FS

const maxNoteLength = 200

// ---- Settings ----

// config holds every setting the program reads at the start.
type config struct {
	addr        string
	dataFile    string
	logLevel    string
	logFormat   string
	showVersion bool
}

// envOr returns the environment variable called name, or fallback when it is
// not set.
func envOr(name, fallback string) string {
	value, ok := os.LookupEnv(name)
	if !ok {
		return fallback
	}
	return value
}

func loadConfig() (config, error) {
	var cfg config
	flag.StringVar(&cfg.addr, "addr", envOr("NOTES_ADDR", "localhost:8080"),
		"address to listen on (env NOTES_ADDR)")
	flag.StringVar(&cfg.dataFile, "file", envOr("NOTES_FILE", "notes.json"),
		"file to keep the notes in (env NOTES_FILE)")
	flag.StringVar(&cfg.logLevel, "log-level", envOr("NOTES_LOG_LEVEL", "info"),
		"debug, info, warn or error (env NOTES_LOG_LEVEL)")
	flag.StringVar(&cfg.logFormat, "log-format", envOr("NOTES_LOG_FORMAT", "text"),
		"text or json (env NOTES_LOG_FORMAT)")
	flag.BoolVar(&cfg.showVersion, "version", false, "print the version and stop")
	flag.Parse()

	if cfg.logFormat != "text" && cfg.logFormat != "json" {
		return config{}, fmt.Errorf("log format must be text or json, not %q", cfg.logFormat)
	}
	if cfg.addr == "" {
		return config{}, errors.New("the address is empty")
	}
	return cfg, nil
}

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

// newLogger builds the logger that the settings ask for. Logs go to stderr.
func newLogger(cfg config) (*slog.Logger, error) {
	level, err := parseLevel(cfg.logLevel)
	if err != nil {
		return nil, err
	}
	options := &slog.HandlerOptions{Level: level}
	if cfg.logFormat == "json" {
		return slog.New(slog.NewJSONHandler(os.Stderr, options)), nil
	}
	return slog.New(slog.NewTextHandler(os.Stderr, options)), nil
}

// ---- Notes and the file they live in ----

type note struct {
	ID      int       `json:"id"`
	Text    string    `json:"text"`
	Created time.Time `json:"created"`
}

// noteStore keeps the notes in memory and in a JSON file.
type noteStore struct {
	mu    sync.Mutex // protects notes and the file
	file  string
	notes []note
}

// openStore loads the file. A missing file means no notes yet.
func openStore(file string) (*noteStore, error) {
	s := &noteStore{file: file, notes: []note{}}

	data, err := os.ReadFile(file)
	if errors.Is(err, os.ErrNotExist) {
		return s, nil
	}
	if err != nil {
		return nil, err
	}
	err = json.Unmarshal(data, &s.notes)
	if err != nil {
		return nil, fmt.Errorf("%s is not valid: %w", file, err)
	}
	return s, nil
}

// all returns a copy of the notes.
func (s *noteStore) all() []note {
	s.mu.Lock()
	defer s.mu.Unlock()

	return slices.Clone(s.notes)
}

// add gives the note the next id, and saves. If saving fails, nothing changes.
func (s *noteStore) add(n note) (note, error) {
	s.mu.Lock()
	defer s.mu.Unlock()

	n.ID = 1
	if len(s.notes) > 0 {
		n.ID = s.notes[len(s.notes)-1].ID + 1
	}
	updated := append(slices.Clone(s.notes), n)

	data, err := json.MarshalIndent(updated, "", "  ")
	if err != nil {
		return note{}, err
	}
	temporary := s.file + ".tmp"
	err = os.WriteFile(temporary, data, 0644)
	if err != nil {
		return note{}, err
	}
	err = os.Rename(temporary, s.file)
	if err != nil {
		return note{}, err
	}

	s.notes = updated
	return n, nil
}

// checkText trims the text and checks it. Its errors are meant for visitors.
func checkText(text string) (string, error) {
	text = strings.TrimSpace(text)
	if text == "" {
		return "", errors.New("The note is empty.")
	}
	if utf8.RuneCountInString(text) > maxNoteLength {
		return "", fmt.Errorf("The note can have at most %d characters.", maxNoteLength)
	}
	return text, nil
}

// ---- Web ----

var store *noteStore
var pages *template.Template

type homeData struct {
	Error   string
	Notes   []note
	Version string
}

func showHome(w http.ResponseWriter, status int, message string) {
	data := homeData{Error: message, Notes: store.all(), Version: version}

	var page bytes.Buffer
	err := pages.ExecuteTemplate(&page, "home.html", data)
	if err != nil {
		slog.Error("template failed", "err", err)
		http.Error(w, "The page could not be built.", http.StatusInternalServerError)
		return
	}

	w.Header().Set("Content-Type", "text/html; charset=utf-8")
	w.WriteHeader(status)
	page.WriteTo(w)
}

func handleHome(w http.ResponseWriter, r *http.Request) {
	showHome(w, http.StatusOK, "")
}

func handleAdd(w http.ResponseWriter, r *http.Request) {
	text, err := checkText(r.FormValue("text"))
	if err != nil {
		showHome(w, http.StatusBadRequest, err.Error())
		return
	}

	added, err := store.add(note{Text: text, Created: time.Now()})
	if err != nil {
		slog.Error("save failed", "err", err)
		http.Error(w, "The note could not be saved.", http.StatusInternalServerError)
		return
	}
	slog.Info("note added", "id", added.ID)

	http.Redirect(w, r, "/", http.StatusSeeOther)
}

func handleListAPI(w http.ResponseWriter, r *http.Request) {
	writeJSON(w, http.StatusOK, store.all())
}

// writeJSON sends value as JSON with the given status.
func writeJSON(w http.ResponseWriter, status int, value any) {
	data, err := json.Marshal(value)
	if err != nil {
		slog.Error("JSON failed", "err", err)
		http.Error(w, "The reply could not be built.", http.StatusInternalServerError)
		return
	}
	w.Header().Set("Content-Type", "application/json")
	w.WriteHeader(status)
	w.Write(data)
}

// logRequests wraps a handler, and logs every request after it is answered.
func logRequests(next http.Handler) http.Handler {
	return http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		start := time.Now()
		next.ServeHTTP(w, r)
		slog.Debug("request", "method", r.Method, "path", r.URL.Path,
			"took", time.Since(start))
	})
}

func routes() http.Handler {
	mux := http.NewServeMux()
	mux.HandleFunc("GET /{$}", handleHome)
	mux.HandleFunc("POST /notes", handleAdd)
	mux.HandleFunc("GET /api/notes", handleListAPI)
	mux.Handle("GET /static/", http.FileServerFS(files))
	return logRequests(mux)
}

// ---- Starting and stopping ----

func run(cfg config) error {
	parsed, err := template.ParseFS(files, "templates/*.html")
	if err != nil {
		return err
	}
	pages = parsed

	opened, err := openStore(cfg.dataFile)
	if err != nil {
		return err
	}
	store = opened

	srv := &http.Server{
		Addr:              cfg.addr,
		Handler:           routes(),
		ReadHeaderTimeout: 5 * time.Second,
		ReadTimeout:       10 * time.Second,
		WriteTimeout:      10 * time.Second,
		IdleTimeout:       60 * time.Second,
	}

	ctx, stop := signal.NotifyContext(context.Background(), os.Interrupt)
	defer stop()

	serverErr := make(chan error, 1)
	go func() {
		serverErr <- srv.ListenAndServe()
	}()
	slog.Info("server starting", "addr", cfg.addr, "file", cfg.dataFile,
		"notes", len(store.all()), "version", version)

	select {
	case err := <-serverErr:
		return err
	case <-ctx.Done():
	}

	stop()
	slog.Info("shutting down")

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
	slog.Info("server stopped")
	return nil
}

func main() {
	cfg, err := loadConfig()
	if err != nil {
		fmt.Fprintln(os.Stderr, "Error:", err)
		os.Exit(1)
	}
	if cfg.showVersion {
		fmt.Println("notes", version)
		return
	}

	logger, err := newLogger(cfg)
	if err != nil {
		fmt.Fprintln(os.Stderr, "Error:", err)
		os.Exit(1)
	}
	slog.SetDefault(logger)

	err = run(cfg)
	if err != nil {
		slog.Error("server failed", "err", err)
		os.Exit(1)
	}
}
