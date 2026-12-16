# 33. Extending Claude Code — Homework solutions

The solution files are in `exercises/33/homework/solutions/`.

## Problem 1 — A go vet hook

**How to think about it.** Three decisions:

1. Which files: only `.go` files, and only if the file still exists.
2. What to vet: `go vet` works on packages, not single files. Run it in
   the directory of the edited file, on `.`.
3. How Claude learns about a problem: exit code 2 with the report on
   standard error. For `PostToolUse` the edit has already happened, so
   exit 2 does not undo it; it puts the report in front of Claude.

**Worked solution.** `exercises/33/homework/solutions/01-govet-hook.sh`:

```bash
file="$(jq -r '.tool_input.file_path // empty')"
case "$file" in
*.go) ;;
*) exit 0 ;;
esac
[ -f "$file" ] || exit 0

dir="$(dirname -- "$file")"
if ! out="$(cd "$dir" && go vet . 2>&1)"; then
	# Exit code 2: the report on stderr goes back to Claude.
	echo "go vet found problems after editing $file:" >&2
	echo "$out" >&2
	exit 2
fi
exit 0
```

Tested in a scratch module with an `ugly.go` that passes a string to
`%d`:

```go
func main() {
	fmt.Printf("%d\n", "five")
}
```

```bash
./01-govet-hook.sh < edit-sample.json; echo "exit=$?"
```

Output:

    go vet found problems after editing ugly.go:
    ugly.go:6:14: fmt.Printf format %d has arg "five" of wrong type string
    exit=2

After changing `%d` to `%s`, the same command prints only:

    exit=0

The unfinished starter also printed `exit=0` for the broken file. A hook
that silently does nothing looks the same as one that passes. Always
test the failing case.

**Common mistakes.**

- `go vet "$file"`. Vetting one file of a package with several files
  reports names from the other files as undefined.
- Exiting 1 on a vet problem. That is a non-blocking error; the report
  does not reach Claude as a reason to act.
- Running `go vet ./...` from the project root on every edit. Correct,
  but slow in a large project; the hook runs after every single edit.

## Problem 2 — Fix a subagent

**Worked solution.** Problems in `02-test-writer.md`:

| Line | Problem |
|---|---|
| `name: test-writer` | The name says "writer", the text says "read-only reviewer" |
| `description: Helps with tests.` | Claude uses the description to decide when to delegate. "Helps with tests" matches almost everything and says nothing about what comes back |
| `tools: ..., Edit, Write, Bash` | A "read-only" agent with edit and shell tools is not read-only. The instruction is a request; the tools list is the limit |
| "make them better" | No definition of done, no format for the result |
| "Fix any test that fails so that it passes" | The worst instruction a test agent can get: a failing test usually means the code is wrong. Snipbox's `CLAUDE.md` forbids it |
| "Run whatever you need" | Contradicts read-only and invites any command |

The corrected version,
`exercises/33/homework/solutions/02-test-writer.md`, is renamed
`test-reviewer`, has `tools: Read, Grep, Glob`, a description that says
when to use it and what it returns, three kinds of problems to report,
a result format (one table row per missing test case: input, expected
result), and "Never suggest changing a test so that it passes".

## Problem 3 — A project MCP configuration

**Worked solution.** The file contains a token:

```json
        "Authorization": "Bearer sk-fake-1234567890abcdef"
```

`.mcp.json` is committed, so the token would be in the repository and in
its history for everyone who can clone it. The fix is the environment
variable expansion of `.mcp.json`:

```json
        "Authorization": "Bearer ${TRACKER_TOKEN}"
```

Each developer sets `TRACKER_TOKEN` in their own environment. If the
file with the real token had already been committed, removing the line
is not enough: the token is in the history. Revoke it and create a new
one, as in [Chapter 27](27-secrets-and-dependencies.html).

A second question to ask before committing: should every developer of
this project get this server at all? If it is your personal tool, add it
with `--scope local` or `--scope user` and keep it out of `.mcp.json`.

## Challenge — A changelog skill

One possible `.claude/skills/changelog-entry/SKILL.md`:

```text
---
name: changelog-entry
description: Draft the changelog entry for the commits since the last release tag. Reports a draft; changes no file.
disable-model-invocation: true
---

Draft the changelog entry for the next release of this repository.
Do not edit, commit or tag anything.

1. Find the last release tag with `git describe --tags --abbrev=0`.
2. List the commits since then with `git log --oneline <tag>..HEAD`.
   Read `git show --stat` for each, and the full diff where the subject
   does not say what changed for someone who runs the app.
3. Propose the next version under Semantic Versioning, naming the commit
   that decides it.
4. Write the entry in Keep a Changelog format (Added, Changed,
   Deprecated, Removed, Fixed, Security; leave out empty sections), for
   someone who runs the app.
5. List the commits you left out, each with the reason.
6. List anything you could not decide from the commits, such as whether
   a dependency update fixes a vulnerability. Do not guess.
```

The settings:

- `name`: the command, `/changelog-entry`.
- `description`: short, and it says that the skill does not change files,
  so it is clear from the list of skills what using it does.
- `disable-model-invocation: true`: you start it. A draft changelog is
  part of a release, which is your decision.
- No `argument-hint`: it takes no arguments; the version is proposed, not
  given.

Step 6 is the one most drafts leave out. Without it, the gaps are filled
with plausible guesses, and a guess in a changelog reads like a fact.
