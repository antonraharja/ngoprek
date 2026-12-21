// Homework 33a, problem 1: An error type of your own.
//
// settings.txt has one "key = value" setting per line. Empty lines and lines
// that start with # are skipped. Finish loadSettings:
//
//   - a missing file is not an error: return an empty map
//   - a line with no "=" returns a lineError with the file name, the line
//     number and the line itself
//
// Write the Error method of lineError, so that it prints like this:
//
//	exercises/33/homework/settings.txt:4: "sound off" has no "="
//
// Then, in main, use errors.As to print "Look at line N." after the error.
//
// You will need to add "bufio", "errors" and "os" to the imports.
//
// Run with: go run exercises/33/homework/03-settings.go

package main

import (
	"fmt"
	"strings"
)

// lineError reports a line in a settings file that could not be read.
type lineError struct {
	file string
	line int
	text string
}

// TODO: write the Error method of lineError.

func loadSettings(name string) (map[string]string, error) {
	settings := map[string]string{}
	// TODO: open the file, and read it line by line. Split each line at the
	// "=" with strings.Index, and trim the spaces from the key and the value.
	settings["TODO"] = strings.TrimSpace("  not read yet  ")
	return settings, nil
}

func main() {
	for _, name := range []string{"exercises/33/homework/settings.txt", "exercises/33/homework/no-settings.txt"} {
		settings, err := loadSettings(name)
		if err != nil {
			fmt.Println("Error:", err)
			// TODO: use errors.As to print "Look at line N."
			continue
		}
		fmt.Printf("%s: %d settings\n", name, len(settings))
	}
}
