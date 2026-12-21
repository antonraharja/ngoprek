# C++ 101

This book teaches C++ to teenagers and first-year college students. It
assumes no programming experience, and it moves quickly: the chapters
are short, each one introduces one idea, and almost every idea comes
with a program you can run.

C++ is a compiled language: a program called a compiler translates your
source code into a native program that runs directly on the processor.
It is used for games and game engines, browsers, databases, operating
system components, robotics and scientific software. It is also a common
first language in computer science courses.

The language has existed since the 1980s and has changed a lot. This
book teaches **modern C++**, using the **C++20** standard. From the
start of each topic you use the ready-made tools that C++ comes with,
such as its types for text and for lists of values, which look after
their own memory. Older techniques, which leave that work to the
programmer, are mentioned only so you can recognise them in older code.

By the end you can write a small command-line tool in C++: split into
several files, reading and saving data, handling bad input, built with
CMake and covered by tests.

## How the book is organised

There are seven parts. Each part ends with a project that only uses
what has been taught up to that point.

- **Part 1. Getting started.** What a program is, installing the
  tools, the first program, and reading compiler errors.
- **Part 2. Values and text.** Variables, types, numbers, strings,
  reading input and formatting output.
- **Part 3. Decisions and loops.** `if`, `switch`, `while`, `for`, and
  the loop patterns that appear in most programs.
- **Part 4. Functions and collections.** Functions, references,
  `std::vector`, maps and sets, lambdas and the standard algorithms.
- **Part 5. Your own types.** Structs, classes, operators, and
  splitting a program into files.
- **Part 6. Memory.** Pointers, lifetimes, smart pointers, moving, and
  finding memory bugs.
- **Part 7. Larger programs.** Inheritance, templates, error handling,
  files, CMake and testing, and the final project.

## How each chapter is laid out

- Short explanations with example programs. The programs are in the
  `exercises/` folder, so you can compile and change them.
- **Try this** boxes: small changes to make right away.
- **Homework**: three problems and one **Challenge**.
- A solutions page that explains the reasoning before the code.

Do the homework. Reading code and writing code are different skills, and
only the second one lets you build things.

## How to use this book

- **Read the chapters in order.** Each chapter uses what the earlier
  ones taught, and the projects assume all of it.
- **Run every example.** Each one is a file in `exercises/`, and the
  first lines of the file give the command that compiles and runs it.
  Compare what you see with the output printed in the chapter.
- **Change the examples.** A Try this box gives you a change to make.
  Predict what will happen before you compile, then check. A wrong
  prediction shows you what to read again. Try this boxes have no answer
  page: the output of the changed program is the answer. The paper ones
  in Chapter 1 are answered at the end of its solutions page.
- **Type C++ code yourself instead of copying it.** Typing makes you
  notice every semicolon and brace, and those are where most early
  mistakes are. Terminal commands are the exception: copy and paste
  them, as Chapter 2 shows.
- **Try the homework before the solutions.** From Chapter 3 on, each
  problem has a starter file in the chapter's `homework/` folder. When
  you are stuck, read only the "How to think about it" part of the
  solution and try again before looking at the code.
- **Do the project at the end of each part.** It is the check that you
  can combine the part's ideas without a chapter telling you which one
  to use.

Chapter 2 sets up the tools and downloads the example files. After that,
every chapter is done in the same folder, `~/Workspace/cpp`, in a terminal.

## What you need

- A computer running Linux, or Windows 10 or 11. On Windows the book
  uses WSL2, which runs Linux inside Windows.
- An internet connection to install the tools.
- g++ 13 or later. [Chapter 2](02-setup.html) installs it.

If you have programmed in another language before, skip Chapter 1 and
start with [Chapter 2](02-setup.html).
