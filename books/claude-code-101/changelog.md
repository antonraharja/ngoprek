# Changelog

All notable changes to this project are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

## [1.2.1] - 2026-12-21

### Changed

- Terminal examples are split into copyable blocks: commands in `bash`
  blocks without the `$ ` prompt, so they can be pasted and run as they
  are, and what they print in a separate block under "Output:".

## [1.2.0] - 2026-12-20

### Added

- Continuation page 13b Several terminals, one repository, in English and
  Indonesian, with practice files, homework and solutions: what terminals in
  one folder share, one tab per worktree, finding sessions again, tmux,
  background sessions. Chapters 07b, 13 and 13a link to it.
- Part 2, in both languages, with homework and solutions: 06a Reading history
  and staging in parts, 07a Undoing changes, 07b Worktrees, 08a Working with
  remotes, 09a A pull request in review. Practice scripts for 06a, 08a and 09a.

### Changed

- Chapter 07 covers branches only: undo moved to 07a, worktrees to 07b. New
  sections on managing branches, switching with uncommitted changes and
  detached HEAD. The file name is unchanged.
- Indonesian homework sections are headed "PR (pekerjaan rumah)".

### Fixed

- Chapters 07b and 13a: `.worktreeinclude` copies only files that `.gitignore`
  also excludes.

## [1.1.0] - 2026-12-16

### Added

- Continuation pages, in English and Indonesian, with practice files, homework
  and solutions: 10a Prompt patterns, 11a A plan, line by line, 12a Growing a
  CLAUDE.md, 13a Working in parallel, 14a A permission setup, 33a Hooks in
  detail.
- Chapters 10 to 14 and 33 link to their continuation page under "More on this
  chapter".

## [1.0.0] - 2026-12-16

### Added

- First release, in English and Indonesian: 33 chapters in seven parts (getting
  ready, Git and GitHub, talking to Claude, building the app, improving it,
  stability and security, shipping), with homework, solutions pages and one
  project per part.
- Snipbox, a Go web app with SQLite, in five versions: v1, v2, the weekend
  version with planted problems and its answer key (`findings.md`), v3 and
  1.0.0. Snipbox 1.0.0 is published at https://github.com/antonraharja/snipbox.
