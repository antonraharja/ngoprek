# 44. Saving data

The servers so far remember nothing. Each request starts fresh, and a form's value is
gone when the handler ends. This chapter keeps data in memory, protects it with the lock
from Chapter 38, and then saves it to a JSON file so that it survives a restart.

## Where the data can live

A variable inside a handler lasts for one request, as Chapter 21 explained. To keep data
between requests, it must live outside the handlers:

```go
var notes = []note{}
```

Every handler can now see the same slice. That brings back the question from Part 8: what
happens when two goroutines use the same data at once?

## Requests happen at the same time

As Chapter 40 said, **`net/http` runs each request in its own goroutine**, as in Chapter 36.
Two visitors who click at the same moment are served at the same moment, by the same
handler function, using the same package-level variables.

Local variables are safe, because each call gets its own. Shared variables are not. A
counter like this one:

```go
visits = visits + 1
```

has the lost update from Chapter 38. Two requests both read 10, both store 11, and one
visit is gone. With one visitor clicking, you will never see it. A test with the
protection below removed, sending 300 requests with 16 at a time and then one more to
read the count, gave `You are visitor number 297.` when the right answer was 301, and
the number differs from run to run. A slice is worse than a counter: two `append` calls
can lose a message, or the result can be something that neither one wrote.

The earlier chapters of this part did not need any of this, because their handlers only
*read* values that never change. Sharing is safe when nothing changes. From this chapter
on, handlers change data, so that data needs the lock.

## The mutex rule

The fix is the `sync.Mutex` from Chapter 38, with `Lock` and a deferred `Unlock`:

```go
// mu protects visits.
var mu sync.Mutex
var visits = 0

func nextVisit() int {
	mu.Lock()
	defer mu.Unlock()

	visits = visits + 1
	return visits
}
```

Request B now cannot read until request A has finished. `defer`, from Chapter 31, releases
the lock on every path out of the function. Without it, one forgotten `Unlock` before one
early `return` would freeze the server. Here is the rule to follow in every server in this
part:

1. Put the mutex next to the data it protects, with a comment that says so.
2. Touch the data only in small functions that start with these two lines:
   `mu.Lock()` and `defer mu.Unlock()`.
3. Handlers call those functions, and never touch the data or the mutex themselves.

The rule covers reading as well as writing, because a read can overlap with another
request's write. The examples in this chapter keep the mutex and the data as package-level
variables, so that they stay short. The projects at the end of this part put them together
in a struct with methods, as Chapter 38 did.

::: warn
A function that holds the lock must not call another function that locks the same mutex.
The second one waits for the first, and the first waits for the second, forever. On a
server there is no error message. The request just never finishes, and neither does any
later request that needs the lock. A browser shows a page that keeps loading.
:::

## Notes in memory

Here is a working notes page, `exercises/44/01-notes-in-memory.go`. The part that deals
with the data:

```go
// mu protects notes. Any code that reads or changes notes must hold mu.
var mu sync.Mutex
var notes = []note{}

// allNotes returns a copy, so that the caller does not need mu to read it.
func allNotes() []note {
	mu.Lock()
	defer mu.Unlock()

	return slices.Clone(notes)
}

func addNote(n note) {
	mu.Lock()
	defer mu.Unlock()

	notes = append(notes, n)
}
```

`slices.Clone` makes a new slice with the same items. The handler can then take its time
over building the page, using its own copy, after the lock has been released.

The handlers look like those in Chapter 42 and Chapter 43: `POST /notes` reads, checks,
calls `addNote`, and redirects. `GET /` passes `allNotes()` to the template. Text from
visitors is shown by `html/template`, so it is escaped. Try it:

Windows:

```bash
curl.exe -i -d "text=Buy rice" http://localhost:8080/notes
```

Ubuntu:

```bash
curl -i -d "text=Buy rice" http://localhost:8080/notes
```

Output:

    HTTP/1.1 303 See Other
    Location: /

Windows:

```bash
curl.exe http://localhost:8080/
```

Ubuntu:

```bash
curl http://localhost:8080/
```

Output:

    <li>Buy rice</li>

Windows:

```bash
curl.exe -i -d "text=" http://localhost:8080/notes
```

Ubuntu:

```bash
curl -i -d "text=" http://localhost:8080/notes
```

Output:

    HTTP/1.1 400 Bad Request
    The note is empty.

Now stop the server with **Ctrl + C**, start it again, and reload:

Windows:

```bash
curl.exe http://localhost:8080/
```

Ubuntu:

```bash
curl http://localhost:8080/
```

Output:

    <li>No notes yet.</li>

The notes have gone. A variable lives in the memory of a running program, and when the
program ends, so does the memory. To keep data, it has to go in a file.

::: try-this
Run `exercises/44/01-notes-in-memory.go`, add two notes in the browser, and reload. Then
restart the server and reload again.
:::

## JSON

A file holds text or bytes, not structs. **JSON** is a common text format for data, and
`encoding/json` converts in both directions. This is `exercises/44/02-json-basics.go`,
which has no server and writes no file:

