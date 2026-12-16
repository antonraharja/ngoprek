---
name: release-check
description: Check that Snipbox is ready to be released as a given version. Use before tagging a release.
argument-hint: "[version, for example 1.1.0]"
disable-model-invocation: true
---

Check whether this repository is ready to release version $ARGUMENTS.
If no version was given, stop and ask for one. Do not change any file,
do not commit, tag or push. Report only.

Check, in this order, and report each as PASS or FAIL with the evidence:

1. `git status --porcelain` prints nothing.
2. The current branch is `main` and `git log origin/main..HEAD` is empty.
3. `VERSION` contains exactly $ARGUMENTS.
4. `changelog.md` has a `## [$ARGUMENTS] - YYYY-MM-DD` entry directly below
   `## [Unreleased]`, with today's date, and `[Unreleased]` is empty.
5. Every commit since the previous tag (`git describe --tags --abbrev=0`)
   that changes behaviour is covered by a line in that entry. List the
   commits that are not.
6. No tag `v$ARGUMENTS` exists yet (`git tag -l`).
7. `gofmt -l .` prints nothing.
8. `go vet ./...` passes.
9. `go test -race ./...` passes.
10. `go run golang.org/x/vuln/cmd/govulncheck@v1.11.0 ./...` reports no
    vulnerabilities.
11. `CGO_ENABLED=0 go build -trimpath -ldflags "-X main.version=$ARGUMENTS" -o /dev/null .`
    succeeds.

End with one line: READY or NOT READY, and the failed checks.
