# Snipbox v3

A Go web app for saving and sharing text snippets, with SQLite, accounts
and private snippets. v3 is v2 after the audit of Part 6: the weekend
features were removed, and the app has a cross-origin check, a login rate
limit, security headers, server timeouts, body limits, graceful shutdown
and JSON logs with security events. Project rules for Claude Code are in
`CLAUDE.md`.

Requirements: Go 1.26 or newer.

    go vet ./...
    go test -race ./...
    go run . -addr localhost:4000 -db snipbox.db

Both flags are required. Add `-secure-cookies` when the app is served
over HTTPS. Logs are JSON lines on standard output.
