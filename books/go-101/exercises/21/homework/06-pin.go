// Homework 21a, problem 2: PIN check.
//
// Define checkPIN(pin string) error. It returns:
//   - an error made with fmt.Errorf, "PIN must have 4 digits, not <n>", when
//     the PIN does not have exactly 4 characters;
//   - an error made with errors.New, "PIN must contain only digits", when
//     strconv.Atoi cannot convert it;
//   - nil when the PIN is good.
//
// In main, check "1234", "12" and "12ab". For each one, print "<pin>: OK" or
// "<pin>: <the error>".
//
// You need the errors and strconv packages.
// Write the code that uses them first. When you save, VS Code adds the
// imports for you. An import added by hand before any code uses it is
// removed again when you save. The import block should end up as:
//   import (
//       "errors"
//       "fmt"
//       "strconv"
//   )
//
// Run with: go run exercises/21/homework/06-pin.go

package main

import "fmt"

// TODO: define checkPIN here, outside main.

func main() {
	// TODO: write your code here, in place of this placeholder line:
	fmt.Println("TODO: replace this line")
}
