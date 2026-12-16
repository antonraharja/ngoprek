Title: Limit the name argument to 32 characters

## What

`snipbox` now rejects a name longer than 32 characters: it prints
"snipbox: name is longer than 32 characters" to stderr and exits with
status 2.

## Why

Names are shown in a fixed-width column later. A very long name broke
the layout, and nothing stopped it.

## How it was tested

- `go test ./...`: the new `TestLongNameRejected` runs the program with
  a 33-character name and checks the error.
- By hand: `go run . ana` prints `snipbox: ana`; a 32-character name is
  accepted.

## Notes for the reviewer

- The limit counts characters (runes), not bytes, so a name in a
  non-Latin script is not cut off early.
- The test runs `go run`, so it needs the Go toolchain and takes about a
  second. A faster test would call a function; that needs the check to
  move out of `main`, which is left for a later change.
