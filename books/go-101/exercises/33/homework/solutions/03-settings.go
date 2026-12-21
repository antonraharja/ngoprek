// Homework 33a, problem 1: An error type of your own. Solution.
//
// Run with: go run exercises/33/homework/solutions/03-settings.go

package main

import (
	"bufio"
	"errors"
	"fmt"
	"os"
	"strings"
)

// lineError reports a line in a settings file that could not be read.
type lineError struct {
	file string
	line int
	text string
}

func (e lineError) Error() string {
	return fmt.Sprintf("%s:%d: %q has no \"=\"", e.file, e.line, e.text)
}

func loadSettings(name string) (map[string]string, error) {
	settings := map[string]string{}

	f, err := os.Open(name)
	if errors.Is(err, os.ErrNotExist) {
		return settings, nil
	}
	if err != nil {
		return nil, err
	}
	defer f.Close()

	number := 0
	scanner := bufio.NewScanner(f)
	for scanner.Scan() {
		number++
		line := strings.TrimSpace(scanner.Text())
		if line == "" || strings.HasPrefix(line, "#") {
			continue
		}

		i := strings.Index(line, "=")
		if i < 0 {
			return nil, lineError{file: name, line: number, text: line}
		}
		key := strings.TrimSpace(line[:i])
		value := strings.TrimSpace(line[i+1:])
		settings[key] = value
	}
	return settings, scanner.Err()
}

func main() {
	for _, name := range []string{"exercises/33/homework/settings.txt", "exercises/33/homework/no-settings.txt"} {
		settings, err := loadSettings(name)
		if err != nil {
			fmt.Println("Error:", err)
			var le lineError
			if errors.As(err, &le) {
				fmt.Printf("Look at line %d.\n", le.line)
			}
			continue
		}
		fmt.Printf("%s: %d settings\n", name, len(settings))
	}
}
