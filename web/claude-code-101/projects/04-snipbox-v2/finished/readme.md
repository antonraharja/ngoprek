# Snipbox v2

A Go web app for saving and sharing text snippets, with SQLite and user
accounts: register, log in, public and private snippets, delete your own.
The behaviour is described in `spec.md`; project rules for Claude Code
are in `CLAUDE.md`.

Requirements: Go 1.26 or newer. No C compiler is needed
(`modernc.org/sqlite` is pure Go), except for `go test -race`.

    go vet ./...
    go test ./...
    go run . -addr localhost:4000 -db snipbox-v2.db

`-addr` and `-db` are required. The database file is created if it does
not exist. A v1 database file does not work: v2 stops with
"no such column: owner_id". Use a new file, or migrate the v1 file
first (Chapter 22, Challenge).

`-secure-cookies` sends the session cookie only over HTTPS. Use it when
Snipbox is served over HTTPS.

v2 is not hardened for the open internet: see "Not in v2" in `spec.md`.
