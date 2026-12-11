# C 101

This book teaches C as a first programming language for beginner
readers. C is a small language: it has few keywords and a short
standard library. A compiler translates C source code into a native
program that runs directly on the computer, with nothing else needed
to run it. C is used to write operating systems, the software inside
embedded devices, and many of the tools and libraries other languages
are built on. The lessons build from nothing, so there is no assumed
background. By the end, you can write small command-line tools of your
own: programs that read and write files, take command-line arguments,
manage their own memory, handle errors, and are tested and built with
`make`. The book uses the C17 standard and the GCC compiler, and
everything uses only the C standard library.

C checks less than many newer languages. The compiler accepts some
mistakes that only show up when the program runs. For that reason,
every program in this book is compiled with warnings turned on from
the first chapter that uses code, and Part 6 has a chapter on finding
memory bugs.

## How the book is organised

The book is split into eight parts. Each part ends with a small
project that only uses the things taught up to that point, so the
reader is never asked to use a feature they have not seen yet.

- **Part 1.** Before you write code: what programming actually is,
  how to plan a program on paper with flowcharts, the three patterns
  every program is made of, tracing a program by hand, naming and
  breaking a problem into steps. No computer needed. **Skip this part
  if you have written code before.**
- **Part 2.** Getting started: installing GCC in WSL2 Ubuntu, compiling
  and running your first program, comments, printing with `printf`,
  reading compiler errors and warnings.
- **Part 3.** The basics: variables and types, numbers and math,
  characters and strings, working with text, getting input from the
  keyboard.
- **Part 4.** Making decisions and repeating: `if`, `else`, `switch`,
  boolean logic, the `for`, `while` and `do ... while` loops, nested
  loops, common loop patterns, and the first real games.
- **Part 5.** Functions and arrays: writing functions, arrays and
  working with them, scope and lifetime of variables, splitting a
  program into header files and several source files.
- **Part 6.** Pointers and memory: pointers, pointers and arrays,
  strings and pointers, dynamic memory with `malloc` and `free`, and
  finding memory bugs.
- **Part 7.** Structs: structs, structs and pointers, `enum`,
  `typedef` and `union`, linked lists, and designing a small module.
- **Part 8.** Command-line tools: files, command-line arguments,
  handling errors, testing C code, building with `make`, and a final
  project, a to-do tool that keeps its list in a file.

## How each chapter is laid out

Each chapter has the same shape:

- A short explanation of one idea.
- Worked code examples that can be opened from the `exercises/` folder,
  compiled, and run on the reader's computer.
- A few **Try this** prompts inside the chapter. These are one line
  changes meant to be answered immediately.
- A **Homework** section at the end with three to five problems and
  one optional **Challenge**.
- A separate homework solutions page (linked at the end of the homework
  section) that explains how to think about each problem, then shows a
  worked solution and common mistakes.

## What you need

- For Part 1: just a sheet of paper and a pencil.
- For Parts 2 onwards: a computer running Windows 10 or 11, an
  internet connection long enough to install WSL2 with Ubuntu, GCC and a
  text editor, and a keyboard.

The next chapter starts Part 1 by asking what a program actually
is. If you have written code before and want to skip ahead, the
[Setup chapter](06-setup.html) installs GCC and your editor.
