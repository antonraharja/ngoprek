# 16. if, else and switch

So far, programs ran the same way every time. This chapter adds a
**condition**: a question answered `true` or `false`. That answer decides
which block of code runs. As before, short examples show only the lines
that go inside `main`.

## Comparing values

Conditions are built from comparison operators. Each compares two values
and gives a bool.

| Operator | Meaning                                    |
|----------|--------------------------------------------|
| `==`     | equal to                                   |
| `!=`     | not equal to                               |
| `<`      | less than                                  |
| `>`      | greater than                               |
| `<=`     | less than or equal to                      |
| `>=`     | greater than or equal to                   |

```go
fmt.Println(7 == 7)     // true
fmt.Println(7 == 8)     // false
fmt.Println("a" == "A") // false (case matters)
fmt.Println(7 != 8)     // true
fmt.Println(3 < 5)      // true
fmt.Println(3 >= 3)     // true
```

::: warn
The equality operator is `==` (two equals signs). A single `=` is
**assignment**, which changes a variable. So `if x = 7 {` stops with:

    syntax error: cannot use assignment x = 7 as value

The fix is `if x == 7 {`.
:::

## The `if` statement

`if` runs a block of code only when its condition is true.

```go
age := 16
if age >= 18 {
	fmt.Println("You can vote.")
}
```

Read it left to right: *if the age is at least 18, print the message*. Here
`age` is 16, so the program prints nothing.

Three rules of the shape:

- There are **no parentheses** around the condition. You may type them, and
  Go accepts them, but the VS Code extension removes them when you save (it
  runs a tool called `gofmt`).
- The **braces are required**, even around a single line. Leave them out and
  Go stops with `syntax error: unexpected newline, expected { after if clause`.
- The opening `{` goes on the **same line** as `if`. You saw why in
  Chapter 10: the end of a line can end a statement. On a line of its own,
  the `{` gives the same error.

Indent the body with a tab. `gofmt` and the VS Code extension do this for
you. The indentation is for people; the braces are what tell Go where the
block ends.

## `else` for the other case

`else` runs when the condition is false. With `if`, it covers both
possibilities exactly once:

```go
age := 16
if age >= 18 {
	fmt.Println("You can vote.")
} else {
	fmt.Println("Not old enough to vote yet.")
}
```

Output:

    Not old enough to vote yet.

Exactly one `fmt.Println` runs, never both.

`else` must sit on the same line as the closing `}` of the `if`. It looks
reasonable to write it like this:

```go
if age >= 18 {
	fmt.Println("You can vote.")
}
else {
	fmt.Println("Not old enough to vote yet.")
}
```

but the `}` at the end of its line finishes the whole `if` statement, so
Go then finds an `else` with nothing to belong to.

::: try-this
Open `exercises/16/02-else-on-new-line.go`. It does not compile. The first
run prints:

    # command-line-arguments
    exercises\16\02-else-on-new-line.go:15:2: syntax error: unexpected else, expected }

Line 15, column 2 is the `else`. Move it up so the line reads `} else {`,
and run the file again.
:::

## `else if` for chains

For more than two cases, chain them with `else if`. Go tries each in order
and stops at the first true one:

```go
score := 73
if score >= 90 {
	fmt.Println("Grade: A")
} else if score >= 80 {
	fmt.Println("Grade: B")
} else if score >= 70 {
	fmt.Println("Grade: C")
} else if score >= 60 {
	fmt.Println("Grade: D")
} else {
	fmt.Println("Grade: F")
}
```

Order matters: Go takes the *first* match. With `score >= 60` on top, every
passing grade would get a `D`, and nobody would see A, B, or C.

::: try-this
Open `exercises/16/01-grade.go`. Change the `score` and run it. Try values
right at the boundaries (60, 70, 80, 90) to confirm `>=` includes them.
:::

## A variable made inside a block

A variable declared with `:=` inside a block exists only until that block's
closing `}`. This looks fine but does not compile:

```go
score := 73
if score >= 60 {
	result := "pass"
} else {
	result := "fail"
}
fmt.Println(result)
```

    result declared and not used
    result declared and not used
    undefined: result

There are two separate variables called `result` here, one in each block,
and neither is read. By the last line both are gone. The fix is to declare
the variable *before* the `if`, and use plain `=` inside the blocks:

```go
score := 73
var result string
if score >= 60 {
	result = "pass"
} else {
	result = "fail"
}
fmt.Println(result) // pass
```

`var` with no value, from Chapter 11, is the usual way to write this. You
will use this shape often.

## `switch` for one value and many cases

When a chain keeps comparing the same value, `switch` says it more cleanly.
This is `exercises/16/03-switch.go`:

```go
class := "Mage"

switch class {
case "Warrior":
	fmt.Println("Starts with a sword.")
case "Mage":
	fmt.Println("Starts with a staff.")
case "Rogue", "Thief":
	fmt.Println("Starts with a dagger.")
default:
	fmt.Println("Starts with nothing.")
}
```

Output:

    Starts with a staff.

Go compares `class` with each `case` from top to bottom and runs the first
one that matches. Details worth knowing:

