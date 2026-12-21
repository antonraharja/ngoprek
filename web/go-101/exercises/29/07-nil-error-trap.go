// Chapter 29a example: a nil pointer inside an error is not a nil error.
// Run with: go run exercises/29/07-nil-error-trap.go

package main

import "fmt"

type levelError struct {
	level int
}

func (e *levelError) Error() string {
	return fmt.Sprintf("level %d is not from 1 to 99", e.level)
}

// checkLevelWrong keeps a *levelError, and returns it even when it is nil.
func checkLevelWrong(level int) error {
	var problem *levelError
	if level < 1 || level > 99 {
		problem = &levelError{level: level}
	}
	return problem
}

// checkLevel returns a literal nil when there is no problem.
func checkLevel(level int) error {
	if level < 1 || level > 99 {
		return &levelError{level: level}
	}
	return nil
}

func main() {
	err := checkLevelWrong(7)
	fmt.Println(err != nil) // true, although level 7 is fine

	err = checkLevel(7)
	fmt.Println(err != nil) // false
}
