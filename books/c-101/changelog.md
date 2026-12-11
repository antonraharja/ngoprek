# Changelog

All notable changes to this project are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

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
