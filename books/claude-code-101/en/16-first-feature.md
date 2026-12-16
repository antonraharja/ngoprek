# 16. The first feature

The skeleton starts and answers `/healthz`. This chapter adds the
first thing a user can do: write a snippet, save it, see it, and find
it in a list. That one feature crosses every layer of the app: a table
and queries in `store.go`, routes and handlers, HTML templates, a
stylesheet, and the `embed` directive that puts the templates into the
binary.

Crossing every layer is what makes the first feature a good exercise in
prompting. You can ask for it in one prompt, or in one prompt per
layer. Both work. They produce different diffs, and the difference is
what this chapter is about.

## What the spec asks for

From `spec.md`, the parts that belong to this feature:

- `GET /`: the newest 50 snippets, newest first, title and created
  time; "No snippets." when there are none.
- `GET /snippets/new`: a form with title, body and a Save button.
- `POST /snippets`: title 1 to 100 characters after trimming spaces,
  body 1 to 20000 characters and not only white space. Invalid input
  answers 422 with the form, one message per problem, values kept.
  Valid input is stored and answered with 303 to `/snippets/{id}`.
- `GET /snippets/{id}`: title, time, body in `<pre><code>`, escaped.
  404 for an id that is not a positive integer or does not exist.

Search on the home page and the raw view are separate steps, in
[Chapter 19](19-small-steps.html) and [Chapter 18](18-tests.html). This
chapter leaves them out on purpose, and the prompts say so.

## Option 1: one prompt for the feature

```text
Implement creating, viewing and listing snippets as described in
spec.md: GET /, GET /snippets/new, POST /snippets and
GET /snippets/{id}. Leave out search (the q parameter) and the raw
view for now. Templates in templates/, embedded; a small stylesheet
in static/. Done when go vet ./... passes and the flow works with curl.
```

This is a good prompt for a developer who has done this before and
wants the result quickly. Claude will plan the store functions, the
handlers and the templates together, and the pieces will fit. The cost
is the size of the diff: in the reference repository, this feature is
about 330 lines over ten files. You will read every one of them before
committing, and reading 330 lines of code you did not write, in one
sitting, is where reviews get careless.

## Option 2: one prompt per layer

The same feature in three prompts, each reviewed and checked before
the next:

```text
In store.go, add the Snippet type and three methods for the spec's
snippets table:
- CreateSnippet(title, body string) (int64, error), created = now in
  UTC in the spec's format;
- Snippet(id int64) (Snippet, error), returning ErrNotFound for a
  missing id;
- ListSnippets(limit int) ([]Snippet, error), newest first.
No handlers yet. Done when go vet ./... passes.
```

```text
Add the handlers and routes for GET /, GET /snippets/new,
POST /snippets and GET /snippets/{id}, using the store methods.
Validation and status codes exactly as in spec.md. Render HTML with
html/template from templates/*.html, embedded with embed, with one
base layout. Put shared rendering and error helpers in app.go.
```

```text
Add static/style.css, embedded and served under /static/, and link it
from the base template. Plain CSS, readable without it, no web fonts,
no CDN.
```

Each diff is small enough to read in a few minutes, and each step has
its own check: after the first, the code compiles; after the second,
`curl` can create and view a snippet; after the third, the page looks
like a page.

Neither option is the right one. One prompt suits a feature you could
write yourself without thinking, in code you know. Layered prompts suit
a feature where you want to see each decision: the first time a table
is created, the first templates, anything about security. For Snipbox
the second option is the better habit, because the decisions made here
(how errors are handled, how templates are rendered) are copied by
every later feature.

::: try-this
Before sending the first layered prompt, ask Claude in plan mode for
the *signatures only* of the store methods, the handlers and the
template names for the whole feature. Ten lines of plan show whether
the three layers will fit together, before any of them exists.
:::

## Reading the store diff

The store layer, as written in the reference repository:

```go
// CreateSnippet stores a snippet and returns its id.
func (s *Store) CreateSnippet(title, body string) (int64, error) {
	res, err := s.db.Exec(`INSERT INTO snippets (title, body, created) VALUES (?, ?, ?)`,
		title, body, time.Now().UTC().Format(timeFormat))
	if err != nil {
		return 0, fmt.Errorf("insert snippet: %w", err)
	}
	return res.LastInsertId()
}

// Snippet returns one snippet.
func (s *Store) Snippet(id int64) (Snippet, error) {
	row := s.db.QueryRow(`SELECT id, title, body, created FROM snippets WHERE id = ?`, id)
	sn, err := scanSnippet(row)
	if errors.Is(err, sql.ErrNoRows) {
		return Snippet{}, ErrNotFound
	}
	return sn, err
}
```

