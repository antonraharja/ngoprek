// Homework 33a, challenge: A score file checker. Solution.
//
// Build with: go build -o check.exe exercises/33/homework/solutions/04-check-scores.go  (Windows)
//         or: go build -o check exercises/33/homework/solutions/04-check-scores.go      (Ubuntu)
// Run with:   go run exercises/33/homework/solutions/04-check-scores.go exercises/33/scores.txt exercises/33/homework/messy-scores.txt

package main

import (
	"bufio"
	"errors"
	"fmt"
	"os"
	"strconv"
	"strings"
)

var errUsage = errors.New("wrong usage")

// lineError reports one bad line in a scores file.
type lineError struct {
	file    string
	line    int
	problem string
}

func (e lineError) Error() string {
	return fmt.Sprintf("%s:%d: %s", e.file, e.line, e.problem)
}

func main() {
	err := run(os.Args[1:])
	if errors.Is(err, errUsage) {
		fmt.Fprintln(os.Stderr, "usage: check FILE...")
		os.Exit(2)
	}
	if err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
}

func run(args []string) error {
	if len(args) == 0 {
		return errUsage
	}

	var problems []error
	for _, name := range args {
		err := checkFile(name)
		if err != nil {
			problems = append(problems, err)
			continue
		}
		fmt.Printf("%s: ok\n", name)
	}
	return errors.Join(problems...)
}

// checkFile returns every problem in one file, or nil if it is good.
func checkFile(name string) error {
	f, err := os.Open(name)
	if err != nil {
		return err
	}
	defer f.Close()

	var problems []error
	number := 0
	scanner := bufio.NewScanner(f)
	for scanner.Scan() {
		number++
		line := strings.TrimSpace(scanner.Text())
		if line == "" {
			continue
		}

		problem := checkLine(line)
		if problem != "" {
			problems = append(problems, lineError{file: name, line: number, problem: problem})
		}
	}

	err = scanner.Err()
	if err != nil {
		problems = append(problems, fmt.Errorf("%s: %w", name, err))
	}
	return errors.Join(problems...)
}

// checkLine returns what is wrong with one line, or "" if nothing is.
func checkLine(line string) string {
	fields := strings.Fields(line)
	if len(fields) != 2 {
		return "want a name and a score"
	}
	points, err := strconv.Atoi(fields[1])
	if err != nil {
		return fmt.Sprintf("score %q is not a whole number", fields[1])
	}
	if points < 0 {
		return fmt.Sprintf("score %d is below 0", points)
	}
	return ""
}
