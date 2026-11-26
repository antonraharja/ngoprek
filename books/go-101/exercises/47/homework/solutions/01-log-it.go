// Homework 47, problem 1: Log it. (solution)
//
// Run with: go run exercises/47/homework/solutions/01-log-it.go
//      or: go run exercises/47/homework/solutions/01-log-it.go -json -debug

package main

import (
	"flag"
	"fmt"
	"log/slog"
	"os"
)

type reading struct {
	sensor  string
	celsius int
}

func newLogger(asJSON, debug bool) *slog.Logger {
	options := &slog.HandlerOptions{Level: slog.LevelInfo}
	if debug {
		options.Level = slog.LevelDebug
	}
	if asJSON {
		return slog.New(slog.NewJSONHandler(os.Stderr, options))
	}
	return slog.New(slog.NewTextHandler(os.Stderr, options))
}

func main() {
	readings := []reading{
		{"kitchen", 24},
		{"attic", 35},
		{"garden", -99},
		{"garage", 18},
	}

	asJSON := flag.Bool("json", false, "write the log as JSON")
	debug := flag.Bool("debug", false, "show debug lines too")
	flag.Parse()

	logger := newLogger(*asJSON, *debug)

	problems := 0
	for _, r := range readings {
		logger.Debug("checking", "sensor", r.sensor)

		if r.celsius < -40 {
			logger.Error("broken sensor", "sensor", r.sensor, "celsius", r.celsius)
			problems++
		} else if r.celsius > 30 {
			logger.Warn("too hot", "sensor", r.sensor, "celsius", r.celsius)
			problems++
		} else {
			logger.Info("ok", "sensor", r.sensor, "celsius", r.celsius)
		}
	}

	fmt.Printf("%d readings, %d problems\n", len(readings), problems)
}
