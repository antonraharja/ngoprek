# Snipbox v1

A Go web app for saving and sharing text snippets, with SQLite. The
behaviour is described in `spec.md`; project rules for Claude Code are
in `CLAUDE.md`.

Requirements: Go 1.26 or newer. No C compiler is needed
(`modernc.org/sqlite` is pure Go), except for `go test -race`.

    go vet ./...
    go test ./...
    go run . -addr localhost:4000 -db snipbox.db

Both flags are required. The database file is created if it does not
exist.
