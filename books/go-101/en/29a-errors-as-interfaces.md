# 29a. Errors as interfaces

Chapter 29 showed interfaces, and `fmt.Stringer` from the standard library. The
type you have used most since Chapter 21a is an interface too: `error`. This
page shows what `error` is, how to make your own error types that carry more
than a message, a trap with nil pointers, and how to ask an interface for the
value inside it.

## `error` is an interface

Chapter 21a said that an `error` holds `nil` or a description of the problem. Now
you can see what it is. It is declared like this:

```go
type error interface {
	Error() string
}
```

So any type with an `Error() string` method is an error, and `nil` means that
the interface holds nothing. That is why `fmt.Println(err)` prints the message:
`fmt` checks for this method too. Your own type can hold more than a message.
Here is `checkLevel` from Chapter 21a with one, in
`exercises/29/06-custom-error.go`:

```go
type levelError struct {
	level int
}

func (e levelError) Error() string {
	return fmt.Sprintf("level %d is not from 1 to 99", e.level)
}

func checkLevel(level int) error {
	if level < 1 || level > 99 {
		return levelError{level: level}
	}
	return nil
}

func main() {
	err := checkLevel(7)
	fmt.Println(err) // <nil>

	err = checkLevel(150)
	if err != nil {
		fmt.Println("Error:", err) // Error: level 150 is not from 1 to 99
	}
}
```

The caller checks `err != nil` as always. For most programs, `errors.New` and
`fmt.Errorf` are all you need.

::: warn
An interface that holds a nil pointer is not `nil`. It still holds something: a
pointer of type `*levelError` that happens to lead nowhere. Here `Error` has a
pointer receiver, and the function returns its pointer even when nothing went
wrong:

```go
type levelError struct {
	level int
}

func (e *levelError) Error() string {
	return fmt.Sprintf("level %d is not from 1 to 99", e.level)
}

func checkLevelWrong(level int) error {
	var problem *levelError
	if level < 1 || level > 99 {
		problem = &levelError{level: level}
	}
	return problem
}

func main() {
	err := checkLevelWrong(7)
	fmt.Println(err != nil) // true, although level 7 is fine
}
```

The caller sees an error where there is none. For "no error", always write
`return nil`, never a nil pointer of your own error type.
`exercises/29/07-nil-error-trap.go` shows both versions.
:::

## Asking for the real type

Sometimes you need the value inside an interface. A **type assertion** asks for
it, with the same `v, ok` shape as a map lookup:

```go
bad, ok := err.(levelError)
if ok {
	fmt.Println("The level was", bad.level) // The level was 150
}
```

`ok` is `false` if the interface holds some other type.

A **type switch** does the same for several types at once. It looks like the
`switch` from Chapter 16, with `.(type)` in place of a value, and each `case`
names a type. This is `exercises/29/08-type-switch.go`, with the `levelError`
and `checkLevel` from above:

```go
func explain(err error) {
	switch e := err.(type) {
	case nil:
		fmt.Println("No error.")
	case levelError:
		fmt.Println("Bad level:", e.level)
	default:
		fmt.Println("Other error:", e)
	}
}

func main() {
	explain(checkLevel(7))                  // No error.
	explain(checkLevel(150))                // Bad level: 150
	explain(errors.New("the disk is full")) // Other error: the disk is full
}
```

Output:

    No error.
    Bad level: 150
    Other error: the disk is full

In each `case`, `e` has that case's type, so `e.level` works in the
`levelError` case. `case nil` catches an interface that holds nothing, and
`default` catches every other type.

::: try-this
Open `exercises/29/08-type-switch.go`. Add a second error type, `nameError`,
with a `name` field and its own `Error()` method. Add a `case nameError:` to
`explain` that prints the name, and call `explain` with a `nameError` in
`main`.
:::

Reach for these rarely. If you find yourself asking which type you have, a
method on the interface is usually the better answer. You will see type switches
mostly in other people's code.

## Homework

Homework starters are in `exercises/29/homework/`. Each one runs as it is and
prints a placeholder line.

::: homework
### Problem 1 — Age error

Open `exercises/29/homework/05-age-error.go`. Build an `ageError` struct with
an `age` field, and give it an `Error()` method that returns
`age <age> is below 0` for an age below 0, and `age <age> is above 150`
otherwise. Write `checkAge(age int) error`, which returns an `ageError` when the
age is below 0 or above 150, and `nil` otherwise. Check 30, -3 and 200, and
print `<age>: OK` or `<age>: <the error>` for each.

### Problem 2 — Not enough gold

Open `exercises/29/homework/06-not-enough-gold.go`. The `goldError` type is
provided. Its `need` field says how much gold is missing, and its message is
only `not enough gold`. Write `buy(gold int, price int) (int, error)`, which
returns the gold left after paying, or the gold unchanged and a `goldError`
when there is not enough.

Try to buy a 50 gold sword with 30 gold, then with 80 gold. On success, print
`Bought. <gold> gold left.` On an error, ask the error for its real type with a
type assertion, and print `You need <need> more gold.`
:::

Stuck or finished? Open the [homework solutions
page](29a-errors-as-interfaces-solutions.html).

That is the end of Chapter 29. The next chapter is [Chapter 30 — Designing a small type](30-designing-a-type.html).
