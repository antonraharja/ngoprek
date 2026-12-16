# 17. Running and debugging

Sooner or later the app does something wrong, and the reflex is to
paste "it's broken, fix it" into the session. Claude will then fix
*something*. Sometimes it is the cause. Sometimes it is the symptom,
and the cause stays, now harder to see.

This chapter is about debugging with an agent without losing track of
what is going on: running the program so you can see its output,
reading Go's three kinds of error output, giving Claude what it needs,
asking for a hypothesis before a fix, and checking that a fix removed
the cause. The practice material is a copy of Snipbox with four bugs
in it, in `exercises/17/broken/`.

## Running the server

There are two ways to run Snipbox while developing:

```bash
go run . -addr localhost:4000 -db snipbox.db
```

compiles into a temporary directory and starts the result. After every
change, stop it with Ctrl+C and run the command again; the templates
are embedded, so a template change also needs a restart.

```bash
go build -o snipbox .
./snipbox -addr localhost:4000 -db snipbox.db
```

builds a binary you keep (on Windows, `snipbox.exe` and
`.\snipbox.exe`). The `.gitignore` excludes it.

Keep the server in its own terminal, not inside the Claude Code
session, so its log stays visible to you. If you want Claude to start
it, it can run it in the background (Ctrl+B moves a running command
there) and read the output itself; then ask it to stop the server when
it is done, so you do not find it still holding the port an hour
later. A port that is still taken looks like this:

    2026/12/16 12:10:09 listen tcp 127.0.0.1:4108: bind: address already in use

That is not a bug in the code. Find the old process (`lsof -i :4000` on
macOS and Linux, `netstat -ano | findstr :4000` on Windows) and stop
it.

## Three kinds of error output

Go reports problems in three different shapes. Learn to tell them
apart at a glance, because each one tells you where to look in a
different way.

