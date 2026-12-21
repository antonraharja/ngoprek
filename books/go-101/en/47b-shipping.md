# 47b. Shipping a program

Chapters 47 and 47a made a server ready to run for days. This page makes a program ready
to hand over: one file that you can copy anywhere, with its templates and its version
number inside, checked with `go vet`, and built for the other system too. Chapter 32
promised this part: building properly, with version numbers, smaller files, and builds
for the other system. At the end, everything from the three pages goes into the notes
server from Part 9.

## Files inside the program: embed

Chapter 43 read templates from a folder with `template.ParseFiles`, and the Part 9
projects said "run this program from its own folder". The path `templates/home.html` is
relative, so a program started anywhere else cannot find its templates. A program that
you hand to someone must not depend on that.

The package **`embed`** puts files *inside* the program when it is built. This is
`exercises/47/06-embed/main.go`, a module with a `templates` folder and a `static` folder
next to it:

```go
// files holds the folders templates and static, read when the program is
// built. The comment must sit right above the variable, with no space after //.
//
//go:embed templates static
var files embed.FS
```

The line `//go:embed templates static` looks like a comment, but it is a **directive**:
an instruction to `go build`. It says "put the folders `templates` and `static` into the
variable below". The variable has the type `embed.FS`, a small read-only file system that
lives in memory. The rules are strict:

- The directive sits right above a package-level variable, and is written `//go:embed`,
  with no space after `//`. With a space, it is only a comment, and the variable stays
  empty.
- The file must `import "embed"`.
- The names are relative to the folder of the `.go` file, and cannot go up with `..`.
  Several names are separated by spaces. A name can also be a single file, or a pattern
  like `templates/*.html`.

Two functions from earlier chapters have a form that reads from such a file system:

```go
parsed, err := template.ParseFS(files, "templates/*.html")
```

```go
// The paths inside files start with static/, the same as the URLs.
mux.Handle("GET /static/", http.FileServerFS(files))
```

- **`template.ParseFS`** is `template.ParseFiles` for an `embed.FS`, and it takes
  patterns like `templates/*.html`.
- **`http.FileServerFS`** makes a handler that serves files from it. A request for
  `/static/style.css` gets the file `static/style.css` inside `files`.

Run it from its folder:

```bash
cd exercises/47/06-embed
go run .
```

The page at `http://localhost:8080` is green: its stylesheet came from inside the
program. Now build it into your `Go` folder, which is three folders up, and run it from
there:

Windows:

```bash
go build -o ..\..\..\embeddemo.exe .
cd ..\..\..
.\embeddemo.exe
```

Ubuntu:

```bash
go build -o ../../../embeddemo .
cd ../../..
./embeddemo
```

The page is the same, although there is no `templates` folder in your `Go` folder. The files
were read once, when the program was built. That is also the one thing to remember:
after you change a template, build again. `go run .` builds every time, so it always
shows the latest files.

::: try-this
Change the text in `exercises/47/06-embed/templates/home.html`. Run the old
`embeddemo` program again, and the page has not changed. Build it again, and it has.
:::

## Checking with go vet

Some mistakes compile and run, but are still wrong. This is
`exercises/47/07-vet-finds.go`, inside `main`:

```go
count := 3
fmt.Printf("Saved %d notes to %s\n", count)
slog.Info("saved", "count", count, "file")
```

Output:

    Saved 3 notes to %!s(MISSING)
    2026/11/26 10:15:04 INFO saved count=3 !BADKEY=file

`%s` has no value to fill it, and `"file"` is a key with no value, so `slog` marks it
`!BADKEY`. Neither stops the program. In a log that nobody reads until something breaks,
mistakes like these stay hidden for months.

**`go vet`** looks for this kind of mistake without running the program:

```bash
go vet exercises/47/07-vet-finds.go
```

It reports both, with the line and the column of each.

Output:

    exercises\47\07-vet-finds.go:15:32: fmt.Printf format %s reads arg #2, but call has 1 arg
    exercises\47\07-vet-finds.go:16:2: call to slog.Info missing a final value

On Ubuntu, the paths use `/`, as in `exercises/47/07-vet-finds.go:15:32:`.

In a module, run `go vet ./...` from the top folder, as in Chapter 25. It checks every
package, and prints nothing when it finds nothing. Make it a habit before every build
that you hand to someone.

## Building to ship

Chapter 32 built a program file with `go build -o`. Three more things make it ready to hand
over.

### A version number

When someone reports a problem, the first question is "which version do you have?". The
program should be able to answer. Give `package main` a variable:

