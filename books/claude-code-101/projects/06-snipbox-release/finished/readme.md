# Snipbox

A small web app for saving and sharing text snippets. Go, SQLite
(`modernc.org/sqlite`, no cgo), `html/template`.

Source: <https://github.com/antonraharja/snipbox>. This code is the
reference result of the book Claude Code 101 (https://ngoprek.org/claude-code-101/).

## Run

Go 1.26 or newer.

```bash
go run . -addr localhost:4000 -db snipbox.db
```

`-addr` and `-db` are required. `-secure-cookies` sends the session cookie
only over HTTPS; set it when the app runs behind HTTPS. `-version` prints the
version.

## Build a release

```bash
CGO_ENABLED=0 go build -trimpath -ldflags "-X main.version=$(cat VERSION)" -o snipbox .
```

Set `GOOS` and `GOARCH` to build for another system, for example
`GOOS=linux GOARCH=arm64`.

## Test

```bash
go vet ./...
go test -race ./...
go run golang.org/x/vuln/cmd/govulncheck@v1.11.0 ./...
```

`-race` needs cgo and a C compiler.

## Deploy

`deploy/` has a systemd unit, a Caddyfile for HTTPS in front of the app, and
a backup script. See the comments at the top of each file.

## Files for Claude Code and GitHub

`dot-claude/` is the project's `.claude/` directory, `dot-github/` its
`.github/` directory and `dot-gitignore` its `.gitignore`. Rename them when
you copy this folder into a repository.

## License

Apache License 2.0.
