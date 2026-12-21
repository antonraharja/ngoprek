# 21a. Errors and input

Chapter 21 showed how to write your own functions. This page keeps a promise
from Part 3: it explains the second value from `strconv.Atoi` and
`ReadString`, the one you have been throwing away with `_`. It covers the
`error` type, making your own errors, noticing that the input has run out, and
putting the reading lines in functions of their own.

## Errors: the second value

`strconv.Atoi` gives back two values: the number, and a report of whether the
conversion worked. That report has the type **`error`**. It holds one of two
things: **`nil`**, a Go word meaning "nothing here", when all went well, or a
description of the problem. Keep it in a variable, usually called `err`, and
check it on the very next line:

```go
number, err := strconv.Atoi(text)
if err != nil {
	fmt.Println("That is not a whole number.")
	return
}
```

Read `err != nil` as "there is an error". This is
`exercises/21/05-check-atoi.go`, inside `main`:

```go
reader := bufio.NewReader(os.Stdin)

fmt.Print("Enter a whole number: ")
text, _ := reader.ReadString('\n')

number, err := strconv.Atoi(strings.TrimSpace(text))
if err != nil {
	fmt.Println("That is not a whole number.")
	fmt.Println("The error says:", err)
	return
}

fmt.Println("You typed the number", number)
```

A `return` inside `main` ends the program. Here are three runs. The first one
types `0`.

Input:

```text
0
```

Output:

    Enter a whole number: 0
    You typed the number 0

The second run types `abc`.

Input:

```text
abc
```

Output:

    Enter a whole number: abc
    That is not a whole number.
    The error says: strconv.Atoi: parsing "abc": invalid syntax

The third run presses only Enter, so the line is empty.

Output:

    Enter a whole number:
    That is not a whole number.
    The error says: strconv.Atoi: parsing "": invalid syntax

This fixes the problem from Chapters 14 and 17: a real `0` and bad text no
longer look the same, because you ask `err` and not the number. When `err` is
not `nil`, the number is not an answer, so do not use it.

`strconv.ParseFloat` works the same way:

```go
x, err := strconv.ParseFloat("abc", 64)
fmt.Println(x)   // 0
fmt.Println(err) // strconv.ParseFloat: parsing "abc": invalid syntax
```

The `err` also catches the exception Chapter 15 mentioned, a whole number too
large for an int:

```go
n, err := strconv.Atoi("99999999999999999999")
fmt.Println(n)   // 9223372036854775807
fmt.Println(err) // strconv.Atoi: parsing "99999999999999999999": value out of range
```

Go will not let you forget about `err` by accident. A variable you never use
stops the program from compiling, as Chapter 10 showed, so you either check
`err` or throw it away on purpose with `_`:

```go
number, err := strconv.Atoi("42")
fmt.Println(number)
```

Output:

    declared and not used: err

## Returning your own errors

Your own functions can report a problem in the same way. Add `error` as the last
return type. On failure, return an error made with `errors.New`, from the
`errors` package. On success, return `nil`:

```go
func safeDivide(a int, b int) (int, error) {
	if b == 0 {
		return 0, errors.New("cannot divide by zero")
	}
	return a / b, nil
}
```

When a value must go first, `0` fills its place on failure. To put values into
the message, use `fmt.Errorf`, which takes the same verbs as `fmt.Sprintf`. A
function that has only a problem to report returns just the `error`:

```go
func checkLevel(level int) error {
	if level < 1 || level > 99 {
		return fmt.Errorf("level %d is not from 1 to 99", level)
	}
	return nil
}
```

The caller checks at once, as it does with `strconv.Atoi`.
`exercises/21/06-your-own-errors.go` calls both.

Output:

    Result: 3
    Error: cannot divide by zero
    <nil>
    level 150 is not from 1 to 99

The last two lines show the two things an `error` can hold. `nil` prints as
`<nil>`.

::: try-this
Open `exercises/21/06-your-own-errors.go`. Add a function `checkAge` that
returns an error when its argument is below 0, and `nil` otherwise. Call it from
`main` with both kinds of value.
:::

## Noticing that the input has run out

Chapter 20 warned that a validation loop prints its message forever when the
input runs out. This happens when input comes from a file instead of the
keyboard. At the keyboard, pressing **Ctrl + Z** and then **Enter** on Windows,
or **Ctrl + D** on Ubuntu, ends the input in the same way.

The second value from `ReadString` reports this. It is an `error` that is not
`nil` when there is no more to read:

```go
text, err := reader.ReadString('\n')
line := strings.TrimSpace(text)
if err != nil && line == "" {
	fmt.Println("No more input.")
	break
}
```

The check has two parts because the last line of a file may have no line ending.
`ReadString` then gives you that text *and* an error together, and the text is
still good. Only an error with no text means that the input has run out.

This is `exercises/21/07-read-until-end.go`, inside `main`:

```go
reader := bufio.NewReader(os.Stdin)

total := 0
for {
	fmt.Print("Number: ")
	text, err := reader.ReadString('\n')
	line := strings.TrimSpace(text)
	if err != nil && line == "" {
		fmt.Println("No more input.")
		break
	}

	number, err := strconv.Atoi(line)
	if err != nil {
		fmt.Println("Skipped:", line)
		continue
	}
	total += number
}

fmt.Println("Total:", total)
```

A session, where the input runs out after the `7`.

Input:

```text
5
abc
7
```

Output:

    Number: 5
    Number: abc
    Skipped: abc
    Number: 7
    Number: No more input.
    Total: 12

