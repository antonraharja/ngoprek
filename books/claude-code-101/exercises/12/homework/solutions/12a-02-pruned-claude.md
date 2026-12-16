# Snipbox

A Go web app for saving and sharing text snippets. Version 1.0.0; the
version is in `VERSION` and changes are in `changelog.md`.

## Commands

```bash
go vet ./...
go test -race ./...
go run golang.org/x/vuln/cmd/govulncheck@v1.11.0 ./...
go run . -addr localhost:4000 -db snipbox.db
```

A task is finished when `go vet`, `go test -race` and `govulncheck` pass.

## Layout

One package `main`: `main.go`, `app.go`, `auth.go`, `handlers.go`,
`middleware.go`, `store.go`, `templates/*.html`, `static/`. `deploy/`
holds the systemd unit, the Caddyfile and the backup script.

## Rules

- Dependencies: standard library, `modernc.org/sqlite` and
  `golang.org/x/crypto`. Ask before adding any other module.
- Configuration values have no defaults. If a value is not given, ask;
  do not invent one.
- HTML goes through `html/template`. Never convert user input to
  `template.HTML`.
- SQL uses `?` parameters. Never build SQL text from user input,
  including `ORDER BY` columns.
- Every handler that shows or returns a snippet goes through
  `visibleSnippet`. Someone else's private snippet answers 404, never 403.
- Log security events with `a.logger` and `"security"` as the message,
  with an `event` field. Never log passwords, session tokens or snippet
  bodies.
- Do not change a test to make it pass. If a test looks wrong, say why
  and stop.

## Workflow

- Do not commit unless asked.
- No emoji in code, comments, logs or commit messages.
