# 47b. Shipping a program — Homework solutions

The solution files are in `exercises/47/homework/solutions/`. Run problems 1 and 2 from
your `Go` folder, as usual. The challenge is a folder with its own `go.mod`. In the
outputs, the times will be yours.

## Problem 1 — Embed the rules

**Problem.** Put `06-rules.txt` inside the program as a `string`, and print the number of
lines after it.

**How to think about it.** `//go:embed` fills three kinds of variable: an `embed.FS` for
folders, as in the chapter, and a `string` or a `[]byte` for one file. The program only
prints the text, so a `string` is the simplest. The directive names the file, which sits
next to the `.go` file, and `os.ReadFile` with its error check goes away: there is
nothing left to read when the program starts. The code never writes `embed.`, so the
import is `_ "embed"`. Each line of the text ends in a newline, so the number of
newlines is the number of lines.

**Worked solution.**

```go
package main

import (
	_ "embed"
	"fmt"
	"strings"
)

// rules holds the text of 06-rules.txt, read when the program is built.
//
//go:embed 06-rules.txt
var rules string

func main() {
	fmt.Print(rules)
	fmt.Printf("(%d lines)\n", strings.Count(rules, "\n"))
}
```

```bash
go run exercises/47/homework/solutions/06-rules.go
```

Output:

    Rules of Guess the Number
    1. The program picks a whole number from 1 to 100.
    2. You guess, and it says "higher" or "lower".
    3. You have seven guesses.
    4. Fewer guesses means a better score.
    (5 lines)

Now build it into your `Go` folder, and start it from the `exercises` folder, where there
is no `06-rules.txt`:

Windows:

```bash
go build -o rules.exe exercises/47/homework/solutions/06-rules.go
cd exercises
..\rules.exe
cd ..
```

Ubuntu:

```bash
go build -o rules exercises/47/homework/solutions/06-rules.go
cd exercises
../rules
cd ..
```

It prints the same rules. The starter, built and started the same way, stops with an
`open exercises/47/homework/06-rules.txt` error, because that path does not exist from
the `exercises` folder.

**Common mistakes.**

- Writing `import "embed"` without `_`. The code never uses the name `embed`, so Go stops
  with `"embed" imported and not used`. Leaving the import out instead gives
  `go:embed requires import "embed" (or import _ "embed", if package is not used)`.
- Writing `// go:embed 06-rules.txt`, with a space. It is then only a comment, `rules`
  stays empty, and the program prints nothing but `(0 lines)`.
- Changing `06-rules.txt` and running the old `rules` program again. The text inside it
  is the one from the build. Build again after every change to the file.

## Problem 2 — Ask go vet

**Problem.** Let `go vet` find three mistakes, and fix each one.

**How to think about it.** Run `go vet` before reading the code. Each message gives the
file, the line and the column, and says what is wrong. Fix them one at a time, and run
`go vet` again after each fix.

```bash
go vet exercises/47/homework/07-vet-these.go
```

Output:

    exercises\47\homework\07-vet-these.go:30:27: fmt.Printf format %d has arg customer of wrong type string
    exercises\47\homework\07-vet-these.go:31:2: fmt.Println call has possible Printf formatting directive %d
    exercises\47\homework\07-vet-these.go:32:39: slog.Logger.Info arg "total" should be a string or a slog.Attr (possible missing key or value)

On Ubuntu, the paths use `/`.

- **Line 30.** `%d` is for whole numbers, and `customer` is a string. It needs `%s`.
- **Line 31.** `fmt.Println` does not read `%d`. It printed the text as it is, then the
  number: `Total: %d 4500`. A line with `%d` needs `fmt.Printf`, and `Printf` adds no
  newline, so the text ends in `\n`.
- **Line 32.** `slog` takes keys and values in pairs. After `"id", id` comes `total`,
  where a key should be, so the log line showed `!BADKEY=4500`. It needs its key:
  `"total", total`.

**Worked solution.** The three lines, fixed:

```go
fmt.Printf("Order %d for %s: %d items\n", id, customer, items)
fmt.Printf("Total: %d\n", total)
logger.Info("order saved", "id", id, "total", total)
```

```bash
go vet exercises/47/homework/solutions/07-vet-these.go
go run exercises/47/homework/solutions/07-vet-these.go
```

`go vet` prints nothing, and the program prints the three lines.

