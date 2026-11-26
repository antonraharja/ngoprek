// Chapter 47 example: settings from defaults, environment variables and flags.
// A flag beats an environment variable, which beats the default.
// Run with: go run exercises/47/03-config.go
//      or: go run exercises/47/03-config.go -addr localhost:7070

package main

import (
	"flag"
	"fmt"
	"log/slog"
	"os"
)

// config holds every setting the program reads at the start.
type config struct {
	addr      string
	dataFile  string
	logLevel  string
	logFormat string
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

// loadConfig starts from the defaults, lets environment variables replace them,
// and lets flags replace both. Then it checks the result.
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
	flag.Parse()

	_, err := parseLevel(cfg.logLevel)
	if err != nil {
		return config{}, err
	}
	if cfg.logFormat != "text" && cfg.logFormat != "json" {
		return config{}, fmt.Errorf("log format must be text or json, not %q", cfg.logFormat)
	}
	if cfg.addr == "" {
		return config{}, fmt.Errorf("the address is empty")
	}
	return cfg, nil
}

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

func main() {
	cfg, err := loadConfig()
	if err != nil {
		fmt.Fprintln(os.Stderr, "Error:", err)
		os.Exit(1)
	}

	fmt.Println("addr:      ", cfg.addr)
	fmt.Println("file:      ", cfg.dataFile)
	fmt.Println("log level: ", cfg.logLevel)
	fmt.Println("log format:", cfg.logFormat)
}
