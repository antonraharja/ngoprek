# Changelog

All notable changes to this project are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.1.7] - 2026-12-21

### Fixed

- Wrong claims: `std::ranges::max` returns a copy (Chapter 17
  solutions), the note that gives the `std::clamp` reason (Chapter 18
  solutions), what is left in the input buffer (Chapter 8), when a tab
  fails to line up (Chapter 3).
- Chapter 21 quotes Chapter 9 with `at_sign`.
- Indonesian Chapter 5: the sentence on what a string variable keeps.
- Indonesian Chapter 18: "dihancurkan" for a destroyed object.

### Added

- Chapter 9: a reading guide, with the string-literal warning, the
  integer-as-condition paragraph and "A variable inside a case" marked as
  detail.
- Explanations at first use: `std::string("app")`, the prompt-and-read
  loop condition (Grade Book project), `if` with a declared `optional`
  (Chapter 27), the `time_point` type for the Timer challenge,
  `std::streamsize`, `std::string line(10, '-')`, bytes in the Banner
  project, `initializer` in a compiler message.
- Worked examples in Chapters 9, 10 and 17 to 20 name their exercise
  file; snippets show the lines their output depends on.
- Chapter 2: the downloads folder under another system language, and
  which Windows versions use Windows Terminal by default.

### Changed

- Missing `#include` lines in homework starters (Chapters 8, 12, 13, 16,
  17, 18, 22, 26).
- `Dice` is `Die` in `exercises/18/03-dice.cpp`; the chapter shows its
  `main` and output.
- Chapter 3 receipt solution lines up the prices with two tabs.
- Chapter 24 remove-even homework: no `std::ptrdiff_t` cast.
- Chapter 7: the `const char*` type paragraph is marked as detail.
- Indonesian wording and terms: "acak", "angka penting", "paling
  banyak", "masa hidup", numbers written without thousands dots, one form
  of "copy" per chapter.

## [1.1.6] - 2026-12-21

### Fixed

- Chapter 29: `touch greeting.cpp` before `cmake --build build --verbose`,
  so the verbose build prints the compiler lines shown.
- Wrong claims: the `int` temperature (Fahrenheit 87.0) in Chapter 8
  solutions, the `X` input of the tic-tac-toe check in Chapter 9
  solutions, six halvings in the Number Guess project, `with_bonus` in
  Chapter 13, the lifetime of a `for` header variable in Chapter 21,
  `std::expected` needing C++23 in Chapter 27.
- Crash outputs in Chapter 13 and 14 solutions show the line printed
  before the assertion.
- Chapter 17 solutions: the missing-semicolon error points at the `}`
  line; the card deck check also looks at the first and last card.
- Chapter 22: the Try this checks both pointers. Chapter 25: the `Square`
  snippet shows the `Shape` it overrides.
- Expense Tracker: `is_date` rejects a negative year, with a test.
- Compiler messages cut short are shown in full or marked as shortened;
  `-o` names match the file headers.

### Added

- Explanations at first use: `cp`, `grep`, a bit, `if` with a variable
  declaration, `2>&1` and `grep -E`, `make_unique` on a struct without a
  constructor, nested `std::array`, `add_compile_options`.
- Chapter 2: pasting in the Windows 10 console, `wsl --set-default` for
  Ubuntu 24.04, the Ubuntu 22.04 steps inside their list item.
- Chapter 20: a reading guide.
- Worked examples in Chapters 9 to 11 name their exercise file.

### Changed

- Missing `#include` lines in homework starters and examples
  (`<format>`, `<ranges>`, `<functional>`).
- `at` is `at_sign` in Chapters 7 and 9.
- Chapters 26 and 29 solutions: `cd` steps in place of a subshell.
- Indonesian wording and terms across the book.

## [1.1.5] - 2026-12-21

### Changed

- The working folder is `~/Workspace/cpp` instead of `~/cpp-work`, in
  the text, the commands, the prompts and the captured output. On
  Windows it stays inside Ubuntu (`\\wsl$\Ubuntu\home\<name>\Workspace\cpp`),
  because the book compiles and runs everything there.

## [1.1.4] - 2026-12-21

### Added

- `exercises/10/17-read-inside-loop.cpp`: the wrong read-inside-the-loop
  version, with its real run.
- `exercises/29/homework/solutions/04-to-roman/`: a reference solution
  with tests for the Chapter 29 Challenge.
- Chapter 20: the VS Code play button compiles only the open file, and a
  `.cpp` file must not be included.
- Chapter 25: virtual calls in a constructor or destructor, and `final`.
- Chapter 12: `-Werror`, and how arguments fill parameters.
- Chapter 14: what g++ 13 and g++ 15 do with the counting-down loop.
- Expense Tracker project: `std::ostringstream`, the unnamed namespace,
  explicit template arguments, and today's date with `std::chrono`.

### Changed

- Files that fail to compile or link on purpose say so on their `Run:`
  line instead of giving a command.
