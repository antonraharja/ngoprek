# 21a. Errors and input — Homework solutions

The `.go` solution files are in `exercises/21/homework/solutions/`.

## Problem 1 — Yes or no

**Problem.** A read function that only accepts `y` or `n`, gives back a `bool`,
and reports when the input has run out.

**How to think about it.** It has the shape of `readInt`: a `for` loop that
calls `readLine`, passes the error on at once, and returns as soon as it has a
good answer. The only difference is the test. Two `if` lines catch `y` and `n`
and return. Anything else falls through to the message, and the loop asks again.
On the error path the `bool` does not matter, so return `false`.

**Worked solution.**

```go
package main

import (
	"bufio"
	"fmt"
	"os"
	"strings"
)

var reader = bufio.NewReader(os.Stdin)

// readLine prints the prompt and gives back one trimmed line. The error is
// not nil when there is no more input.
func readLine(prompt string) (string, error) {
	fmt.Print(prompt)
	text, err := reader.ReadString('\n')
	line := strings.TrimSpace(text)
	if err != nil && line == "" {
		return "", err
	}
	return line, nil
}

// readYesNo asks until the answer is y or n. The error is not nil when there
// is no more input.
func readYesNo(prompt string) (bool, error) {
	for {
		line, err := readLine(prompt)
		if err != nil {
			return false, err
		}
		if line == "y" {
			return true, nil
		}
		if line == "n" {
			return false, nil
		}
		fmt.Println("Please type y or n.")
	}
}

func main() {
	save, err := readYesNo("Save the game? (y/n) ")
	if err != nil {
		fmt.Println("No more input.")
		return
	}

	if save {
		fmt.Println("Saved.")
	} else {
		fmt.Println("Not saved.")
	}
}
```

A session.

Input:

```text
maybe
y
```

Output:

    Save the game? (y/n) maybe
    Please type y or n.
    Save the game? (y/n) y
    Saved.

A run with no input at all.

Output:

    Save the game? (y/n) No more input.

**Common mistakes.**

- Leaving out the `for`, so the function asks once. After
  `Please type y or n.` it reaches its end with nothing to return, and Go stops
  with `missing return`.
- Returning `false, nil` when the input runs out. Then `main` prints
  `Not saved.`, as if the player had typed `n`.

## Problem 2 — PIN check

**Problem.** A function that returns only an `error`, with two different ways
to fail.

**How to think about it.** Check one rule at a time, and return as soon as one
fails, as with the guard checks in Chapter 21. The length comes first, because a
PIN of the wrong length is wrong whatever it contains. `fmt.Errorf` puts the
length into the message. The value from `strconv.Atoi` is not needed, only
whether it worked, so `_` takes it. If both checks pass, return `nil`. The
solution prints from a small helper, `report`, so that `main` stays three lines.

**Worked solution.**

```go
package main

import (
	"errors"
	"fmt"
	"strconv"
)

func checkPIN(pin string) error {
	if len(pin) != 4 {
		return fmt.Errorf("PIN must have 4 digits, not %d", len(pin))
	}
	_, err := strconv.Atoi(pin)
	if err != nil {
		return errors.New("PIN must be a number")
	}
	return nil
}

func report(pin string) {
	err := checkPIN(pin)
	if err != nil {
		fmt.Printf("%s: %v\n", pin, err)
		return
	}
	fmt.Printf("%s: OK\n", pin)
}

func main() {
	report("1234") // 1234: OK
	report("12")   // 12: PIN must have 4 digits, not 2
	report("12ab") // 12ab: PIN must be a number
}
```

Output:

    1234: OK
    12: PIN must have 4 digits, not 2
    12ab: PIN must be a number

**Common mistakes.**

- Checking with `strconv.Atoi` first and forgetting the length. `"12"` then
  passes as a good PIN.
- Writing `errors.New("PIN must have 4 digits, not %d", len(pin))`.
  `errors.New` takes only a message, so Go stops with
  `too many arguments in call to errors.New`. Use `fmt.Errorf` to put a value in
  the message.
- Expecting `strconv.Atoi` to reject everything that is not a digit. It accepts
  a leading `+` or `-`, so `"+123"` passes as a good PIN. That is why the
  message says that the PIN must be a number, not that it holds only digits.

## Challenge — Percent

**Problem.** A function that returns a number and an error, with two different
ways to fail, and a caller that checks the error.

**How to think about it.** There are three outcomes, so there are three
`return` lines. Check for bad text first, because the range check needs a real
number. On success the error is `nil`. In the failure cases the number does not
matter, so return `0`.

**Worked solution.**

```go
package main

import (
	"errors"
	"fmt"
	"strconv"
)

func parsePercent(text string) (int, error) {
	number, err := strconv.Atoi(text)
	if err != nil {
		return 0, err
	}
	if number < 0 || number > 100 {
		return 0, errors.New("percent must be 0 to 100")
	}
	return number, nil
}

func report(text string) {
	percent, err := parsePercent(text)
	if err != nil {
		fmt.Println("Error:", err)
		return
	}
	fmt.Println("Percent:", percent)
}

func main() {
	report("85")
	report("abc")
	report("150")
}
```

Output:

    Percent: 85
    Error: strconv.Atoi: parsing "abc": invalid syntax
    Error: percent must be 0 to 100

The first error comes from `strconv.Atoi`, and `parsePercent` only passes it on.
The second is your own. `report` handles both in the same way, because to the
caller they are both just an `error`.

**Common mistakes.**

- Using `number` before checking `err`. When `err` is not `nil`, `number` is `0`,
  which looks like a valid percent.
- Writing `percent := parsePercent(text)`. The function gives two values, so Go
  stops with
  `assignment mismatch: 1 variable but parsePercent returns 2 values`.
- Printing the error inside `parsePercent`. Return it, and let the caller decide
  what to do.

## Done?

The next two chapters cover **slices** and **maps**, Go's built-in ways to hold
many values. Then **working with slices** for the ready-made slice tools,
**packages** for splitting code across files, and the Part 5 mini-project: a
text adventure.
