# Changelog

All notable changes to this project are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.1.2] - 2026-12-21

### Fixed

- Chapter 02: the `ls` output after the first compile lists `hello`.
- Chapter 05: `constexpr` is for numbers, `char` and `bool`; a fixed
  text is a `const std::string`, because `constexpr std::string` does
  not compile.
- Chapter 12 solutions: the move count for 64 Hanoi disks does not fit
  in a `long long`; the text gives the range of `int` and `long long`.
- Chapter 20 and its solutions: a source file that includes its own
  header catches a different return type, not different parameter
  types, which become an overload and fail at link time.
- Chapter 28 solutions: `mkdir -p wrong-notes` before `cd wrong-notes`.
- Chapter 29: the tested and test-first walk-throughs change to the
  example folder, back up `score.cpp`, copy the stub over it, configure
  and build before `ctest`, and restore the finished version.
- Grade Book project: the input of the missing-score session has the
  second `list` that the output shows.
- Expense Tracker project: the finished version is configured and built
  before it is run.

### Changed

- Chapter 23 names the three ideas needed later and marks the section
  on `std::move` with `const` and the paragraph on copy elision as
  detail that can be skipped on a first reading.

## [1.1.1] - 2026-12-21

### Changed

- Terminal examples are split into copyable blocks: commands in `bash`
  blocks without the `$ ` prompt, so they can be pasted and run as they
  are, and what they print in a separate block under "Output:".
- gdb commands are shown without the `(gdb)` prompt, one block per
  command under "Input:". Sessions with a running program show the typed
  lines under "Input:" and the screen under "Output:".
- Chapter 24 shows the compile and `gdb -q` commands that start both gdb
  examples.
- Chapter 02 explains the Output: and Input: labels instead of the `$`
  prompt.

## [1.1.0] - 2026-12-21

### Changed

- Chapters 01 to 29 expanded in English and Indonesian, to about three
  times their length: why each rule exists, more short examples with
  their real output, common mistakes with the real compiler messages,
  step-by-step traces, and more try-this boxes.
- Homework solution pages explain the reasoning for each problem and show
  wrong attempts with their output or compiler messages.
- Project pages describe building each project in stages, with what to
  test at each stage.
- Every terminal session, program output and compiler message in the
  text comes from a real run. Sessions in Chapters 20 and 29 and the
  Expense Tracker page that were typed by hand are now real runs.

### Added

- 274 new example files in `exercises/`, including programs that
  show a compiler error, a warning, a linker error or undefined behaviour
  on purpose.

### Fixed

- Chapter 25 solutions: Copycat wins every round against a player who
  always plays rock, from the first round on.
- Chapter 27: the reason `(created)` is printed only once. The constructor
  throws, so the rest of the function never runs. Stack unwinding has its
  own example.
- Chapter 24 homework 1: AddressSanitizer did not report the bad read on
  g++ 13, because it happened inside the precompiled library. The
  exercise now reads past the end of a vector of `int`.
- Grade Book project: students with the same average keep their
  alphabetical order (`std::ranges::stable_sort`).
- Chapter 09 and 28 excerpts showed the wrong lines of the example files.

## [1.0.0] - 2026-12-20

### Added

- Chapters 01 to 29 in seven parts, homework solutions and seven projects,
  in English and Indonesian.
- Exercises and project code in C++20, using the standard library only.
  Every program compiles with `g++ -std=c++20 -Wall -Wextra -pedantic`,
  except the files that show a compiler error or warning on purpose.
- Setup for Linux and for WSL2 with Ubuntu on Windows 10 and 11 (g++ 13 or
  later, gdb, CMake).
- CMake builds and tests for the Chapter 29 examples and the Expense Tracker
  final project.
