# 31. Versions and releases — Homework solutions

The solution files are in `exercises/31/homework/solutions/`.

## Problem 1 — The 1.1.0 entry

**Problem.** Choose the version after 1.0.0 and write its changelog
entry from five commits.

**How to think about it.** Go through the commits one by one and ask two
questions: does someone who runs Snipbox notice it, and does it break
anything for them?

| Commit | Noticed? | Breaks anything? | Section |
|---|---|---|---|
| `d7dccd4` Add -trusted-proxy flag | Yes, a new flag | No: without the flag nothing changes | Added, and Fixed for the known issue |
| `29cde75` Fix footer overlapping the pager | Yes | No | Fixed |
| `48062ab` Fix typo in a comment | No | No | Left out |
| `369d709` Show the number of search results | Yes | No | Added |
| `bdab3d2` Update modernc.org/sqlite | Maybe | Should not | Changed, unless the reason is a vulnerability |

The highest change is a new feature that breaks nothing: **1.1.0**.

**Worked solution.** `exercises/31/homework/solutions/changelog-1.1.0.md`:

```text
## [1.1.0] - 2026-12-19

### Added

- `-trusted-proxy`: a comma-separated list of networks whose
  `X-Forwarded-For` header is used for the client address. Empty by
  default: no proxy is trusted.
- The number of search results is shown above the list.

### Fixed

- Behind a reverse proxy, the login limit and the security logs now use
  the client's address instead of the proxy's, when `-trusted-proxy` is
  set. This was a known issue in 1.0.0.
- The footer no longer overlaps the page links on small screens.

### Changed

- Updated `modernc.org/sqlite` to v1.64.1.
```

The trusted-proxy commit appears twice, on purpose: the flag is new
(Added), and it closes the known issue of 1.0.0 (Fixed). Someone who
read "Known issues" in 1.0.0 looks for it under Fixed.

The dependency update is under Changed because the commit does not say
why it was made. If it fixed a vulnerability in code Snipbox uses, it
belongs under Security, and that is a reason to release soon. Find out
before you write the line: ask the person who made the commit, or read
the dependency's release notes. Do not let Claude guess the reason.

**Common mistakes.**

- Choosing 2.0.0 because the client address "changes". It changes only
  for those who set the new flag.
- Listing the typo fix. It is real work, but not for this reader.
- Accepting Claude's entry without checking each line against a commit.

## Problem 2 — Which version

The answers are in `exercises/31/homework/solutions/02-which-version.txt`.
The two that need thought:

- **c) Renaming `-db`** is 2.0.0. The code change is tiny, but every
  existing deployment fails at the next restart. Flags are part of an
  app's interface.
- **e) A one-way database change.** Updating works, but going back does
  not: the old binary cannot open the new database. Many projects call
  that a major release. Whatever number you choose, the changelog must
  say it, and tell people to take a backup before updating.

Release g) together as 1.5.0: the highest kind of change decides.

## Problem 3 — Tag and describe

After the release commit and `git tag -a v1.1.0 -m "Snipbox 1.1.0"`:

```bash
git describe --tags
```

Output:

    v1.1.0

There is no `-N-g...` part because `HEAD` *is* the tagged commit: zero
commits since the tag. After one more commit:

    v1.1.0-1-g8e048bb

One commit after `v1.1.0`, at a commit whose hash starts with `8e048bb`.
Your hash differs, because your changelog text differs from this one,
and the hash covers the content.

## Challenge — Check a release from outside

**Worked solution.** Clone the repository into a new folder, check out
the tag, and build into a folder outside the clone:

```bash
git clone <your repository> check && cd check
git checkout v1.0.0
<path to>/build-release.sh ../check-out
diff ../check-out/SHA256SUMS <your release folder>/SHA256SUMS
```

`diff` printed nothing: the release is reproducible from its tag.

**What went wrong the first time.** The first version of
`build-release.sh` did not have the `.gitignore` check. Run with
`dist-check` as the output folder inside the clone, `diff` printed:

    1c1
    < 516a81b92a9b6c7310721c50c39f016072b92b40359dd9a99fa04d76ab00984b  snipbox-1.0.0-darwin-arm64
    ---
    > 652d428a4d881fc6a2e9bb09458abaf8134b90e72152b0e792d755ee12d65b8e  snipbox-1.0.0-darwin-arm64
    3,4c3,4
    < d046a7268d558b455cb11a8b4b083d28f828667439548a763e15c87f16226c46  snipbox-1.0.0-linux-arm64
    < 4c9997596a18428f83e6eb420e7f0f4197f25ea6f113131c7c77b4a684e42ee0  snipbox-1.0.0-windows-amd64.exe
    ---
    > 03ea9838e66b4dd1d5efe219008f26b264d20dd0c088ec2666b4e79e2683eb99  snipbox-1.0.0-linux-arm64
    > 5b3d3a9e38ed793cf0fa16082949196e190df345e3d7034d6ce4e1a750285f2f  snipbox-1.0.0-windows-amd64.exe

Three of four differed; `linux-amd64`, the first one built, matched.
`go version -m` on the two `linux-arm64` binaries showed the difference:

    < 	mod	example.com/snipbox	v1.0.0+dirty
    ---
    > 	mod	example.com/snipbox	v1.0.0
    ...
    < 	build	vcs.modified=true
    ---
    > 	build	vcs.modified=false

`dist-check/` was not in `.gitignore`. After the first binary was
written into it, Git saw an untracked file, so Go stamped every later
binary as built from a modified tree. The release folder `dist/` was
ignored, so the original release was clean. The script now stops when
the output folder is inside the repository and not ignored:

    build-release.sh: dist-check is inside the repository and not ignored; add it to .gitignore

This is the kind of problem a reproducibility check exists to find: the
binaries ran and printed the right version, and only the bytes showed
that they were not what the tag said.

**Other causes of different sums.** Compare `go version -m` of the two
binaries. A different Go patch version (for example `go1.26.8` against
`go1.26.12`) gives different bytes; write the Go version into the release
notes, so a check like this can use the same one. A build without
`-trimpath` embeds the path of the folder it was built in.
