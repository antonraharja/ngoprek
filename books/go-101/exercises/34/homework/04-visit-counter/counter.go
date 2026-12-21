// Homework 34a, challenge: Visit counter. This file is finished.
//
// Run the tests from this folder:
//   cd exercises/34/homework/04-visit-counter
//   go test -v -cover

package counter

import (
	"errors"
	"fmt"
	"os"
	"strconv"
	"strings"
)

// Next reads a number from filename, adds 1, writes the new number back, and
// returns it. A file that does not exist yet counts as 0.
func Next(filename string) (int, error) {
	count := 0

	data, err := os.ReadFile(filename)
	if err != nil && !errors.Is(err, os.ErrNotExist) {
		return 0, err
	}
	if err == nil {
		count, err = strconv.Atoi(strings.TrimSpace(string(data)))
		if err != nil {
			return 0, fmt.Errorf("%s does not hold a number: %w", filename, err)
		}
	}

	count++
	err = os.WriteFile(filename, []byte(strconv.Itoa(count)+"\n"), 0644)
	if err != nil {
		return 0, err
	}
	return count, nil
}
