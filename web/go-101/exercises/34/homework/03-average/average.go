// Homework 34a, problem 1: Average.
//
// This function has a bug. Run the tests, read the message, and fix the
// function. Then add the missing test in average_test.go.
//
// Run the tests from this folder:
//   cd exercises/34/homework/03-average
//   go test

package average

import "errors"

// ErrEmpty means there were no numbers to average.
var ErrEmpty = errors.New("no numbers to average")

// Of returns the average of numbers.
func Of(numbers []int) (float64, error) {
	if len(numbers) == 0 {
		return 0, ErrEmpty
	}

	sum := 0
	for _, n := range numbers {
		sum += n
	}
	return float64(sum / len(numbers)), nil
}