What to check in a data layer, every time:

- **Parameters.** Values reach SQL through `?`, never through string
  building. `CLAUDE.md` says so, and this is where it is checked.
- **Column order.** `SELECT id, title, body, created` must match the
  order of the `Scan` arguments in `scanSnippet`. The compiler cannot
  check this, and a mismatch is not always an error: two text columns
  in the wrong order give swapped data, silently.
  [Chapter 17](17-running-and-debugging.html) has a version where this
  went wrong.
- **Errors with context.** `fmt.Errorf("insert snippet: %w", err)`
  adds what was being done and keeps the original error for
  `errors.Is`.
- **Not found is not a failure.** `sql.ErrNoRows` becomes the store's
  own `ErrNotFound`, so handlers can answer 404 without knowing about
  `database/sql`.
- **Time.** The time is stored in UTC in the spec's text format, and
  parsed back with the same layout in `scanSnippet`.

## Reading the handler diff

The handler for `POST /snippets`:

```go
func (a *app) createSnippet(w http.ResponseWriter, r *http.Request) {
	if err := r.ParseForm(); err != nil {
		http.Error(w, "Bad Request", http.StatusBadRequest)
		return
	}
	title := strings.TrimSpace(r.PostForm.Get("title"))
	body := r.PostForm.Get("body")

	var problems []string
	if title == "" || utf8.RuneCountInString(title) > maxTitle {
		problems = append(problems, fmt.Sprintf("Title must be 1 to %d characters.", maxTitle))
	}
	if strings.TrimSpace(body) == "" || utf8.RuneCountInString(body) > maxBody {
		problems = append(problems, fmt.Sprintf("Body must be 1 to %d characters.", maxBody))
	}
	if len(problems) > 0 {
		a.render(w, r, http.StatusUnprocessableEntity, "new.html", map[string]any{
			"Problems": problems, "Title": title, "Body": body,
		})
		return
	}

	id, err := a.store.CreateSnippet(title, body)
	if err != nil {
		a.serverError(w, r, err)
		return
	}
	http.Redirect(w, r, fmt.Sprintf("/snippets/%d", id), http.StatusSeeOther)
}
```

Hold it against the spec: trimmed title, a body that is not only white
space, lengths counted in characters (`utf8.RuneCountInString`, not
`len`, which counts bytes), 422 with the values kept, 303 after a
successful POST so that reloading the page does not submit the form
again. Every `return` after a response is written is there; a missing
`return` after `http.Error` is a common bug that the compiler does not
catch.

`serverError` logs the details and sends only "Internal Server Error"
to the client, as the spec's Errors section asks.

## Templates and embed

The templates are files in `templates/`, but the binary does not read
them from disk. `app.go` embeds them:

```go
//go:embed templates/*.html
var templateFS embed.FS

//go:embed static
var staticFS embed.FS
```

The `//go:embed` lines are directives for the compiler, not comments:
no space after `//`, directly above a package-level variable. The
files are inside the program after `go build`, so the binary can be
copied to a server alone. The cost: after editing a template you must
restart the server (`CLAUDE.md` says this, because Claude will
otherwise be surprised that a change does not show).

`parsePages` parses `base.html` together with each page template, so
each page fills in the `title` and `main` blocks of one shared layout.
`render` executes a page into a buffer first, and only writes the
response when the template succeeded. The reason is easy to show. The
same `render` writing directly to the response, with a typo in a field
name in `view.html`:

    HTTP/1.1 200 OK
    Content-Type: text/html; charset=utf-8
    ...
    <main>

    <h1>Internal Server Error

The status 200 was already sent when the template failed, so the
browser gets half a page and the error text in the middle of it, and
the log has an extra line:

    http: superfluous response.WriteHeader call from main.(*app).serverError (app.go:89)

With the buffer, the same mistake gives a clean 500. If Claude writes a
renderer that executes into `w`, ask for the buffer.

