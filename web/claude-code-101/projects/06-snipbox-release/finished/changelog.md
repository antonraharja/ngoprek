# Changelog

All notable changes to Snipbox are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

## [1.0.0] - 2026-12-16

First release.

### Added

- Snippets with a title and a body, public or private, listed newest first,
  with search and pages of 20.
- Raw view of a snippet as plain text.
- Accounts: register, log in, log out. Passwords are stored as bcrypt hashes;
  sessions are random tokens stored as SHA-256 hashes, sent in an HttpOnly,
  SameSite=Lax cookie.
- Owners can delete their snippets.
- Cross-origin protection for every POST, a limit of 5 login attempts per
  minute per client address, security headers, server timeouts and graceful
  shutdown.
- JSON logs on standard output, with security events (`register`, `login`,
  `login_failed`, `login_rate_limited`, `logout`, `cross_origin_rejected`,
  `private_snippet_denied`, `delete_denied`).
- `-version` prints the version set at build time.
- `GET /healthz` for monitoring.

### Known issues

- Behind a reverse proxy every request has the proxy's address. The login
  limit is then shared by all clients, and logs show the proxy's address.
  See Chapter 30.
- The home page query (`public = 1 OR owner_id = ?`) can be slow on a large
  database with few public snippets. See Chapter 24 for a UNION query.
- At 320 px wide, a long user name pushes the Log out button off the screen.
  The password rule is checked in bytes while the form says characters.
  Times are shown in UTC without saying so. See Chapter 23.

[Unreleased]: https://github.com/antonraharja/snipbox/compare/v1.0.0...HEAD
[1.0.0]: https://github.com/antonraharja/snipbox/releases/tag/v1.0.0
