// Duplicate Finder -- main (finished).
//
// Finds files with the same content under a folder, and prints them in groups.
// It only reads files. It never deletes anything.
//
// Run from this folder:
//   cd projects/07-duplicate-finder/finished
//   go run . sample
//   go run . -workers 8 C:\Users\you\Pictures

package main

import (
	"context"
	"errors"
	"flag"
	"fmt"
	"os"
	"os/signal"

	"dupfinder/dupes"
)

func main() {
	workers := flag.Int("workers", 4, "how many files to read at the same time")
	flag.Usage = func() {
		fmt.Fprintln(os.Stderr, "Usage: dupfinder [-workers N] folder")
		fmt.Fprintln(os.Stderr, "Finds files with the same content. It never deletes anything.")
		flag.PrintDefaults()
	}
	flag.Parse()

	// Wrong usage ends with exit code 2, as in Chapter 32.
	if flag.NArg() != 1 {
		flag.Usage()
		os.Exit(2)
	}
	if *workers < 1 {
		fmt.Fprintf(os.Stderr, "Error: -workers must be at least 1, not %d\n", *workers)
		os.Exit(2)
	}
	root := flag.Arg(0)

	ctx, stop := signal.NotifyContext(context.Background(), os.Interrupt)
	defer stop()

	fmt.Printf("Looking for duplicates in %s, with %d workers.\n", root, *workers)

	report, err := dupes.Find(ctx, root, *workers)
	if errors.Is(err, context.Canceled) {
		fmt.Fprintln(os.Stderr, "Stopped by Ctrl+C. Nothing was changed.")
		stop() // os.Exit skips deferred calls
		os.Exit(1)
	}
	if err != nil {
		fmt.Fprintln(os.Stderr, "Error:", err)
		stop()
		os.Exit(1)
	}

	printReport(report)
}

// printReport prints the groups, the totals, and any files that were skipped.
func printReport(report dupes.Report) {
	fmt.Printf("Looked at %d files. %d shared a size with another file, so their content was compared.\n",
		report.Files, report.Hashed)

	var total int64
	for _, g := range report.Groups {
		fmt.Println()
		fmt.Printf("%d files of %s each (%s could be saved):\n",
			len(g.Paths), dupes.FormatSize(g.Size), dupes.FormatSize(g.Wasted()))
		for _, path := range g.Paths {
			fmt.Println("   ", path)
		}
		total = total + g.Wasted()
	}

	fmt.Println()
	if len(report.Groups) == 0 {
		fmt.Println("No duplicate files found.")
	} else {
		fmt.Println("Groups of identical files:", len(report.Groups))
		fmt.Println("Space that could be saved:", dupes.FormatSize(total))
		fmt.Println("Nothing was deleted. Check each group yourself before you remove a file.")
	}

	if len(report.Skipped) > 0 {
		fmt.Fprintf(os.Stderr, "\nCould not read %d files or folders:\n", len(report.Skipped))
		for _, err := range report.Skipped {
			fmt.Fprintln(os.Stderr, "   ", err)
		}
	}
}