All the templates use `html/template`, which escapes values for the
place they appear in. `{{.Snippet.Body}}` inside `<pre><code>` turns
`<` into `&lt;`. Nothing in this feature needs `template.HTML`, and
`CLAUDE.md` forbids it for user input.

## Checking with curl

Claude ran checks before reporting. Run your own; they take a minute.
Start the server in one terminal:

```bash
go run . -addr localhost:4000 -db snipbox.db
```

In another, create a snippet:

```bash
curl -si -d 'title=Hello&body=fmt.Println("hello")' localhost:4000/snippets | head -4
```

    HTTP/1.1 303 See Other
    Location: /snippets/1
    Date: Wed, 16 Dec 2026 05:02:08 GMT
    Content-Length: 0

View it, and the list:

```bash
curl -s localhost:4000/snippets/1 | sed -n '/<main>/,/<\/main>/p'
```

    <main>

    <h1>Hello</h1>
    <p class="meta">16 Dec 2026 05:02</p>
    <pre><code>fmt.Println(&#34;hello&#34;)</code></pre>

    </main>

The quotes in the body came back as `&#34;`: escaped, as they should
be. The error cases:

```bash
curl -s -o /dev/null -w "%{http_code}\n" -d 'title=&body=x' localhost:4000/snippets
curl -s -o /dev/null -w "%{http_code}\n" localhost:4000/snippets/42
```

    422
    404

And what is in the database:

```bash
sqlite3 -header -column snipbox.db 'SELECT * FROM snippets'
```

    id  title  body                  created
    --  -----  --------------------  -------------------
    1   Hello  fmt.Println("hello")  2026-12-16 05:02:08

The stored body is unescaped. Escaping happens when the page is
rendered, not when data is saved. That is the right place: the raw
view in [Chapter 18](18-tests.html) needs the body exactly as written.

Finally, open `http://localhost:4000/` in a browser and use the form
once. Curl does not check that the form posts to the right URL or that
the page is usable.

## Reading the whole diff

Before the commit, the overview:

```bash
git add -A
git diff --staged --stat
```

     app.go                  | 85 ++++++++++++++++++++++++++++++++++++++-----
     handlers.go             | 97 +++++++++++++++++++++++++++++++++++++++++++++++++
     main.go                 |  5 ++-
     static/style.css        | 25 +++++++++++++
     store.go                | 69 +++++++++++++++++++++++++++++++++++
     templates/base.html     | 22 +++++++++++
     templates/home.html     | 15 ++++++++
     templates/new.html      | 12 ++++++
     templates/notfound.html |  5 +++
     templates/view.html     |  6 +++
     10 files changed, 331 insertions(+), 10 deletions(-)

The list of files is the first check: every file belongs to the
feature. `main.go` changed by five lines; look at why:

```bash
git diff --staged main.go
```

```diff
-	app := newApp(store)
+	app, err := newApp(store)
+	if err != nil {
+		log.Fatal(err)
+	}
```

`newApp` now parses the templates, which can fail, so it returns an
error. A change in a file you did not expect is not wrong by itself;
it needs a reason you can name.

Then commit, with a message that says what the feature does:

    Add creating, viewing and listing snippets

    Store: CreateSnippet, Snippet, ListSnippets. Handlers for /, /snippets/new,
    POST /snippets and /snippets/{id}, with templates embedded in the binary.
    Invalid input gives 422 with the form filled in again.

## Homework

Files are in `exercises/16/homework/`.

::: homework
### Problem 1 — The raw view

Write the prompt for `GET /snippets/{id}/raw` as the spec describes it.
Do not send it yet: [Chapter 18](18-tests.html) builds it test first.

### Problem 2 — Review a diff

`exercises/16/homework/02-diff.txt` is another version of this
feature's handler and template changes. It works when you try it in a
browser. Find at least four problems.

### Problem 3 — Acceptance criteria with curl

Write `curl` commands that check acceptance criteria 7, 8 and 9 of the
spec (empty title, body length limits, script tags in the body), and
the output each should give. Run them against your server.

### Challenge — Why a buffer

Change `render` in your copy so that it executes the template directly
into `w`, put a typo in a field name in `view.html`, and request a
snippet. Explain every line of what the client receives and what the
log shows. Then undo both changes with Git.
:::

Stuck or finished? Open the
[homework solutions page](16-first-feature-solutions.html).
