// Homework 34, problem 1: Clamp test. This file is finished.
//
// Run the tests from this folder:
//   cd exercises/34/homework/01-clamp-test
//   go test -v

package clamp

// Clamp returns x, kept inside the range from lo to hi.
func Clamp(x int, lo int, hi int) int {
	if x < lo {
		return lo
	}
	if x > hi {
		return hi
	}
	return x
}