Look at `number, err := strconv.Atoi(line)`. `err` already exists in this round,
but `number` is new, so `:=` is allowed, and `err` is simply reused. It is the
same rule as in Chapter 15.

Now the validation loop can be finished. Chapter 20 said its range check could
not accept `0` as a good answer. With `err`, it can, and the loop stops when the
input runs out. This is `exercises/21/09-validate-volume.go`, inside `main`:

```go
reader := bufio.NewReader(os.Stdin)

var volume int
for {
	fmt.Print("Volume (0 to 10): ")
	text, err := reader.ReadString('\n')
	line := strings.TrimSpace(text)
	if err != nil && line == "" {
		fmt.Println("No more input.")
		return
	}

	volume, err = strconv.Atoi(line)
	if err == nil && volume >= 0 && volume <= 10 {
		break
	}
	fmt.Println("That is not a volume from 0 to 10.")
}

fmt.Println("Volume set to", volume)
```

A session.

Input:

```text
abc
150
0
```

Output:

    Volume (0 to 10): abc
    That is not a volume from 0 to 10.
    Volume (0 to 10): 150
    That is not a volume from 0 to 10.
    Volume (0 to 10): 0
    Volume set to 0

## Putting the reading lines in a function

Chapter 15 repeated the reading lines for each value, and promised a better way.
Here it is, in `exercises/21/08-read-functions.go`:

```go
// Chapter 21a example: the input-reading lines, in functions of their own.
// Run with: go run exercises/21/08-read-functions.go

package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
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

// readInt asks until it gets a whole number. The error is not nil when
// there is no more input.
func readInt(prompt string) (int, error) {
	for {
		line, err := readLine(prompt)
		if err != nil {
			return 0, err
		}

		number, err := strconv.Atoi(line)
		if err == nil {
			return number, nil
		}
		fmt.Println("That is not a whole number.")
	}
}

func main() {
	a, err := readInt("First number:  ")
	if err != nil {
		fmt.Println("No more input.")
		return
	}

	b, err := readInt("Second number: ")
	if err != nil {
		fmt.Println("No more input.")
		return
	}

	fmt.Printf("Sum: %d\n", a+b)
}
```

Several things from Chapter 21 and this page meet here:

- `reader` moved outside `main`, using `var`, because `readLine` needs it too. A
  program should still make only one, because a reader reads ahead and keeps
  text it has not handed out yet, which a second reader would never see.
- `readLine` does the prompt, the read, the trim and the check. It returns the
  line and an error.
- `readInt` calls `readLine`, and asks again until it gets a whole number. When
  `err` is not `nil`, it passes the error on to its caller.
- `main` now says what it wants, and checks for the input running out.

A session.

Input:

```text
3
abc
4
```

Output:

    First number:  3
    Second number: abc
    That is not a whole number.
    Second number: 4
    Sum: 7

A run with no input at all.

Output:

    First number:  No more input.

The Part 1 mini-project showed a function that was not part of Go:

```go
guess := readGuess()
```

Now you can write it. It is one line, because a `return` can pass on all the
values from another call:

```go
func readGuess() (int, error) {
	return readInt("Guess: ")
}
```

Because reading can fail, the real call has two values to receive, and it checks
the error:

```go
guess, err := readGuess()
if err != nil {
	fmt.Println("No more input. The number was", target)
	return
}
```

`exercises/21/10-read-guess.go` is the whole Number Guessing Game written this
way. Unlike the version in Part 4, `abc` is no longer counted as a guess.

::: try-this
Open `exercises/21/08-read-functions.go`. Add a function `readFloat` that works
like `readInt` but uses `strconv.ParseFloat`, and use it to ask for a price.
:::

## Homework

Homework starters are in `exercises/21/homework/`. Each one runs as it is and
prints a placeholder line. Write your functions outside `main`.

::: homework
### Problem 1 — Yes or no

Open `exercises/21/homework/05-yes-no.go`. `reader` and `readLine` are
provided. Write `readYesNo(prompt string) (bool, error)`, which asks until the
answer is `y` or `n`, and returns `true` for `y` and `false` for `n`. Any other
answer prints `Please type y or n.` and asks again. When the input runs out,
pass the error from `readLine` on. In `main`, ask `Save the game? (y/n)`, and
print `Saved.`, `Not saved.` or `No more input.`

### Problem 2 — PIN check

Open `exercises/21/homework/06-pin.go`. Write `checkPIN(pin string) error`,
which has two ways to fail:

- If the PIN does not have exactly 4 characters, it returns an error from
  `fmt.Errorf` with the length in it: `PIN must have 4 digits, not 2`.
- If `strconv.Atoi` cannot convert it, it returns
  `PIN must be a number`, from `errors.New`.

Otherwise it returns `nil`. Check `"1234"`, `"12"` and `"12ab"`, and print
`<pin>: OK` or `<pin>: <the error>` for each.

### Challenge — Percent

Open `exercises/21/homework/04-percent.go`. Write
`parsePercent(text string) (int, error)`. It converts `text` to an int and
returns that number with a `nil` error. If the text is not a number, it returns
the error from `strconv.Atoi`. If the number is below `0` or above `100`, it
returns your own error from `errors.New`. Write a second function `report` that
calls it, checks the error at once, and prints the result. Call `report` with
`"85"`, `"abc"` and `"150"`.
:::

Stuck or finished? Open the [homework solutions
page](21a-errors-and-input-solutions.html).

That is the end of Chapter 21. The next chapter is [Chapter 22 — Slices](22-slices.html).
