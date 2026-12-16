# Snipbox

A Go web app for saving and sharing text snippets. What it does and
what it does not do is in @spec.md. Read it before changing behaviour.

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
template parsing, `render`, error helpers), `store.go` (SQLite),
`handlers.go` (HTTP handlers), `templates/*.html` and `static/`
(embedded with `embed`). Tests: `store_test.go`, `handlers_test.go`.
Restart the server after editing templates or CSS.

## Rules

- Dependencies: standard library and `modernc.org/sqlite` only. Ask
  before adding any other module.
- Configuration values have no defaults. `-addr` and `-db` are required.
  If a value is not given, ask; do not invent one.
- Load everything locally: no CDN links for CSS, fonts or scripts.
- HTML goes through `html/template`. Never convert user input to
  `template.HTML`.
- SQL uses `?` parameters. Never build SQL text from user input.
- Limits: title 1-100 characters, body 1-20000. Invalid form input
  answers 422 and shows the form again with the entered values.
- Templates are never named `index.html`.
- Tests use `OpenStore(":memory:")` and `net/http/httptest`. Tests do
  not write files outside `t.TempDir()`.
- Do not change a test to make it pass. If a test looks wrong, say why
  and stop.

## Workflow

- Do not commit unless asked. One feature or fix per commit.
- Commit subjects: imperative, under 72 characters, no prefixes.
- Do not add features that are under "Later" in spec.md.
- No emoji in code, comments, logs or commit messages.