```go
// version is replaced when building with -ldflags "-X main.version=...".
var version = "dev"
```

and set it when building:

Windows:

```bash
go build -ldflags "-X main.version=1.0.0" -o notes.exe .
```

Ubuntu:

```bash
go build -ldflags "-X main.version=1.0.0" -o notes .
```

`-ldflags` passes settings to the **linker**, the last step of `go build`, which joins
everything into one file. `-X main.version=1.0.0` tells it to put `"1.0.0"` in the
variable `version` of package `main`. A plain `go run` or `go build` leaves it as
`"dev"`, so a copy built by hand is never mistaken for a real release.

`-X` only works on a package-level `string` variable, not on a constant. If the name is
wrong, for example `main.Version` with a capital letter, nothing is replaced and nothing
is reported: the program just says `dev`. Check the result.

### A smaller file

The linker also puts in a table of names and extra information for debuggers, tools that
run a program step by step while you hunt a bug. A program you ship does not need them.
`-s` leaves the table out, and `-w` the debugger information. Since Go 1.22, `-s` leaves
out both, so `-w` changes nothing, but `-s -w` is the form you will see most often.
Several linker settings go into one `-ldflags`, separated by spaces:

Windows:

```bash
go build -ldflags "-s -w -X main.version=1.0.0" -o notes.exe .
```

Ubuntu:

```bash
go build -ldflags "-s -w -X main.version=1.0.0" -o notes .
```

The file is noticeably smaller, often by a quarter or more. If the program crashes,
the message still names the functions, so you lose nothing you would use.

### Building for the other system

Many servers run Linux, and the person you give a program to may use Windows. Go can build
a program for another system from your own computer. This is called **cross-compiling**. Two settings choose the target:
**`GOOS`**, the operating system, and **`GOARCH`**, the kind of processor. `go env`
shows what they are now:

```bash
go env GOOS GOARCH
```

On Windows, it prints the following. On Ubuntu, the first line is `linux`.

Output:

    windows
    amd64

They are environment variables. On Windows, set them with `$env:`, build a Linux program,
and remove them again. On Ubuntu, write them in front of the command, which sets them for
that one command only, and build a Windows program:

Windows:

```bash
$env:GOOS = "linux"
$env:GOARCH = "amd64"
go build -ldflags "-s -w -X main.version=1.0.0" -o notes-linux .
Remove-Item Env:GOOS, Env:GOARCH
```

Ubuntu:

```bash
GOOS=windows GOARCH=amd64 go build -ldflags "-s -w -X main.version=1.0.0" -o notes.exe .
```

`notes-linux` is a Linux program. It has no `.exe` at the end, because Linux does not use
one, and it cannot run on Windows. `notes.exe` is a Windows program, and does not run on
Ubuntu. Give each person the file for their system: `notes.exe` to someone on Windows, and
the Linux file (`notes-linux`, or `notes` built on Ubuntu) to someone on Ubuntu or a Linux
server. It runs there with no Go installed. Common targets:

| `GOOS` | `GOARCH` | For |
|--------|----------|-----|
| `windows` | `amd64` | Most Windows PCs. |
| `linux` | `amd64` | Most Linux servers. |
| `linux` | `arm64` | A Raspberry Pi with a 64-bit system, and some servers. |
| `darwin` | `arm64` | A Mac with an Apple chip. |

::: warn
On Windows, do not forget `Remove-Item`. While `GOOS` is `linux`, every `go build` in that
window makes Linux programs, and `go run` fails because Windows cannot start them. On
Ubuntu, `GOOS=windows` in front of one command does not stay set.
:::

Cross-compiling just works because the programs in this book are pure Go, using only the
standard library. Embedded files come along too.

## Putting it together: the notes server

`exercises/47/08-notes-server/` is the notes server from Chapter 44 with a JSON list from
Chapter 45a, and everything from Chapters 47, 47a and this page. It is one long `main.go`,
in sections:

- **Settings**: `loadConfig` from Chapter 47, plus a `-version` flag, and `newLogger`, which
  makes a text or JSON logger at the chosen level.
- **Notes and the file they live in**: the `noteStore` with its mutex.
- **Web**: the handlers, and `logRequests`, the wrapper from "Wrapping a handler" in
  Chapter 47a, which logs every request at the debug level. It has no `statusRecorder`, so its lines leave out the
  status.
- **Starting and stopping**: `run`, with the time limits and the clean stop from
  Chapter 47a.

The template and the stylesheet are embedded. `main` is short:

