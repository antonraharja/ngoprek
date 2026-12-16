# Final project: Release Snipbox 1.0.0

Part 6 ended with Snipbox v3: tested, reviewed, its security findings
fixed. It has never left your computer. This project releases it: a
version number, deployment files, CI, the project's own Claude Code
extensions, a changelog, a tag, reproducible binaries, and a running
server.

Everything in this project was covered in Part 7. The work is mostly
Claude's; the decisions and the checks are yours.

The reference result is in `projects/06-snipbox-release/finished/`, and
published at <https://github.com/antonraharja/snipbox>. Compare with it
after you finish, not before.

## What to build

Starting from your Snipbox repository at v3 (or a copy of
`projects/05-snipbox-audit/finished/` committed into a new repository):

1. **A version.** A `-version` flag, a `version` variable set with
   `-ldflags`, `VERSION` with `1.0.0`, and the version in the start-up
   log line ([Chapter 30](30-building-and-deploying.html)).
2. **Deployment files** in `deploy/`: the systemd unit, the Caddyfile and
   the backup script, reviewed line by line, plus a restore test that you
   actually ran ([Chapter 30](30-building-and-deploying.html)).
3. **CI**: `.github/workflows/ci.yml` with formatting, vet, tests with
   the race detector, and `govulncheck` ([Chapter 32](32-claude-on-github.html)).
4. **Extensions**: the `gofmt` and `.env` hooks, tested with sample JSON;
   the `/release-check` skill; the read-only `security-reviewer`
   subagent ([Chapter 33](33-extending-claude-code.html)).
5. **The changelog**, with a "Known issues" section
   ([Chapter 31](31-versions-and-releases.html)).
6. **The release**: release commit, annotated tag, binaries for four
   systems with `SHA256SUMS`, checked by a second build from a fresh
   clone ([Chapter 31](31-versions-and-releases.html)).
7. **Optional, if you have a server and a domain**: the GitHub release
   and the deployment.

Work on a branch per step and merge each through a pull request, so CI
checks every step after step 3.

## Files

In `projects/06-snipbox-release/`:

- `projects/06-snipbox-release/prompts.txt`: one prompt per step. Steps
  2 to 4 point to the prompts of Chapters 30, 32 and 33.
- `projects/06-snipbox-release/checklist.md`: the release checklist.
  Tick each line yourself.
- `projects/06-snipbox-release/finished/`: Snipbox 1.0.0 as this book
  released it. `dot-claude/`, `dot-github/` and `dot-gitignore` are
  `.claude/`, `.github/` and `.gitignore`; rename them when you copy.

Compare with `finished/` after you have done each step, not before.
Your files will differ in details; the checklist decides whether they are
correct, not the diff.

## Hints

- Keep every prompt to one step. A session that writes the deploy files,
  the CI workflow and the changelog in one go produces one large diff
  that you will not read carefully.
- Ask Claude to list the values it chose that you did not give it. In
  deployment files, every such value is a decision about your server.
- Test the hooks before you enable them. A hook that fails silently
  looks exactly like a hook that passes.
- Run `/release-check 1.0.0` before you tag, and read its evidence, not
  only its last line.
- If the reproducibility check fails, do not publish. Find out why first:
  [Chapter 31's solutions](31-versions-and-releases-solutions.html) show
  one real cause.
- The changelog lists the client address behind a proxy as a known
  issue. If you did the Challenge of Chapter 30, you can fix it instead,
  and release that as part of 1.0.0, or later as 1.1.0. Either is fine;
  an issue that is neither fixed nor written down is not.

## What you cannot use yet

Nothing is missing. This is the end of the book.

## Done?

Go through `checklist.md` line by line. Then ask someone else to do two
things with only your repository and its `readme.md`: build the release
binary and check its checksum against your `SHA256SUMS`, and explain
from the changelog what 1.0.0 does and what it does not do yet. If they
manage both without asking you, Snipbox 1.0.0 is released.

From here, every change to Snipbox follows the same loop the book has
built up: a prompt with a clear goal, a plan, a diff you read, tests,
a commit, a pull request that CI checks, a changelog line, and a release.
