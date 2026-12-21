// Chapter 34a example: testing a function that returns an error.
//
// Run its tests from this folder:
//   cd exercises/34/examples/03-testing-errors
//   go test -v

package percent

import (
	"errors"
	"fmt"
	"strconv"
	"strings"
)

// ErrOutOfRange means the number was not from 0 to 100.
var ErrOutOfRange = errors.New("percent must be from 0 to 100")

// Parse turns text such as "85" or "85%" into a number from 0 to 100.
func Parse(text string) (int, error) {
	text = strings.TrimSpace(text)
	text = strings.TrimSuffix(text, "%")

	number, err := strconv.Atoi(text)
	if err != nil {
		return 0, fmt.Errorf("%q is not a number", text)
	}
	if number < 0 || number > 100 {
		return 0, fmt.Errorf("%d: %w", number, ErrOutOfRange)
	}
	return number, nil
}