```go
func main() {
	cfg, err := loadConfig()
	if err != nil {
		fmt.Fprintln(os.Stderr, "Error:", err)
		os.Exit(1)
	}
	if cfg.showVersion {
		fmt.Println("notes", version)
		return
	}

	logger, err := newLogger(cfg)
	if err != nil {
		fmt.Fprintln(os.Stderr, "Error:", err)
		os.Exit(1)
	}
	slog.SetDefault(logger)

	err = run(cfg)
	if err != nil {
		slog.Error("server failed", "err", err)
		os.Exit(1)
	}
}
```

Errors in the settings are printed with `fmt`, because the logger does not exist yet.
From then on, everything goes through `slog`. Check it, build it and run it:

Windows:

```bash
cd exercises/47/08-notes-server
go vet ./...
go build -ldflags "-s -w -X main.version=1.0.0" -o notes.exe .
.\notes.exe -version
```

Ubuntu:

```bash
cd exercises/47/08-notes-server
go vet ./...
go build -ldflags "-s -w -X main.version=1.0.0" -o notes .
./notes -version
```

Output:

    notes 1.0.0

Windows:

```bash
.\notes.exe -log-level debug
```

Ubuntu:

```bash
./notes -log-level debug
```

Output:

    time=2026-11-26T10:20:31.118+07:00 level=INFO msg="server starting" addr=localhost:8080 file=notes.json notes=0 version=1.0.0

Open `http://localhost:8080` and add a note. With the debug level, every request gets a
line, including the stylesheet and the browser's request for an icon. Adding a note gives
lines like these.

Output:

    time=2026-11-26T10:20:44.902+07:00 level=INFO msg="note added" id=1
    time=2026-11-26T10:20:44.903+07:00 level=DEBUG msg=request method=POST path=/notes took=1.2073ms
    time=2026-11-26T10:20:44.910+07:00 level=DEBUG msg=request method=GET path=/ took=503.1µs

Press Ctrl+C, and it logs `shutting down` and `server stopped`. The program file
(`notes.exe` or `notes`) is the only file it needs: copy it to any folder and start it
there, and `notes.json` appears in that folder. Go back up to your `Go` folder with
`cd ../../..` when you are done.

All of `main.go` lives in one package, `main`, and it is getting long. The next chapter
splits a program like this into packages, each with one job.

::: try-this
Start the notes program with `-log-format json`. Then set `NOTES_LOG_LEVEL` to `warn`
(`$env:NOTES_LOG_LEVEL = "warn"` on Windows, `export NOTES_LOG_LEVEL=warn` on Ubuntu) and
start it again: the start line is gone, because it is at the info level. Remove the
variable afterwards.
:::

## Homework

Homework starters are in `exercises/47/homework/`. Each one runs as it is. Problems 1 and
2 are single files, run from your `Go` folder. The challenge is a folder with its own
`go.mod`, so `cd` into it and use `go run .`.

::: homework
### Problem 1 — Embed the rules

Open `exercises/47/homework/06-rules.go`. It prints the rules of a game from
`06-rules.txt`, which it reads with `os.ReadFile` when it starts, so it works only when
started from your `Go` folder. Embed the file into a variable of type `string` instead,
and print the rules, then the number of lines, such as `(5 lines)`:
`strings.Count(rules, "\n")` counts the newlines in the text. A `string` variable needs
no `embed.FS`, so the code never writes `embed.`, but the file must still import `embed`:
write the import as `_ "embed"`, with the blank identifier in front, which keeps an import
whose name the code does not use. Build the program into your `Go` folder, and start it
from another folder to show that it no longer needs the text file.

### Problem 2 — Ask go vet

Open `exercises/47/homework/07-vet-these.go`. It compiles and runs, but three of its
lines are wrong, and its output shows it. Do not look for them yourself: run `go vet` on
the file, read each message, and fix the line that it names. Done means `go vet` prints
nothing, and the program prints `Order 17 for Keiko: 3 items`, `Total: 4500` and a log
line that ends in `id=17 total=4500`.

### Challenge — Ship it

Open the folder `exercises/47/homework/04-ship-it`. The server reads its template from the
disk, and its address is fixed. Embed the template, take the address from `-addr`, or
`HELLO_ADDR`, or `localhost:8080`, show a version on the page, and make `-version` print
`hello <version>`. Then build the program with version `1.0.0` into your `Go` folder and
run it from there, and build a version for the other system too.
:::

Stuck or done? Open the [homework solutions page](47b-shipping-solutions.html).

That is the end of Chapter 47. The next chapter is [Chapter 48 — Structuring a larger program](48-structuring-a-program.html).
