# Go 101

This book teaches Go, also known as Golang, as a first programming language
for beginner readers. Go is small and has few rules to learn, and its compiler
(the tool that turns your code into a program the computer can run) points out
many mistakes before the program runs. The lessons build from nothing, so there
is no assumed background. By the end, you can write small, useful programs of
your own: tools you run by typing a command that work with files, programs that
do several things at the same time, and small web apps and services that other
programs can talk to, tested and built into a program you can give to someone
else. Everything uses only what comes with Go itself, with nothing extra to
install.

## How the book is organised

The book is split into ten parts. Each part ends with a small
project that only uses the things taught up to that point, so the
reader is never asked to use a feature they have not seen yet.

- **Part 1.** Before you write code: what programming actually is,
  how to plan a program on paper with flowcharts, the three patterns
  every program is made of. No computer needed. **Skip this part if
  you have written code before.**
- **Part 2.** Getting started: installing Go, running your first
  program, fixing your first error.
- **Part 3.** The basics: variables, strings, numbers, getting input
  from the keyboard.
- **Part 4.** Making decisions and repeating: `if`, `switch`, `for`, the
  first real game.
- **Part 5.** Data and reusable code: functions, errors, slices, maps,
  splitting code into packages.
- **Part 6.** Structs and interfaces: methods, pointers, composition, and
  designing your own types.
- **Part 7.** Command-line tools: files, `defer`, command-line arguments
  and flags, errors in depth, testing with `go test`, time and dates, and a
  to-do tool.
- **Part 8.** Doing things at the same time: goroutines, channels, sharing
  data safely, timeouts and `context`, and a duplicate file finder.
- **Part 9.** The web: servers, routes, forms, HTML templates, saving data,
  and two small web projects.
- **Part 10.** Real apps: building and calling JSON APIs, logging,
  configuration, shipping a program as a single file (`.exe` on Windows),
  structuring a larger
  program, and a final project that puts it all together.

## How each chapter is laid out

Each chapter has the same shape:

- A short explanation of one idea.
- Worked code examples that can be opened from the `exercises/` folder
  and run on the reader's computer.
- A few **Try this** prompts inside the chapter. These are one line
  changes meant to be answered immediately.
- A **Homework** section at the end with three to five problems and
  one optional **Challenge**.
- A separate homework solutions page (linked at the end of the homework
  section) that explains how to think about each problem, then shows a
  worked solution and common mistakes.

## What you need

- For Part 1: just a sheet of paper and a pencil.
- For Parts 2 onwards: a computer running Windows 11 or Ubuntu, an
  internet connection long enough to install Go and a text editor,
  and a keyboard.

The next chapter starts Part 1 by asking what a program actually
is. If you have written code before and want to skip ahead, the
[Setup chapter](06-setup.html) installs Go and your editor.
