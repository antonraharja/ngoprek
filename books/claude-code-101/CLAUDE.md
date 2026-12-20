# CLAUDE.md

Guidance for this book's content. The build, formats, and site are described in the repository root `CLAUDE.md`.

## What this is

A book about building software with Claude Code, for working developers who know a programming language but have not used an AI coding agent. The reader builds one app through the whole book, Snipbox (a Go web app with SQLite for saving and sharing text snippets): planning it, building it with prompts, reviewing and improving it, scanning it for stability and security problems and having Claude fix them, and releasing it through Git and GitHub.

```bash
../../book.sh rebuild claude-code-101                 # build this book
cd projects/06-snipbox-release/finished && go test ./...  # test the final app
```

## Parts

| Part | Chapters | Project |
|---|---|---|
| 1 Getting ready | 01-04: what Claude Code is, what you need, install and first session, how a session works | `project-00-explore-a-repo` |
| 2 Git and GitHub | 05-09: why version control, Git basics, branches (undo in 07a, worktrees in 07b), GitHub, pull requests | `project-01-first-repo` |
| 3 Talking to Claude | 10-14: prompts, plan mode and specs, CLAUDE.md and memory, the context window, permissions and settings | `project-02-snipbox-spec` |
| 4 Building the app | 15-19: scaffolding, first feature, running and debugging, tests, small steps and commits | `project-03-snipbox-v1` |
| 5 Improving it | 20-24: reviewing Claude's code, refactoring, adding accounts, UI, performance | `project-04-snipbox-v2` |
| 6 Stability and security | 25-29: stability scan, security review, secrets and dependencies, fixing findings, logging security events | `project-05-snipbox-audit` |
| 7 Shipping | 30-33: building and deploying, versions and releases, Claude on GitHub, extending Claude Code | `project-06-snipbox-release` |

## Snipbox versions

Every version is a complete Go module (`module example.com/snipbox`, `go 1.26.0`, dependencies `modernc.org/sqlite` and, from v2, `golang.org/x/crypto`). Each passes `go vet ./...` and `go test -race ./...`, except where a planted problem is the point.

| Directory | Version | Contents |
|---|---|---|
| `projects/03-snipbox-v1/finished/` | v1 | Snippets without accounts: list, search, create, view, raw. `log` package |
| `projects/04-snipbox-v2/finished/` | v2 | v1 plus accounts (bcrypt, sessions in SQLite), public and private snippets, delete, pagination, indexes |
| `projects/05-snipbox-audit/starter/` | weekend | v2 plus features added in a hurry, with planted problems (see `projects/05-snipbox-audit/findings.md`). Part 6 scans and fixes this one |
| `projects/05-snipbox-audit/finished/` | v3 | The weekend features removed (Chapter 28 fixes them in place instead, in `exercises/28/fixes.patch.txt`), plus cross-origin protection, login rate limit, security headers, server timeouts, graceful shutdown, `log/slog` with security events |
| `projects/06-snipbox-release/finished/` | 1.0.0 | v3 plus `-version` set by `-ldflags`, `VERSION`, `changelog.md`, CI workflow, deploy files |

A later chapter's text must match the version it works on. Change a version, then check every chapter that shows its code.

- **No made-up defaults**: `-addr` and `-db` are required flags; Snipbox exits with usage when they are empty. Examples run `go run . -addr localhost:4000 -db snipbox.db`.
- Example users are `ana` and `budi`. Passwords in examples are visibly fake (`correct horse battery`). Tokens and keys are `CHANGE-ME` placeholders or visibly fake (`sk-fake-...`).
- Templates are never named `index.html`: the build writes its own `index.html` into every directory of `exercises/` and `projects/`.

## Files that Claude Code would load

Claude Code reads `.claude/` directories and `.gitignore` files, and the site hides dotfiles from directory listings. So in `exercises/` and `projects/`:

