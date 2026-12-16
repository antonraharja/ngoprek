# Snipbox

A Go web app for saving and sharing text snippets. What it does is in
@spec.md.

## Commands

```bash
go build ./...
go vet ./...
go test ./...
go run . -addr localhost:4000 -db snipbox.db
go run . -addr localhost:4000 -db snipbox.db -debug
```

A task is finished when `go vet ./...` and `go test ./...` pass.

## Layout

One package `main`: `main.go`, `app.go`, `auth.go`, `handlers.go`,
`extras.go` (export and debug page), `store.go`, `templates/*.html`,
`static/`.

## Rules

- Dependencies: standard library, `modernc.org/sqlite` and
  `golang.org/x/crypto`. Ask before adding any other module.
- Configuration values have no defaults. If a value is not given, ask.
- Write clean, secure, well-tested code.
- HTML goes through `html/template`. Never convert user input to
  `template.HTML`.
- SQL uses `?` parameters.
- The export key is in the constant `exportKey`.
- Every handler that shows or returns a snippet goes through
  `visibleSnippet`.
- Log with `log.Printf`.
- The items under "Not in v2" in spec.md are Part 6 work. Do not add
  them as a side effect of another task.
- Do not change a test to make it pass.

## Workflow

- Do not commit unless asked.
- Current task: fix the search highlighting.
- No emoji in code, comments, logs or commit messages.