**Compile errors** come from `go build`, `go run` and `go vet`, before
anything runs:

    app.go:13:12: pattern templates/*.htm: no matching files found

File, line, column, message. Nothing ran, so there is no log and no
request involved. The fix is at that position, or close to it.

**Panics** happen while the program runs. In a handler, `net/http`
catches the panic, logs a stack trace, and closes the connection. The
client sees no response at all:

    curl: (52) Empty reply from server

The server log has the details:

    2026/12/16 12:02:54 http: panic serving 127.0.0.1:44678: runtime error: index out of range [0] with length 0
    goroutine 11 [running]:
    net/http.(*conn).serve.func1()
    	net/http/server.go:1897 +0xbd
    panic({0xa91960?, 0x2880b59e678?})
    	runtime/panic.go:860 +0x13a
    main.(*app).home(0x2880b5b4c70, {0xafafa8, 0x2880b70a690}, 0x2880b6623c0)
    	example.com/snipbox/handlers.go:28 +0x265
    net/http.HandlerFunc.ServeHTTP(0x2880b64a0c0?, {0xafafa8?, 0x2880b70a690?}, 0x72f136?)
    	net/http/server.go:2286 +0x29
    ...

Read a stack trace like this:

1. **The first line**: what went wrong. `index out of range [0] with
   length 0` means the code read element 0 of an empty slice.
2. **The frames**, newest first, each as a function line and a
   `file:line` line below it. Skip the frames of `net/http` and
   `runtime`, and find the first one in your own code: `main.(*app).home`
   at `handlers.go:28`. That is where it happened.
3. **The frames below it** show how the code got there: here, through
   the router, from an HTTP connection. For a handler they are always
   the same and rarely interesting.

The hex numbers are argument values and offsets; ignore them. (This
trace comes from a binary built with `go build -trimpath`, which
shortens the file paths. Without the flag, you see full paths on your
disk.)

**Returned errors** are the normal case in Go: a function returns an
`error`, the caller adds context, and somewhere it is logged.
Snipbox's `serverError` logs the method, path and error, and sends the
client only "Internal Server Error":

    2026/12/16 12:02:30 GET /snippets/1: snippet 1: bad created time "hello world": parsing time "hello world" as "2006-01-02 15:04:05": cannot parse "hello world" as "2006"

Read it from left to right as a chain of "while doing X": while serving
`GET /snippets/1`, while reading snippet 1, the created time was
`"hello world"`, which is not a time. Each `fmt.Errorf("...: %w", err)`
in the code added one link. There is no line number, so the wording of
each link is what leads you to the code. This is why the store wraps
its errors with what it was doing.

## The broken copy

`exercises/17/broken/` is Snipbox v1 with four bugs. Copy it somewhere
outside the book folder, make it a Git repository so you can see your
changes, and start:

```bash
cp -r exercises/17/broken ~/snipbox-broken
cd ~/snipbox-broken
git init -q && git add . && git commit -qm "Broken copy"
go run . -addr localhost:4000 -db snipbox.db
```

    app.go:13:12: pattern templates/*.htm: no matching files found
    exit status 1

## Bug 1: give Claude the error, not a description

Start a session in that directory. A weak prompt:

```text
it doesn't build
```

Claude will run the build itself and probably find it. But you already
had the exact error, and sending it saves a step and removes a guess
about which command you ran:

```text
go run . -addr localhost:4000 -db snipbox.db fails with:

app.go:13:12: pattern templates/*.htm: no matching files found

Explain the cause before changing anything.
```

The answer: the `//go:embed` pattern says `*.htm`, the files are
`*.html`, and an embed pattern that matches nothing is a compile error.
One character. When the cause is that clear, let Claude fix it, then
run the program yourself.

## Bug 2: reproduce first

With the embed fixed, the server starts. Open `http://localhost:4000/`
in a browser: the page does not load. Curl shows an empty reply, and the
server log shows the panic from the previous section.

Before the prompt, find the shortest way to make it happen again. A
bug you can trigger with one command is a bug Claude can check its fix
against:

```bash
rm -f snipbox.db*                 # start from an empty database
go run . -addr localhost:4000 -db snipbox.db
curl -i localhost:4000/           # in another terminal
```

    curl: (52) Empty reply from server

Then create a snippet with the form and reload `/`: the page works. So
the bug needs an empty list. Now the prompt has everything:

```text
GET / panics on an empty database. Steps:
  rm -f snipbox.db*; go run . -addr localhost:4000 -db snipbox.db
  curl -i localhost:4000/   -> curl: (52) Empty reply from server
After creating one snippet, GET / works.

Server log:
http: panic serving 127.0.0.1:44678: runtime error: index out of range [0] with length 0
goroutine 11 [running]:
...
main.(*app).home(...)
	example.com/snipbox/handlers.go:28 +0x265
...

Give me your hypothesis for the cause first. Do not edit yet.
```

The prompt has the steps, what happened, what was expected (implied by
"after creating one snippet, it works"), and the full log, not a summary
of it. "Do not edit yet" keeps the next answer short and readable.

A hypothesis looks like this (shortened):

```text
handlers.go:28 sets "Latest": snippets[0].Title. ListSnippets returns
an empty slice when there are no rows, so index 0 is out of range.
This happens whenever the list is empty, which also includes a search
with no results, not only an empty database.
```

The last sentence is the useful part: the hypothesis predicts a second
way to trigger the bug, which you did not report. Check predictions
like that before accepting a fix. A prediction that turns out true is
the best evidence that the cause is understood.

## Temporary logging

When the cause is not in the error output, add a log line and look.
Ask for it explicitly, and mark it so it is easy to find and remove:

```text
Add one temporary log line at the start of the template data in home,
prefixed DEBUG, with the query and the number of snippets. Nothing else.
```

```go
log.Printf("DEBUG home: q=%q, %d snippets", q, len(snippets))
```

Two requests, one without a query and one with `?q=hello` on a
database that has a snippet but none matching:

    2026/12/16 12:10:19 DEBUG home: q="", 0 snippets
    2026/12/16 12:10:19 http: panic serving 127.0.0.1:47602: runtime error: index out of range [0] with length 0
    2026/12/16 12:10:19 DEBUG home: q="hello", 0 snippets
    2026/12/16 12:10:19 http: panic serving 127.0.0.1:47604: runtime error: index out of range [0] with length 0

The second line confirms the prediction: a search with no results
panics too. Remove the DEBUG line before the commit:

```bash
git diff | grep DEBUG
```

Nothing printed means it is gone. `%q` in the log line quotes the
string, so an empty query shows as `""` instead of nothing, and a
query with a trailing space shows the space.

::: try-this
Ask Claude to add the DEBUG line, then ask it to remove all temporary
debugging it added in this session. Check with `git diff` that both
the line and the `log` import (if it was added for the line) are gone.
:::

## Fix only the cause

Now the fix. There are several ways to make the panic stop, and only
one of them fixes the cause:

- **Recover from panics in a middleware.** The page would show a 500
  instead of an empty reply. Useful later as a safety net
  ([Chapter 25](25-stability-scan.html)), but here it would hide a bug
  that has a one-line fix.
- **Return a 500 when the list is empty.** Turns a crash into an error
  page for every new user.
- **Check the length before indexing.** Fixes the cause.

And the feature itself: the spec does not have a "Latest" line at all.
Someone added an unrequested feature, and it crashed. The right fix is
to remove it, and that is a decision for you, not for Claude:

```text
The "Latest" line is not in spec.md. Remove it from handlers.go and
home.html. Then reproduce: empty database, curl /, and a search with no
results. Both must answer 200.
```

A good fix prompt states the cause in one sentence, the change, and the
check. Ask for a test of the case too, once you have
[Chapter 18](18-tests.html); a bug that came back once tends to come
back again.

## One error can hide another

`GET /snippets/1` in the broken copy answers 500 with the
`bad created time` error shown under "Returned errors" above. When you fix that one, the
same request still answers 500, now with a different message from the
template. Both bugs were there from the start; the first stopped the
handler before it reached the second.

So after a fix, run the reproduction again and read the new output.
"Still 500" is not "the fix did not work". The homework has both bugs.

## What to give Claude, in short

| Give | Not |
|---|---|
| The exact command you ran | "when I start it" |
| The whole error or log, pasted | "some kind of panic" |
| What you expected instead | |
| The shortest steps that reproduce it | "it happens sometimes" |
| What you already ruled out | |
| "Hypothesis first, no edits yet" for anything not obvious | "fix it" |

When the session has wandered through several failed attempts, the
earlier wrong ideas stay in the context and pull the next answers
towards them. Use `/rewind` to go back to before the first attempt, or
`/clear` and start a new session with a short written summary of what
you know ([Chapter 13](13-the-context-window.html)).

## Homework

Use your copy of `exercises/17/broken/` with bugs 1 and 2 fixed. Other
files are in `exercises/17/homework/`.

::: homework
### Problem 1 — The 500 on the snippet page

Create a snippet and open it. The page answers 500. Find the cause
from the log, write the prompt you would send (with the reproduction
and the log), and fix it.

### Problem 2 — The next 500

After Problem 1, the snippet page still answers 500. Find the second
cause and fix it. Explain why you did not see this error before.

### Problem 3 — A wrong fix

`exercises/17/homework/03-wrong-fix.txt` is a fix Claude could have
proposed for Problem 1. Together with your fix for Problem 2, the page
loads. Explain why it is wrong, and what the page shows with it.

### Challenge — Let the tests find them

Take a fresh copy of the broken module, fix only bug 1 (the embed
pattern), and run `go test ./...`. Which of the other bugs do the
tests find, and from which lines of the output can you tell?
:::

Stuck or finished? Open the
[homework solutions page](17-running-and-debugging-solutions.html).