- Compiler messages show whole lines; messages cut at the end are marked
  as shortened.
- Run commands in the text match the program names in the file headers.
- Compiler output inside list items is indented, so the lists render
  whole.
- Worked examples name their exercise file.
- Chapter 02: Fedora and Arch commands and the gdb and cmake checks are
  in notes; `mkdir -p`; the `\\wsl$` path names the distribution.
- Programs print `1 item`, `Size in bytes` and `disks: N, moves: M`
  instead of `1 items`, `1 bytes` and `1 moves`.
- `friend_of` is `best_friend` in Chapter 22, `Copycat` is `BeatLast` in
  the Chapter 25 solutions, and the Expense Tracker uses `parse_position`
  for the expense number.
- `08-repeat.cpp` uses `argv[0]` in its messages; the template examples
  in Chapter 26 loop with `const T&`; Chapter 16 solutions use
  `std::ranges::greater()`.

### Fixed

- Chapter 21 solutions: the g++ 13 result of the dangling copy changes
  between runs.
- Chapter 22 solutions: the `__unique_ptr_t` wording is the same in
  g++ 13 and 15.
- Chapter 10: the read-inside-the-loop explanation; Collatz can overflow
  `int`.
- Chapter 11 solutions: the sample percentage is 9%.
- Chapter 19 solutions: the size of `long long`, and `std::gcd` is never
  negative.
- Chapter 29 solutions: the description of 14 (XIV).
- Text Adventure: a newline after Ctrl + D at the prompt.
- Build warnings for the `exercises/NN/` text in Chapter 02.

## [1.1.3] - 2026-12-21

### Added

- Chapter 02: what a terminal and the prompt are before the first
  command; g++ 13 on Ubuntu 22.04 from the toolchain PPA; the VS Code
  setting for C++20; quoting the WSL zip path; answering `N` when
  unzipping a newer zip over homework; curly quotes and editor marks in
  the troubleshooting table.
- Chapter 03: creating and compiling your own file.
- Chapter 04: curly quotes (`exercises/04/08-curly-quotes.cpp`) and the
  difference between compiler and linker errors.
- Chapter 06: dividing by zero (`exercises/06/15-divide-by-zero.cpp`).
- Chapter 13: a `string_view` of a temporary string
  (`exercises/13/12-dangling-view.cpp`).
- Chapter 24: the gdb debuginfod question and the `~/.gdbinit` line that
  turns it off.
- Chapter 28: `std::istringstream`, and files with Windows line endings.
- Expense Tracker project: static member functions and a
  `year_month_day` example.
- Chapter 01 solutions: answers to the Try this boxes.

### Changed

- Chapters 03, 05, 06, 07, 16, 25, 26 and 27 have a reading guide and
  mark detail that can be skipped on a first reading.
- Interactive runs in Chapters 08 to 16, 27, their solutions and the
  Trip Planner and Number Guess projects use Input: and Output: blocks.
- Snippets show the values and calls that the printed output depends on.
- Features are explained where they are first used: `==` in Chapter 06,
  the position type in Chapter 07, `<random>` in Chapter 11, the first
  class in Chapter 18 and operators in Chapter 19, `&Player::score` in
  Chapter 17, `from_chars` in Chapter 27, `auto` parameters and
  `-> concept` requirements in Chapter 26.
- The random device is named `device` instead of `seed`.
- Money that must add up exactly is kept in cents: Chapter 08 receipt
  homework and solution (`exercises/08/13-receipt-no-zero.cpp` shows a
  wrong attempt). The Trip Planner explains why its estimate is a
  `double`.
- The CSV homework solution in Chapter 28 takes the file as an argument.
- `exercises/23/04-cout-guard.cpp`: `Decimals` is now `Precision`, and
  the text explains significant digits.
- `exercises/16/11-lambda-basics.cpp` takes `std::string_view`.

### Fixed

- Number Guess: answering `yes` at "Again?" no longer feeds `es` into the
  next game; end of input there exits like the guess loop.
- Chapter 11: the triangle does about half the work of a square grid.
- Chapter 09 and the Trip Planner: integer division by zero is undefined
  behaviour.
- Chapter 07: `substr` returns a new string; `toupper` on UTF-8 bytes is
  undefined behaviour.
- Chapter 21: `-Wreturn-local-addr` is on without `-Wall`; the
  `reserve` Try this says where the line goes.
- Chapter 23: assigning a temporary is a move; writing a destructor or
  copy function stops the compiler from writing the move functions.
- Chapter 24 solutions: the backwards-loop mistake replaces the `--i`
  example, which worked.
- Chapter 17 solutions: what g++ 15 prints for `std::ranges::max` on a
  struct without `<`, and why `next_day` depends on the enum values.
- Chapter 29 solutions: the failing check lines of the homework file,
  with the configure and build steps.
- Inventory project: references to Chapter 10, and the full contract of
  `remove`.
- Cross-references in Chapters 06 solutions, 07, 14 and 26.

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
