# 29a. Errors as interfaces — Homework solutions

The `.go` solution files are in `exercises/29/homework/solutions/`.

## Problem 1 — Age error

**Problem.** Your own error type whose message depends on the value it holds.

**How to think about it.** Any type with an `Error() string` method is an
`error`. The method is an ordinary method, so it can decide what to say: an
`if` on `e.age` picks one of two messages, and `fmt.Sprintf` puts the age in.
`checkAge` returns an `ageError` value as its `error`, or `nil` when the age is
fine. The caller prints the error with `%v`, and `fmt` calls `Error()` for the
text.

**Worked solution.**

```go
package main

import "fmt"

type ageError struct {
	age int
}

func (e ageError) Error() string {
	if e.age < 0 {
		return fmt.Sprintf("age %d is below 0", e.age)
	}
	return fmt.Sprintf("age %d is above 150", e.age)
}

func checkAge(age int) error {
	if age < 0 || age > 150 {
		return ageError{age: age}
	}
	return nil
}

func report(age int) {
	err := checkAge(age)
	if err != nil {
		fmt.Printf("%d: %v\n", age, err)
		return
	}
	fmt.Printf("%d: OK\n", age)
}

func main() {
	report(30)  // 30: OK
	report(-3)  // -3: age -3 is below 0
	report(200) // 200: age 200 is above 150
}
```

Output:

    30: OK
    -3: age -3 is below 0
    200: age 200 is above 150

**Common mistakes.**

- Naming the method `error()`, with a small letter. Then `ageError` has no
  `Error` method, and `return ageError{age: age}` stops with
  `ageError does not implement error (missing method Error)`.
- Returning `ageError{}` with no age. The field is `0`, so the message says
  `age 0 is above 150`.

## Problem 2 — Not enough gold

**Problem.** A function that returns an error with extra information, and a
caller that reads it.

**How to think about it.** The message alone does not say how much gold is
missing, but the `goldError` value does, in its `need` field. `buy` fills it in:
`price - gold`. The caller only has an `error`, and an interface only has its
methods, so `err.need` does not work. The type assertion
`short, ok := err.(goldError)` gets the `goldError` out, and `short.need` is
then a normal field. The `else` handles any other kind of error, in case `buy`
ever returns one.

**Worked solution.**

```go
package main

import "fmt"

type goldError struct {
	need int
}

func (e goldError) Error() string {
	return "not enough gold"
}

func buy(gold int, price int) (int, error) {
	if gold < price {
		return gold, goldError{need: price - gold}
	}
	return gold - price, nil
}

func tryBuy(gold int) {
	left, err := buy(gold, 50)
	if err != nil {
		short, ok := err.(goldError)
		if ok {
			fmt.Printf("You need %d more gold.\n", short.need)
		} else {
			fmt.Println("Error:", err)
		}
		return
	}
	fmt.Printf("Bought. %d gold left.\n", left)
}

func main() {
	tryBuy(30) // You need 20 more gold.
	tryBuy(80) // Bought. 30 gold left.
}
```

Output:

    You need 20 more gold.
    Bought. 30 gold left.

**Common mistakes.**

- Writing `err.need`. Go stops with
  `err.need undefined (type error has no field or method need)`. Ask for the real
  type first.
- Asserting `err.(*goldError)`. `buy` returns a `goldError` value, not a
  pointer, so `ok` is `false`, and the program prints `Error: not enough gold`.
  The type in the assertion must be the one the function returned.

## Done?

You can make your own error types, and ask an interface for the value inside
it. The last chapter of Part 6, **Designing a small type**, asks how to
make a type safe and pleasant to use.