- A case **does not fall through**. When its lines finish, the whole `switch`
  is finished, and Go moves on to the code after it. You do not write
  anything to stop it. (Go has a `fallthrough` keyword that overrides this.
  You will rarely need it, and this book does not use it.)
- One case can list several values, separated by commas, as `"Rogue", "Thief"`
  does.
- `default` runs when no case matches. It is optional, and is the `else` of a
  `switch`.

::: try-this
Open `exercises/16/03-switch.go`. Set `class` to `"Thief"` and run it, then
to `"Cook"`. Which case runs each time?
:::

## `switch` with no value

Write `switch` with no value, and each `case` holds its own condition. Go
runs the first case whose condition is true. It is the same decision as an
`if` chain, in a tidier form:

```go
score := 73

switch {
case score >= 90:
	fmt.Println("Grade: A")
case score >= 80:
	fmt.Println("Grade: B")
case score >= 70:
	fmt.Println("Grade: C")
case score >= 60:
	fmt.Println("Grade: D")
default:
	fmt.Println("Grade: F")
}
```

Output:

    Grade: C

Compare it with the `else if` chain earlier: same order, same result. Use
whichever reads better. Most Go programmers prefer `switch` once a chain has
more than two or three branches. The file is
`exercises/16/04-switch-no-value.go`.

::: warn
A condition belongs in a `switch` with **no** value. Keeping the value there
fails, because Go would have to compare an int with a bool:

```go
score := 73
switch score {
case score >= 90:
	fmt.Println("Grade: A")
}
```

    cannot convert score >= 90 (untyped bool value) to type int
:::

## Combining conditions with `&&`, `||`, `!`

Sometimes one comparison is not enough. Go has three logical operators that
combine bools:

| Operator | Meaning                                       |
|----------|-----------------------------------------------|
| `&&`     | true if **both** sides are true               |
| `\|\|`   | true if **either** side is true               |
| `!`      | flips true to false and false to true         |

```go
level := 12
hasKey := true

if level >= 10 && hasKey {
	fmt.Println("You can enter the dungeon.")
}

if level < 10 || !hasKey {
	fmt.Println("You are blocked.")
}
```

Output:

    You can enter the dungeon.

This is `exercises/16/05-and-or-not.go`. Read `&&` as "and", `||` as "or",
and `!hasKey` as "not has key".

## Deciding from text

Chapter 14 said that `strings.Contains` pairs naturally with `if`. Because it
gives a bool, the call can be the whole condition:

```go
message := "a dragon is sleeping in the cave"

if strings.Contains(message, "dragon") {
	fmt.Println("Be careful.")
} else {
	fmt.Println("All clear.")
}
```

Output:

    Be careful.

The same goes for `strings.HasPrefix` and `strings.HasSuffix`:

```go
command := "go north"
if strings.HasPrefix(command, "go ") {
	fmt.Println("You walk.")
}
```

Output:

    You walk.

To check whether the user typed anything at all, compare with the empty
string. Only a bool can go in an `if`, a rule that Chapter 17 looks at more
closely, so the comparison has to be written out. If the user presses Enter
without typing a name:

```go
reader := bufio.NewReader(os.Stdin)

fmt.Print("What is your name? ")
text, _ := reader.ReadString('\n')
name := strings.TrimSpace(text)

if name != "" {
	fmt.Println("Hello, " + name)
} else {
	fmt.Println("No name was entered.")
}
```

Output:

    What is your name?
    No name was entered.

::: try-this
Open `exercises/16/07-empty-answer.go` and run it twice: once with a name, and
once pressing Enter straight away. Then open `exercises/16/06-contains.go`
and change the word in `message` so the other branch runs.
:::

## Homework

Homework starters are in `exercises/16/homework/`. Each one runs as it is and
prints a placeholder line. When a problem reads input, the top comment of the
starter shows the imports you need.

::: homework
### Problem 1 — Even or odd

Open `exercises/16/homework/01-even-or-odd.go`. Prompt for a number. Print
`even` or `odd` based on whether `n % 2` is `0`.

### Problem 2 — Level gate

Open `exercises/16/homework/02-level-gate.go`. Two variables sit at the top:
`level` (a number) and `hasKey` (a bool). Print
`You can enter the dungeon.` only when the player is at least level 10
**and** has the key. Otherwise print one of:

- `Level too low.` (if the level alone is the problem),
- `Missing the key.` (if the level is fine but the key is missing),
- `Level too low and missing the key.` (if both are wrong).

### Problem 3 — Grade letter

Open `exercises/16/homework/03-grade-letter.go`. Prompt for a score (0 to
100). Print the grade letter A, B, C, D, or F using the same cutoffs as the
example in this chapter. Use a `switch` with no value.

### Challenge — Largest of three

Open `exercises/16/homework/04-largest-of-three.go`. Three variables hold
three numbers. Print the largest, using `if` and the comparison operators. Go
has a built-in `max`, but do not use it here; working out the comparisons is
the point. The twist: handle ties cleanly (if two numbers tie for largest,
print that value once).
:::

Stuck or finished? Open the
[homework solutions page](16-if-else-switch-solutions.html).