Output:

    Order 17 for Keiko: 3 items
    Total: 4500
    time=2026-11-26T10:15:04.512+07:00 level=INFO msg="order saved" id=17 total=4500

**Common mistakes.**

- Changing line 31 to `fmt.Printf("Total: %d", total)`, with no `\n`. `go vet` is quiet,
  but the log line then starts on the same line, right after `Total: 4500`.
- Fixing line 32 by deleting `total`. `go vet` is quiet again, but the log line has lost
  the total. `go vet` checks that each call is well formed, not that it says what you
  meant, so compare the output with what it should be too.

## Challenge — Ship it

**Problem.** Embed the template, take the address from settings, add a version, and
build the program for Windows and Ubuntu.

**How to think about it.** Four small changes, each from one section of Chapters 47, 47a or 47b.
The embedded template replaces `template.ParseFiles` with `template.ParseFS`. The
address is one flag with `envOr`. The version is a `var` that `-ldflags` can replace,
passed to the template in place of `"TODO"`. `-version` is a bool flag, checked straight
after `flag.Parse`, before anything else happens. The server gets its own router and
time limits too, as it should now.

**Worked solution.** The new parts of `main.go`:

```go
// version is replaced when building with -ldflags "-X main.version=...".
var version = "dev"

//go:embed templates
var files embed.FS
```

`handleHome` passes `version` to the template. `main` begins:

```go
addr := flag.String("addr", envOr("HELLO_ADDR", "localhost:8080"),
	"address to listen on (env HELLO_ADDR)")
showVersion := flag.Bool("version", false, "print the version and stop")
flag.Parse()

if *showVersion {
	fmt.Println("hello", version)
	return
}

parsed, err := template.ParseFS(files, "templates/hello.html")
if err != nil {
	slog.Error("could not parse the template", "err", err)
	os.Exit(1)
}
pages = parsed
```

and ends with an `http.Server` at `*addr`, with the four limits, as in
`exercises/47/04-server-timeouts.go`. Build it into your `Go` folder:

Windows:

```bash
cd exercises/47/homework/solutions/04-ship-it
go vet ./...
go build -ldflags "-s -w -X main.version=1.0.0" -o ..\..\..\..\..\hello.exe .
```

Ubuntu:

```bash
cd exercises/47/homework/solutions/04-ship-it
go vet ./...
go build -ldflags "-s -w -X main.version=1.0.0" -o ../../../../../hello .
```

That is five folders up from the solution, and four from your own starter. Then:

Windows:

```bash
cd ..\..\..\..\..
.\hello.exe -version
```

Ubuntu:

```bash
cd ../../../../..
./hello -version
```

Output:

    hello 1.0.0

Windows:

```bash
.\hello.exe
```

Ubuntu:

```bash
./hello
```

Output:

    2026/11/26 10:15:04 INFO server starting addr=localhost:8080 version=1.0.0

The page says `This is version 1.0.0.`, although your `Go` folder has no `templates` folder.
For the other system, back in the module folder, build a Linux program on Windows, or a
Windows `.exe` on Ubuntu:

Windows:

```bash
$env:GOOS = "linux"
$env:GOARCH = "amd64"
go build -ldflags "-s -w -X main.version=1.0.0" -o hello-linux .
Remove-Item Env:GOOS, Env:GOARCH
```

Ubuntu:

```bash
GOOS=windows GOARCH=amd64 go build -ldflags "-s -w -X main.version=1.0.0" -o hello.exe .
```

**Common mistakes.**

- Writing `// go:embed templates`, with a space. It is only a comment, so `files` is
  empty, and `ParseFS` fails with `pattern matches no files`.
- Writing `//go:embed ../templates` or a full path. Embedded names must be inside the
  module folder, below the `.go` file, so `go build` refuses them.
- Writing `const version = "dev"`. `-X` cannot change a constant, so the program says
  `dev` with no warning.
- Embedding the template but still calling `template.ParseFiles`. Run from its own
  folder, it works, because the file is on the disk there. From your `Go` folder, it fails.
  Always try the program from another folder before you hand it over.

## Done?

Your programs can now log, take settings, stop cleanly, and ship as one file for Windows
or Ubuntu. The next chapter, [Chapter 48 — Structuring a larger program](48-structuring-a-program.html),
splits a program that has grown long into packages, each with one job, ready for the
final project.
