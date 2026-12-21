# Changelog

All notable changes to this project are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.0.1] - 2026-12-21

### Changed

- Terminal examples are split into copyable blocks: commands in `bash`
  blocks without the `$ ` prompt, so they can be pasted and run as they
  are, and what they print in a separate block under "Output:".
- Sessions with a running program show the typed lines, including
  answers to the program's questions, in one block under "Input:", and
  the screen under "Output:".
- Chapter 06 explains the Output: and Input: labels instead of the `$`
  prompt.

## [1.0.0] - 2026-12-11

### Added

- Chapters 01 to 40 in eight parts, homework solutions, seven numbered
  projects and two extra mini-projects, in English and Indonesian.
- Exercises and project code in C17, using the C standard library only.
  Every program compiles with `gcc -std=c17 -Wall -Wextra -pedantic`, except
  the files that show a compiler error or warning on purpose.
- Setup for WSL2 with Ubuntu on Windows 10 and 11 (GCC and make from
  `build-essential`); memory bugs are found with AddressSanitizer.
- Makefiles and tests for the Chapter 40 examples and the To-do Tool final
  project.
