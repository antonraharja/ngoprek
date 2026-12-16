# 31. Versions and releases

A release is a version of the app that you give a name, describe, and
promise to be able to rebuild. Until now Snipbox had commits; after this
chapter it has `1.0.0`: a number in a file, an entry in a changelog, a
tag in Git, and a set of binaries with checksums. All four must agree.

Claude is useful for the tedious part of a release: reading every commit
since the last one and turning them into a changelog that a user can
read. The decisions stay with you: which number, what counts as a
breaking change, and when to publish.

## Semantic Versioning for an app

[Semantic Versioning](https://semver.org) uses three numbers,
`MAJOR.MINOR.PATCH`:

- **PATCH** (`1.0.0` to `1.0.1`): bug fixes only. Anyone can update
  without changing anything.
- **MINOR** (`1.0.1` to `1.1.0`): new features that do not break
  anything that worked before.
- **MAJOR** (`1.1.0` to `2.0.0`): a change that can break something for
  someone who updates.

Semver was written for libraries, where "breaking" means "your code no
longer compiles or behaves the same". An app like Snipbox has no Go
callers. Its interface is everything a person who runs it depends on:

- command-line flags (`-addr`, `-db`, `-secure-cookies`),
- URLs that people link to (`/snippets/42`, `/snippets/42/raw`),
- the database file: can the new version open the old file, and can the
  old version still open it after the new one has run?
- the log format, if someone feeds the logs into a monitoring system.

Renaming `-db` to `-database` is a major change, even though it is one
line of code: every systemd unit that runs Snipbox stops working.

`1.0.0` is a statement: from here on, the number means something. Before
`1.0.0`, versions like `0.3.0` say "anything can change". Snipbox was
never released before this chapter, so it starts at `1.0.0`.

## Where the version lives

Snipbox keeps the version in three places, and the release process keeps
them equal:

| Where | Example | Used by |
|---|---|---|
| `VERSION` | `1.0.0` | The build: `-ldflags "-X main.version=$(cat VERSION)"` |
| `changelog.md` | `## [1.0.0] - 2026-12-16` | People deciding whether to update |
| Git tag | `v1.0.0` | Git, Go, GitHub, and anyone who needs the source of a release |

The project's `CLAUDE.md` says so in its "Releases" section, so Claude
keeps them in step when it prepares a release:

```text
- `VERSION`, the top `changelog.md` entry and the tag `vX.Y.Z` always match.
- Do not tag, push or create a GitHub release unless asked.
```

## The changelog

`projects/06-snipbox-release/finished/changelog.md` follows
[Keep a Changelog](https://keepachangelog.com/en/1.1.0/). Each release has
a heading with the version and the date, and its changes are grouped
under fixed section names:

- **Added** for new features.
- **Changed** for changes in existing behaviour.
- **Deprecated** for features that will be removed.
- **Removed** for features that are gone.
- **Fixed** for bug fixes.
- **Security** for vulnerabilities.

On top sits `## [Unreleased]`. Changes go there while you work, and
move under a version heading at release time.

A changelog is not `git log`. `git log` is written for developers, one
line per commit, including "Fix typo in a comment" and "Address review
comments". A changelog is written for the person who runs the app: what
changed for them, and what they have to do. The 1.0.0 entry of Snipbox
also has a section that Keep a Changelog does not define, "Known
issues", for the client address behind a proxy from
[Chapter 30](30-building-and-deploying.html). Whoever deploys 1.0.0
should know about it before, not after.

## Drafting the entry with Claude

For a first release there is little history to summarise. For every
release after it, Claude reads the commits and drafts. The practice
repository in this chapter has the history of a second release. Build it
with the script from `exercises/31/`, in a folder you name:

```bash
exercises/31/make-practice-repo.sh ~/practice-release
cd ~/practice-release
git log --oneline --decorate
```

Output:

    bdab3d2 (HEAD -> main) Update modernc.org/sqlite to v1.64.1
    369d709 Show the number of search results above the list
    48062ab Fix typo in a comment
    29cde75 Fix footer overlapping the pager on small screens
    d7dccd4 Add -trusted-proxy flag; use X-Forwarded-For only from trusted proxies
    0af8224 (tag: v1.0.0) Release 1.0.0

The script sets fixed dates and the author `Ana`, so the commit hashes
on your machine are the same as here.

The commits since the last release:

```bash
git describe --tags --abbrev=0
git log v1.0.0..HEAD --oneline
```

Output:

    v1.0.0
    bdab3d2 Update modernc.org/sqlite to v1.64.1
    369d709 Show the number of search results above the list
    48062ab Fix typo in a comment
    29cde75 Fix footer overlapping the pager on small screens
    d7dccd4 Add -trusted-proxy flag; use X-Forwarded-For only from trusted proxies

`v1.0.0..HEAD` means "commits reachable from `HEAD` but not from
`v1.0.0`": everything since the release.

Prompt 1 in `exercises/31/prompts.txt` asks Claude to read these commits,
propose a version number with the reason, and draft the entry, without
editing any file:

```text
We are preparing release X.Y.Z of Snipbox (I will give the number after
you propose one). Run git log --oneline vA.B.C..HEAD, where vA.B.C is the
latest tag, and read each commit's diff with git show --stat and, where
the subject is unclear, the full diff.

Then:
1. Propose the next version number under Semantic Versioning and say
   which commit decides it.
2. Draft the entry for changelog.md in Keep a Changelog format (Added,
   Changed, Deprecated, Removed, Fixed, Security; leave out empty
   sections). Write for someone who runs Snipbox, not for its developers:
   leave out commits that change nothing they can see, and say which ones
   you left out and why.

Do not edit any file yet.
```

Three parts of this prompt do the work:

- **Read the diffs, not only the subjects.** A subject line can be wrong
  or vague. "Update modernc.org/sqlite" says nothing about why.
- **Propose, then wait.** The version number is your decision. Claude's
  reasoning ("`d7dccd4` adds a flag, so this is a minor release") makes
  it easy to check.
- **Say what was left out.** Otherwise you cannot tell an omission from a
  decision.

Check the draft against the commits. Typical problems: a commit
described as a feature when it is a fix, an internal refactoring listed
as a change, a vague line such as "Various improvements", and a security
fix hidden under "Changed". A line you cannot explain from a commit
should not be there.

Prompt 2 applies the entry and the version and shows `git diff`. Prompt
3 commits and tags. They are separate prompts on purpose: you read the
diff between them.

::: try-this
Run prompt 1 in the practice repository. Before you read Claude's
answer, write down your own version number and which commits you would
leave out. Then compare.
:::

## Tags

A tag is a name for a commit. Git has two kinds:

- **Lightweight**: only the name. `git tag v1.0.0`.
- **Annotated**: a Git object with the tagger, the date and a message.
  `git tag -a v1.0.0 -m "Snipbox 1.0.0"`.

Use annotated tags for releases. `git describe` uses only annotated tags
by default, and many tools do the same. In the practice repository:

```bash
git show v1.0.0 --no-patch
```

Output:

    tag v1.0.0
    Tagger: Ana <ana@example.com>
    Date:   Wed Dec 16 09:00:00 2026 +0000

    Snipbox 1.0.0

    commit 0af82243dd8bd4fcb723771ec5570fd7afa27039
    Author: Ana <ana@example.com>
    Date:   Wed Dec 16 09:00:00 2026 +0000

        Release 1.0.0

And `git describe --tags` describes `HEAD` relative to the last tag:

    v1.0.0-5-gbdab3d2

Five commits after `v1.0.0`, at commit `bdab3d2`. That string is useful
as a version for a development build.

Go reads tags too. A binary built on a tagged, clean commit shows the tag
as its module version in `go version -m`, as seen in
[Chapter 30](30-building-and-deploying.html):

    	mod	example.com/snipbox	v1.0.0

Tags are not pushed with `git push`. Push one explicitly when the
release is ready:

```bash
git push origin v1.0.0
```

Do not move or delete a tag that you have pushed. Someone may already
have built from it. If a release is wrong, release the next version.

## Building the release binaries

`exercises/31/build-release.sh` builds Snipbox for four systems and
writes a checksum file. It refuses to run on a working tree with
uncommitted changes, when the tag on `HEAD` does not match `VERSION`, or
when the output folder is inside the repository and not ignored by
`.gitignore` (the solution of this chapter's Challenge shows why).
Copy it into the Snipbox repository and run it on the tagged commit:

```bash
./build-release.sh dist
```

Output:

    built dist/snipbox-1.0.0-linux-amd64
    built dist/snipbox-1.0.0-linux-arm64
    built dist/snipbox-1.0.0-darwin-arm64
    built dist/snipbox-1.0.0-windows-amd64.exe
    wrote dist/SHA256SUMS

The two checks in the script, with a changed file and without a tag:

    build-release.sh: the working tree has changes; commit or stash them
    build-release.sh: HEAD is tagged '', VERSION says 1.0.0

Whoever downloads a binary checks it against `SHA256SUMS`:

```bash
cd dist && sha256sum -c SHA256SUMS
```

Output:

    snipbox-1.0.0-darwin-arm64: OK
    snipbox-1.0.0-linux-amd64: OK
    snipbox-1.0.0-linux-arm64: OK
    snipbox-1.0.0-windows-amd64.exe: OK

### Reproducible builds

A build is reproducible if the same source gives the same bytes. Then
anyone can rebuild a release and confirm that the published binary came
from the tagged source. Go is close to this by default. Two things in the
script make it work:

- `-trimpath` removes the paths of your machine (`/home/ana/...`) from
  the binary.
- The build stamps only the commit, its time and the `modified` flag,
  and those are the same for the same clean commit.

Building twice into two folders gave the same checksums:

    652d428a4d881fc6a2e9bb09458abaf8134b90e72152b0e792d755ee12d65b8e  snipbox-1.0.0-darwin-arm64
    0e950262410f4afe3e685cfe0e969d8ae5f184ecd3dfa6679170e5a18f4b271e  snipbox-1.0.0-linux-amd64
    03ea9838e66b4dd1d5efe219008f26b264d20dd0c088ec2666b4e79e2683eb99  snipbox-1.0.0-linux-arm64
    5b3d3a9e38ed793cf0fa16082949196e190df345e3d7034d6ce4e1a750285f2f  snipbox-1.0.0-windows-amd64.exe

`diff` on the two `SHA256SUMS` files printed nothing. A different Go
version gives different bytes, so record the Go version in the release
notes.

## Publishing on GitHub

A GitHub release is a page attached to a tag, with notes and files.
With the GitHub CLI:

```bash
gh release create v1.0.0 dist/* --title "Snipbox 1.0.0" --notes-file notes.md
```

`notes.md` is the changelog entry for this version. `gh` uploads the
binaries and `SHA256SUMS` and creates the release page. The tag must be
pushed first, or `gh` creates it on the remote's default branch, which
may not be the commit you built.

::: note
`gh release create` was not run for this book. Check
`gh release create --help` for the options of your version.
:::

The order of a release, then:

1. All changes merged to `main`; CI passes ([Chapter 32](32-claude-on-github.html)).
2. Changelog entry and `VERSION` updated in one commit.
3. Annotated tag on that commit.
4. Binaries built from the tag, checksums written.
5. Tag pushed, GitHub release created.
6. The deployed server updated ([Chapter 30](30-building-and-deploying.html)).

Claude can do steps 2 to 4 in a session. Steps 5 and 6 publish
something; do them yourself, or ask Claude for them explicitly, one at a
time. [Chapter 33](33-extending-claude-code.html) turns the checks
before step 3 into a skill, `/release-check`.

## Homework

Homework files are in `exercises/31/homework/`.

::: homework
### Problem 1 — The 1.1.0 entry

Build the practice repository with
`exercises/31/make-practice-repo.sh`. Without Claude, decide the next
version number and write its changelog entry. Then use prompts 1 and 2
from `exercises/31/prompts.txt` and compare.

### Problem 2 — Which version

`exercises/31/homework/02-which-version.txt` lists seven changes to
Snipbox 1.4.2. Give the next version for each, with a reason.

### Problem 3 — Tag and describe

In the practice repository, after Problem 1: commit `VERSION` and
`changelog.md`, create an annotated tag for the new version, and run
`git describe --tags`. What does it print, and why is there no `-N-g...`
part? Then make one more commit and run it again.

### Challenge — Check a release from outside

Clone your Snipbox repository into a new folder, check out the tag, run
`build-release.sh`, and compare the `SHA256SUMS` with the one from your
own release build. If they differ, find out why. (Hint: `go version`.)
:::

Stuck or finished? Open the
[homework solutions page](31-versions-and-releases-solutions.html).