```go
// Chapter 44 example: turning a slice of structs into JSON and back.
// This program has no server, and writes no file.
// Run with: go run exercises/44/02-json-basics.go

package main

import (
	"encoding/json"
	"fmt"
)

type note struct {
	Text string
}

func main() {
	notes := []note{{Text: "Buy rice"}, {Text: "Call Arif"}}

	data, err := json.MarshalIndent(notes, "", "  ")
	if err != nil {
		fmt.Println("Error:", err)
		return
	}
	fmt.Println(string(data))

	var loaded []note
	err = json.Unmarshal(data, &loaded)
	if err != nil {
		fmt.Println("Error:", err)
		return
	}
	fmt.Println(loaded)

	err = json.Unmarshal([]byte("this is not JSON"), &loaded)
	if err != nil {
		fmt.Println("Error:", err)
	}
}
```

Output:

    [
      {
        "Text": "Buy rice"
      },
      {
        "Text": "Call Arif"
      }
    ]
    [{Buy rice} {Call Arif}]
    Error: invalid character 'h' in literal true (expecting 'r')

- **`json.MarshalIndent`** turns a value into JSON, with line breaks and an indent. It
  returns a `[]byte`, a slice of raw bytes, and an error. `string(data)` makes it printable.
- **`json.Unmarshal`** goes the other way. It takes bytes, and a **pointer** to the
  variable to fill, because it must change your variable, as in Chapter 27.
- It gives an error for text that is not JSON. The strange wording comes from the `t` of
  `this`: it hoped for the word `true`.

Fields must be exported here too. With a field called `text`, the package cannot see it,
and it gives no error. It writes `{}` for each note, and your data is lost with no
warning. So use capital letters on any struct you save.

## A JSON file

`os.ReadFile` and `os.WriteFile` from Chapter 31 do the work. They already deal in bytes,
which is what `encoding/json` gives and takes. Here is `exercises/44/03-notes-file.go`,
again with no server. Each run adds one note:

```go
// Chapter 44 example: loading and saving a JSON file, with no server. Each run
// adds one note. It reads and writes notes.json in the folder you run it from.
// Run with: go run exercises/44/03-notes-file.go

package main

import (
	"encoding/json"
	"errors"
	"fmt"
	"os"
)

const notesFile = "notes.json"

type note struct {
	Text string
}

// loadNotes reads the file. A file that does not exist yet means no notes, which
// is normal on the first run. Any other problem is an error.
func loadNotes() ([]note, error) {
	data, err := os.ReadFile(notesFile)
	if errors.Is(err, os.ErrNotExist) {
		return []note{}, nil
	}
	if err != nil {
		return nil, err
	}

	var loaded []note
	err = json.Unmarshal(data, &loaded)
	if err != nil {
		return nil, fmt.Errorf("%s is not valid: %w", notesFile, err)
	}
	return loaded, nil
}

// saveNotes writes a temporary file, then renames it over the real one.
func saveNotes(list []note) error {
	data, err := json.MarshalIndent(list, "", "  ")
	if err != nil {
		return err
	}

	temporary := notesFile + ".tmp"
	err = os.WriteFile(temporary, data, 0644)
	if err != nil {
		return err
	}
	return os.Rename(temporary, notesFile)
}

func main() {
	notes, err := loadNotes()
	if err != nil {
		fmt.Println("Error:", err)
		return
	}
	fmt.Println("Notes found:", len(notes))

	notes = append(notes, note{Text: "Another note"})

	err = saveNotes(notes)
	if err != nil {
		fmt.Println("Error:", err)
		return
	}
	fmt.Println("Notes saved:", len(notes))
}
```

It reads and writes `notes.json` **in the folder you run it from**, which is your `Go`
folder (`C:\Workspace\Go` on Windows, `~/Workspace/Go` on Ubuntu) if you follow the
usual command. Two runs:

```bash
go run exercises/44/03-notes-file.go
```

Output:

    Notes found: 0
    Notes saved: 1

```bash
go run exercises/44/03-notes-file.go
```

Output:

    Notes found: 1
    Notes saved: 2

Three parts of this deserve attention.

**A missing file is normal.** On the first run there is no file yet, and that is not a
failure. As in Chapters 31 and 33, `errors.Is(err, os.ErrNotExist)` treats that one case
as an empty list. Any other error, such as no permission to read the file, is still
reported.

**A broken file is not normal.** If the file is damaged, for example if it holds only
the word `oops`, the program must not carry on with an empty list, because the next save
would replace all your data with nothing. So it reports the problem and stops. `%w`
wraps the JSON error with the file name, as in Chapter 33.

Output:

    Error: notes.json is not valid: invalid character 'o' looking for beginning of value

**Saving goes through a temporary file.** `os.WriteFile` replaces the old content while it
writes. If the program crashed partway, or the disk filled up, the real file would be left
cut short. So `saveNotes` writes everything to `notes.json.tmp` first, and `os.Rename` then
moves it over the real name, in one step. At any moment, the real file is the whole old
version or the whole new version.

