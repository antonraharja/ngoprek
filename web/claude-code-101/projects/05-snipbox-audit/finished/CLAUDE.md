# Snipbox

A Go web app for saving and sharing text snippets, with accounts and
private snippets. This is v3: v2 after the security audit of Part 6.

## Commands

```bash
go build ./...
go vet ./...
go test -race ./...
govulncheck ./...
go run . -addr localhost:4000 -db snipbox.db
```

A task is finished when `go vet ./...` and `go test -race ./...` pass.

## Layout

One package `main`: `main.go` (flags, server, shutdown), `app.go`
(routes, templates, middleware order), `auth.go` (accounts, sessions,
login), `handlers.go` (snippet pages), `middleware.go` (headers, request
log, panic recovery, login limiter), `store.go` (SQLite),
`templates/*.html` and `static/` (embedded).

## Rules

- Dependencies: standard library, `modernc.org/sqlite`,
  `golang.org/x/crypto`. Ask before adding any other module; name the
  module, the reason and the standard library alternative.
- Configuration values have no defaults. `-addr` and `-db` are required.
  If a value is not given, ask; do not invent one.
- No secrets in code or in committed files. Secrets come from the
  environment; an empty value turns the feature off.
- Load everything locally: no CDN links.
- HTML goes through `html/template`. Never convert user input to
  `template.HTML`.
- SQL uses `?` parameters. Column names and ORDER BY clauses come from
  fixed allow lists, never from the request.
- Every route that loads a snippet goes through `visibleSnippet`. A
  private snippet of someone else answers 404.
- Redirect targets taken from a request must be local paths.
- Errors go to `a.serverError`: logged, and only "Internal Server Error"
  to the client.
- Log security events with `a.logger` and the message `security`:
  register, login, login_failed, login_rate_limited, logout,
  cross_origin_rejected, private_snippet_denied, delete_denied. Fields:
  `event`, `user`, `ip`, and `snippet` where it applies.
- Never log passwords, session tokens, cookies, form bodies, query
  strings, or error text that can contain a URL.
- Every network call has a timeout. Every request body has a size limit.
- Templates are never named `index.html`.
- Do not change a test to make it pass. If a test looks wrong, say why
  and stop.

## Workflow

- Do not commit unless asked. One feature or fix per commit; a fix of an
  audit finding names the finding in the commit message.
- A security fix starts with a regression test that fails.
- No emoji in code, comments, logs or commit messages.
