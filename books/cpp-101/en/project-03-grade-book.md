# Part 4 mini-project: Grade Book

Build a small program with commands that keeps the scores of students
and shows statistics. It uses functions, references, maps, vectors and
algorithms.

## What to build

    Commands: add NAME SCORE, list, top, quit
    > add Keiko 88
    > add Keiko 94
    > add Arif 79.5
    > add Budi 91
    > add Budi 120
    A score goes from 0 to 100.
    > add Arif ninety
    Usage: add NAME SCORE
    > list
    Name         Scores  Average   Best
    Arif              1     79.5   79.5
    Budi              1     91.0   91.0
    Keiko             2     91.0   94.0
    > top
    1. Budi (91.0)
    2. Keiko (91.0)
    3. Arif (79.5)
    > quit

Requirements:

- `add NAME SCORE` stores a score. A student can have many.
- `list` shows each student with the number of scores, the average and
  the best score, in aligned columns.
- `top` shows the three best averages.
- Invalid scores and unknown commands give a message. The program goes
  on.
- `main` only reads the command and calls a function for it.

## Files

`projects/03-grade-book/` has `starter.cpp`, with the command loop, and
`finished.cpp`.

    $ g++ -std=c++20 -Wall -Wextra -pedantic -o grade-book projects/03-grade-book/starter.cpp
    $ ./grade-book

## Design

The central decision is how to store the data. A student has a name and
a list of scores, and you look students up by name:

```cpp
using GradeBook = std::map<std::string, std::vector<double>>;
```

`using` gives a long type a short name.

Then write one function for each command:

| Function | Parameter | Why |
|---|---|---|
| `add_score` | `GradeBook&` | it changes the book |
| `list_students` | `const GradeBook&` | it only reads |
| `print_top` | `const GradeBook&` | it only reads |

## Hints

- `book[name].push_back(score)` creates the student if needed.
- Write `average` first. `list` and `top` both use it.
- For `top`, build a vector of name and average, then sort it as in the
  challenge of Chapter 16.
- After a failed read, clear `std::cin` and skip the line, as in Chapter
  10. `finished.cpp` has a small function for it, `skip_line`.

## Ideas to extend it

- A command `remove NAME`.
- A command `show NAME` that lists all scores of one student.
- A bar of `#` characters next to each average.

Names are single words here, and everything is lost when the program
ends. Saving to a file comes in Part 7.

Next is [Chapter 17, Structs and enums](17-structs-and-enums.html).
