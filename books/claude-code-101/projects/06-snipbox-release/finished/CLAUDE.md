# Snipbox

A Go web app for saving and sharing text snippets. Version 1.0.0; the
version is in `VERSION` and changes are in `changelog.md`.

## Commands

```bash
go vet ./...
go test -race ./...
go run golang.org/x/vuln/cmd/govulncheck@v1.11.0 ./...
go run . -addr localhost:4000 -db snipbox.db
CGO_ENABLED=0 go build -trimpath -ldflags "-X main.version=$(cat VERSION)" -o snipbox .
```

A task is finished when `go vet`, `go test -race` and `govulncheck` pass.

## Layout

One package `main`: `main.go` (flags, server, shutdown), `app.go` (routes,
middleware order, rendering), `auth.go` (accounts, sessions), `handlers.go`
(snippets), `middleware.go` (headers, logging, panics, login limit),
`store.go` (SQLite), `templates/*.html`, `static/`. `deploy/` holds the
systemd unit, the Caddyfile and the backup script.

## Rules

- Dependencies: standard library, `modernc.org/sqlite` and
  `golang.org/x/crypto`. Ask before adding any other module.
- Configuration values have no defaults. If a value is not given, ask; do
  not invent one.
- Load everything locally: no CDN links.
- HTML goes through `html/template`. Never convert user input to
  `template.HTML`.
- SQL uses `?` parameters. Never build SQL text from user input, including
  `ORDER BY` columns.
- Every state-changing route is a POST behind the cross-origin protection.
- A private snippet of someone else answers 404, never 403.
- Log security events with `a.logger` and `"security"` as the message,
  with an `event` field. Never log passwords, session tokens or snippet
  bodies.
- Do not change a test to make it pass. If a test looks wrong, say why and
  stop.

## Releases

- `VERSION`, the top `changelog.md` entry and the tag `vX.Y.Z` always match.
- Do not tag, push or create a GitHub release unless asked.
- No emoji in code, comments, logs, commit messages or the changelog.
