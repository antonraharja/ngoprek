# 09. The print toolkit

Since Chapter 7, `fmt.Println` has been your window into a running
program. It does more than show one string, and it has two relatives,
`fmt.Print` and `fmt.Printf`. This chapter collects the tricks you use
from here on: several values at once, controlling what goes between them,
and blank lines.

As before, short examples show only the lines that go inside `main`.

## Several values, separated by spaces

Separate values with commas to pass `fmt.Println` more than one. It prints
them on one line with a **space** between each:

```go
fmt.Println("Name", "Level", "HP")
fmt.Println("Keiko", 7, 95)
```

Output:

    Name Level HP
    Keiko 7 95

Two things to notice. Values can be different types — strings and numbers
mixed freely. And numbers need no quotes; `7` is a number, `"7"` a
string.

## Controlling the separator

`fmt.Println` always uses a single space between values, and there is no
setting to change that. To put something else between them, glue one
string together yourself with `+` and include the separator in it:

```go
fmt.Println("Name" + ", " + "Level" + ", " + "HP")
fmt.Println("Keiko" + ", " + "7" + ", " + "95")
```

Output:

    Name, Level, HP
    Keiko, 7, 95

`+` only glues strings to strings, which is why the numbers are written
`"7"` and `"95"` here, with quotes. Without the quotes, as in
`"Keiko" + 7`, Go stops with this error.

Output:

    invalid operation: "Keiko" + 7 (mismatched types untyped string and untyped int)

Glue adds nothing by itself, so each space or comma has to be in one of
the strings.

::: try-this
Open `exercises/09/01-comma-vs-glue.go`. It prints three values twice:
once with commas, once glued with `+`. Run it and compare the two
outputs. They match, but only because the glued version spells out each
`" "`. Remove one `+ " "` (the plus sign and the space string after it)
and run it again.
:::

## Controlling the ending

`fmt.Println` puts a new line at the end. Its relative `fmt.Print` does
not. A new line appears only if you write one yourself, as `\n` inside a
string:

```go
fmt.Print("Loading")
fmt.Print("... done\n")
```

Output:

    Loading... done

Both calls land on the same line because the first one did not end with a
new line.

`fmt.Print` also treats spaces differently. It adds a space between two
values only when **neither** of them is a string:

```go
fmt.Print("Name", "Level", "HP", "\n")
fmt.Print("Keiko", 7, 95, "\n")
```

Output:

    NameLevelHP
    Keiko7 95

There is a space between `7` and `95`, because both are numbers, and none
anywhere else.

## `fmt.Printf`: building a line exactly

For full control of spacing and layout, use **`fmt.Printf`** (the `f` is
for "formatted"). The first argument is a string with markers in it, and
the values to drop in follow it, in order:

- `%s` marks a place for a string.
- `%d` marks a place for a whole number.

```go
fmt.Printf("%s has %d HP at level %d\n", "Keiko", 95, 7)
```

Output:

    Keiko has 95 HP at level 7

With `fmt.Printf` there is no automatic separator — you decide what goes
between the pieces, spaces included. It also takes numbers directly,
without quotes. Like `fmt.Print`, it adds no new line, so end the string
with `\n`.

## Commas, `+` or `fmt.Printf`: which to use?

All are fine. A rough guide:

- **Commas**: quickest when space-separated output is good enough
  (debugging, quick checks).
- **`+`**: for gluing a few strings when you want no space, or a different
  separator.
- **`fmt.Printf`**: for a polished sentence with exact spacing and
  punctuation, like `Keiko has 95 HP`.

```go
fmt.Println("Keiko", "has", 95, "HP")     // Keiko has 95 HP
fmt.Printf("%s has %d HP\n", "Keiko", 95) // Keiko has 95 HP
```

The second is more readable when the output needs to look like a
sentence.

## Blank lines

`fmt.Println()` with nothing inside prints an empty line. Use it to space
out output so it reads more easily:

```go
fmt.Println("Chapter 1")
fmt.Println()
fmt.Println("Chapter 2")
```

Output:

    Chapter 1

    Chapter 2

## A number is not its text

One last thing. These two look the same but are different types:

```go
fmt.Println(7)   // the number seven
fmt.Println("7") // a string containing the character 7
```

Both display `7`, but one is a number and the other text — different
*types*. Go does not bridge the gap for you: `"7" + 7` is the same
`mismatched types` error as above. You meet types in the next part. For
now, just know a number and its text version differ even when they look
identical. It matters in the input chapter, where what the user types
arrives as text.

## Homework

Homework files are in `exercises/09/homework/`. Each starter runs as it
is and prints a placeholder line. Replace that line with your own code.

::: homework
### Problem 1 — A stat row

Open `exercises/09/homework/01-stat-row.go`. Using a **single**
`fmt.Println` with commas, print these on one line: the string `Keiko`,
the number `7`, and the number `95`. Run it and notice the spaces between.

### Problem 2 — A polished line

Open `exercises/09/homework/02-polished-line.go`. Print this exact line.

Output:

    Keiko has 95 HP at level 7

using `fmt.Printf`, with `%s` and `%d` markers for `"Keiko"`, `95`, and
`7`. The spacing must match exactly.

### Problem 3 — Spaced out

Open `exercises/09/homework/03-spaced-out.go`. Print three lines of text
with one blank line between each, using `fmt.Println()` for the blanks.
Five calls total.

### Challenge — Receipt

Open `exercises/09/homework/04-receipt.go`. Three items have prices: apple
costs 3, bread costs 2, milk costs 4. Print a receipt: each item on its
own line using `fmt.Printf` with `"%s: %d\n"`, a blank line, then a total
line also built with `fmt.Printf`. Have Go compute the total by writing
`3+2+4` as the argument; do not type the answer as a number.
:::

Stuck or finished? Open the
[homework solutions page](09-print-toolkit-solutions.html).