To be plain about what this does not do: it protects against a crash of your program in
the middle of a save. It is not a full guarantee against a power cut, and it does not
stop another program from writing the same file. On Windows, the rename can also fail
with `Access is denied` while another program, such as a virus scanner, has the file
open. The save then returns an error, and the handler replies with status 500. It
rewrites the whole file on every save, which gets slow with a lot of data. Real systems
use a database for this. For a small program with one server, it is enough.

The number `0644` is the file permission from Chapter 31.

## Notes that survive a restart

`exercises/44/04-notes-saved.go` puts it all together. It is
`01-notes-in-memory.go` with the file functions from `03-notes-file.go`, and `addNote` now
saves:

```go
// addNote saves first, and changes the slice only if saving worked. That way the
// slice and the file never disagree.
func addNote(n note) error {
	mu.Lock()
	defer mu.Unlock()

	updated := append(slices.Clone(notes), n)
	err := saveNotes(updated)
	if err != nil {
		return err
	}
	notes = updated
	return nil
}
```

The file is shared too, so saving happens while the lock is held. Only one request at a time
can write it, and the temporary name cannot clash. The handler turns a save failure into a
status 500, because this is the server's problem and not the visitor's:

```go
err := addNote(note{Text: text})
if err != nil {
	fmt.Println("Save error:", err)
	http.Error(w, "The note could not be saved.", http.StatusInternalServerError)
	return
}
```

`main` loads the notes before it starts the server:

```go
func main() {
	loaded, err := loadNotes()
	if err != nil {
		fmt.Println("Could not load the notes:", err)
		fmt.Println("Fix or remove the file, then start the server again.")
		return
	}
	notes = loaded
```

It uses the same `notes.json` as `03-notes-file.go`, so delete that file first if you
want to start with an empty list. Run it from your `Go` folder, and add two notes. Stop it, and
start it again. The notes are still there, and `notes.json` is in your `Go` folder:

    [
      {
        "Text": "Buy rice"
      },
      {
        "Text": "Call Arif"
      }
    ]

The results when the file is damaged, with `this is not JSON` in it, and when it is empty.

Output:

    Could not load the notes: notes.json is not valid: invalid character 'h' in literal true (expecting 'r')
    Fix or remove the file, then start the server again.

    Could not load the notes: notes.json is not valid: unexpected end of JSON input
    Fix or remove the file, then start the server again.

Delete `notes.json` while the server is stopped, and it starts with an empty list.

A note containing `<script>` is safe in the file too. It is stored as text, and it reaches a
page only through the template. `encoding/json` also writes `<` in the file as `\u003c`, and
reads it back correctly, so do not be surprised if you open the file and see that.

::: note
Chapter 38 mentioned the race detector, `go run -race <file>`, which prints `WARNING:
DATA RACE` when two requests touch the same data with no lock. It needs a C compiler. On
Ubuntu, `sudo apt install gcc` gives you one. On Windows, this book does not install
one, so you may not be able to use it there. Either way, follow the rule above. Every
program in this part that shares changing data was tested with the detector on Ubuntu,
with many requests at once, and it reported no races.
:::

::: try-this
Run `exercises/44/04-notes-saved.go`, add a note, and stop it. Open `notes.json` in VS Code,
add a stray letter at the start, and try to start the server. Fix the file and start it
again.
:::

## Homework

Homework starters are in `exercises/44/homework/`. Each one runs as it is, with a placeholder.
Any data file is created in the folder you run from, which is your `Go` folder. Delete it to start
again.

::: homework
### Problem 1 — Pets in a file

Open `exercises/44/homework/01-pets-file.go`. This program has no server. Write `loadPets` and
`savePets` for the file `pets.json`. A missing file means an empty slice, and a broken file is
an error. `main` is finished: each run adds one pet, and saves.

### Problem 2 — A visit counter

Open `exercises/44/homework/02-visit-counter.go`. `GET /` replies with
`You are visitor number N.`, and each request adds 1. Protect the count with a `sync.Mutex`.
Write a function `nextVisit() int` that does the locking.

### Problem 3 — A counter that remembers

Open `exercises/44/homework/03-saved-counter.go`. Save the count to `visits.json` on every
visit, and load it when the server starts. A missing file means a count of 0. A broken file
stops the server at the start, with a clear message. If saving fails, the visitor gets status
500, and the count stays as it was.

### Challenge — A to-do list

Open `exercises/44/homework/04-todo-list.go`. Write these routes:

| Route | What it does |
|-------|--------------|
| `GET /` | Shows the list and a form. |
| `POST /tasks` | Adds a task from the form value `name`. |
| `POST /delete/{n}` | Removes the task at index `n`, counting from 0. |

Both POST routes redirect to `/` with status 303. An empty or long name replies with
status 400. An `n` that is not a whole number replies with 400, and an `n` with no matching task
replies with 404. Save the list to `todo.json`, load it at the start, and protect it with a
mutex. Each task on the page has a small form of its own, with its own `action`, to delete it.
In the template, `{{range $i, $task := .}}` gives you the index as well as the item,
as in "The index in a range" in Chapter 43.
:::

Stuck or finished? Open the [homework solutions
page](44-saving-data-solutions.html).