- `dot-claude/` is a `.claude/` directory, `dot-github/` a `.github/` directory, `dot-gitignore` a `.gitignore`. The text tells the reader to rename them when copying.
- `CLAUDE.md` keeps its name: it is a valid example, and it only applies to its own directory.

## Accuracy

- Claude Code facts (commands, modes, settings, file locations) follow the official documentation at `https://code.claude.com/docs/en/`. Commands and settings change between releases: chapters say which version they were checked with (Claude Code 2.1.348, December 2026) and point to `/help` and the docs.
- Output of `git`, `go`, `curl`, `sqlite3`, `govulncheck` and `staticcheck` comes from real runs.
- Claude's replies in the text are shortened examples. Chapter 03 says that the wording differs on every run; do not present a reply as a recorded transcript.
- GitHub steps (account, `gh`, pull requests, Claude workflows) were not run against GitHub for this book. Chapters 08, 09 and 32 have a note that says so. Exception: Snipbox 1.0.0 is published at `https://github.com/antonraharja/snipbox` (only `projects/06-snipbox-release/finished/`, with the `dot-` names renamed, `LICENSE` added and the readme's rename paragraph replaced), and its CI workflow passed there. Keep that repository in step with `projects/06-snipbox-release/finished/`.
- Prices and usage limit numbers are not given; the text points to the pricing page.

## Content conventions

- **Languages**: English in `en/`, Indonesian in `id/`, with the same filenames in both.
- **Indonesian terms**: keep common technical terms in English, with a hyphen before Indonesian affixes (`di-commit`, `prompt-nya`): prompt, agent, session, context, context window, commit, branch, merge, push, pull request, repository, diff, review, test, bug, deploy, release, tag, token, file, folder, server, database, query, log, hook, skill, subagent, plugin, terminal, shell, permission, plan mode, output (label `Output:`). Code blocks keep English comments.
- **Prompts** are shown in fenced `text` blocks, the reader's shell commands in `bash` blocks.
- **Numbering**: chapters, their exercise folders, and homework share a zero-padded number.
- **Pedagogy pattern**: each chapter has "Try this" callouts and a "Homework" section. Chapters whose homework has checkable answers have a solutions page. Each part ends with a project that uses only what was taught up to that point. `project-NN-*` has NN = part number minus one.
- **Continuation pages**: `NNa-slug.md` expands Chapter NN without new numbering (06a, 07a, 07b, 08a, 09a, 10a, 11a, 12a, 13a, 13b, 14a, 33a). In `summary.md` it is a child of the chapter, after the chapter's solutions page, followed by its own solutions page; the chapter links to it under "More on this chapter" ("Lebih lanjut tentang bab ini"). Its files are `exercises/NN/practice/NNa-*` and `exercises/NN/homework/NNa-NN-*`, solutions in `exercises/NN/homework/solutions/NNa-NN-*`.
- **Chapter 07** covers branches only. Its file name `07-branches-and-undo.md` is older than the split and stays, so that published URLs keep working.
- **Homework heading in `id/`**: `## PR (pekerjaan rumah)`, because "PR" alone reads as pull request in this book.
- **Practice scripts** `06a-*`, `08a-*` and `09a-*` use fixed names and dates, so the hashes in the text match the reader's. Change a script, then update every hash on its page.
- **Exercise layout**: `exercises/NN/` holds prompts (`prompts.txt`), example files (CLAUDE.md, settings, hook scripts, specs) and small code samples. `homework/` holds starters, `homework/solutions/` the answers. Prompt files are `.txt` so the site shows them as text.
- **Platforms**: Claude Code runs on macOS, Linux and Windows (native or WSL 2). Commands are shown for a Bash shell (macOS, Linux, WSL, Git Bash), with Windows notes where they differ.

## Versioning

`version` holds `1.A.B` (A = major, B = minor; both unbounded positive ints, not capped at 9). Keep `version`, the git tag (prefixed with the book name, for example `claude-code-101/v1.2.3`), and the top `changelog.md` entry in sync on every release; the commit subject convention is a short description ending in `bump to X.Y.Z`.
