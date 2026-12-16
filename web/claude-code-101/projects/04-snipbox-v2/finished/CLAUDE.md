# Snipbox

A Go web app for saving and sharing text snippets, with accounts. What it
does and what it does not do is in @spec.md. Read it before changing
behaviour.

## Commands

```bash
go build ./...
go vet ./...
go test ./...            # add -race where cgo and a C compiler are available
go run . -addr localhost:4000 -db snipbox.db
```

A task is finished when `go vet ./...` and `go test ./...` pass.

## Layout

One package `main`: `main.go` (flags, server), `app.go` (router,
template parsing, `render`, error helpers), `store.go` (SQLite: users,
snippets, sessions), `auth.go` (register, login, logout, sessions,
`requireLogin`), `handlers.go` (snippet handlers, `visibleSnippet`),
`templates/*.html` and `static/` (embedded with `embed`). Tests:
`store_test.go`, `handlers_test.go`. Restart the server after editing
templates or CSS. A v1 database file does not work with v2; use a new
file.

## Rules

- Dependencies: standard library, `modernc.org/sqlite` and
  `golang.org/x/crypto`. Ask before adding any other module.
- Configuration values have no defaults. `-addr` and `-db` are required.
  If a value is not given, ask; do not invent one.
- Load everything locally: no CDN links for CSS, fonts or scripts. No
  JavaScript unless asked.
- HTML goes through `html/template`. Never convert user input to
  `template.HTML`, and never build HTML in Go.
- SQL uses `?` parameters. Never build SQL text from user input.
- Every handler that shows or returns a snippet goes through
  `visibleSnippet`. Someone else's private snippet answers 404, never
  403.
- Ownership checks are in the SQL as well (`owner_id = ?`), not only in
  the handler.
- Passwords: bcrypt with `bcrypt.DefaultCost`. Do not change the cost.
  Session tokens come from `crypto/rand`; store only their SHA-256 hash.
- Actions that change data are POST forms with a button, never links.
- Limits: title 1-100 characters, body 1-20000; name 3-32 of `a-z0-9_-`;
  password 10-72 bytes. Invalid form input answers 422 and shows the
  form again with the entered values, except passwords.
- Templates are never named `index.html`.
- Tests use `OpenStore(":memory:")` and `net/http/httptest`. Tests do
  not write files outside `t.TempDir()`.
- Do not change a test to make it pass. If a test looks wrong, say why
  and stop.
- The items under "Not in v2" in spec.md are Part 6 work. Do not add
  them as a side effect of another task.

## Workflow

- Do not commit unless asked. One feature or fix per commit.
- Commit subjects: imperative, under 72 characters, no prefixes.
- Do not add features that are under "Later" in spec.md.
- Benchmarks and seeded databases use files in a temp directory, never
  snipbox.db.
- No emoji in code, comments, logs or commit messages.
