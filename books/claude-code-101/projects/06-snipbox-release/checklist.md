# Release checklist: Snipbox 1.0.0

Tick each line yourself. "Claude said so" is not a tick.

## Code

- [ ] `snipbox -version` prints `dev` from `go run`, and `1.0.0` from a
      release build.
- [ ] `gofmt -l .` prints nothing.
- [ ] `go vet ./...` passes.
- [ ] `go test -race ./...` passes.
- [ ] `govulncheck` reports no vulnerabilities, with the newest Go patch
      release.

## Files

- [ ] `VERSION` is `1.0.0`.
- [ ] `changelog.md` has `## [1.0.0]` with today's date below an empty
      `## [Unreleased]`, and lists the known issue.
- [ ] `CLAUDE.md` has the build command and the release rules.
- [ ] `.gitignore` ignores the binary, `dist/`, `*.db`, `*.db-*`, `.env`
      and `.claude/security-events.log`.
- [ ] `.github/workflows/ci.yml` has `permissions: contents: read`.
- [ ] `deploy/snipbox.service` listens on `127.0.0.1` only, runs as
      `snipbox`, passes `-secure-cookies`, has `UMask=0077`.
      `systemd-analyze verify` complains about nothing but a missing
      binary.
- [ ] `caddy validate` prints `Valid configuration` for `deploy/Caddyfile`.
- [ ] `deploy/backup.sh` was run once, and the backup was restored into a
      second Snipbox that showed the data.
- [ ] Every hook script was tested with sample JSON, including a failing
      case.
- [ ] No secret in any committed file: `git grep -n -i -E 'sk-|token|password'`
      shows only code and placeholders.

## Release

- [ ] All of the above is merged to `main`, and CI passed on `main`.
- [ ] `/release-check 1.0.0` ends with READY.
- [ ] Commit "Release 1.0.0", annotated tag `v1.0.0`.
- [ ] `build-release.sh dist` built four binaries and `SHA256SUMS`;
      `go version -m` shows `v1.0.0` and `vcs.modified=false`.
- [ ] A second build from a fresh clone gave the same `SHA256SUMS`.
- [ ] Pushed the tag; created the GitHub release with the binaries and
      the changelog entry as notes.
- [ ] Deployed to the server; `/healthz` answers `ok` through HTTPS; the
      journal shows `"version":"1.0.0"`.
