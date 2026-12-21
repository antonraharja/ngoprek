# Part 4 mini-project: Grade Book

Build a small program with commands that keeps the scores of students
and shows statistics. It uses functions, references, maps, vectors and
algorithms.

## What to build

Input:

```text
add Keiko 88
add Keiko 94
add Arif 79.5
add Budi 91
add Budi 120
add Arif ninety
list
top
quit
```

Output:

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

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o grade-book projects/03-grade-book/starter.cpp
./grade-book
```

The starter compiles and runs. It reads commands, but `add` only says
what it would do, and `list` and `top` are not there yet:

Input:

```text
add Keiko 88
list
quit
```

Output:

    Commands: add NAME SCORE, list, top, quit
    > add Keiko 88
    TODO: add 88 for Keiko (0 students)
    > list
    Unknown command: list
    > quit

In the starter, `main` still reads the name and the score of `add`
itself. You can leave that there, or move it into the function for
`add` so that `main` only reads the command. The hints compare the two.

The loop in the starter is
`while (std::cout << "> " && std::cin >> command)`. Its condition prints
the prompt and reads the command, in that order:

- `std::cout << "> "` prints the prompt. Like `std::cin >> number` in
  Chapter 10, it gives back the stream, and a stream in a condition is
  true while it works. Printing to the screen practically never fails,
  so this part is true.
- `std::cin >> command` reads the next word, and is true if that
  worked.
- `&&` evaluates left to right, so the prompt appears before every
  read. When the input ends (Ctrl + D) or the read fails, the condition
  is false and the loop stops.

Without the prompt in the condition, `main` would need
`std::cout << "> ";` once before the loop and again at the end of the
body, and a `continue` added later would skip the second one. The
projects of Parts 5 and 6 use the same loop.

Try `finished.cpp` only after your own version works, or when you are
stuck on one step. Compare the two afterwards: there is more than one
good solution.

## Design

The central decision is how to store the data. A student has a name and
a list of scores, and you look students up by name:

```cpp
using GradeBook = std::map<std::string, std::vector<double>>;
```

This `using` line is a **type alias**: it gives a long type a short
name, and from then on `GradeBook` means
`std::map<std::string, std::vector<double>>`. It has nothing to do with
`using namespace std;` from Chapter 3, which this book avoids.

Why these containers, and not others?

- **A map from the name.** Every command except `quit` starts from a
  name, or from all names in order. A map finds a name quickly and
  keeps the names sorted, so `list` prints them alphabetically without
  extra work.
- **A vector of scores as the value.** A student can have any number of
  scores, and the order they were added in may matter later, for an
  extension such as "show the last three scores". A vector keeps all of
  them, in order, duplicates included. A set would lose a second 88.
- **`double` for the scores.** The example has 79.5, and averages have
  decimals anyway.

What the program does *not* store is just as important. The average
and the best score are not kept anywhere. They are calculated from the
scores each time they are needed. If they were stored, every `add`
would have to update them, and forgetting that once would make them
wrong. A value that can be calculated from others should usually be
calculated.

Then write one function for each command:

| Function | Parameter | Why |
|---|---|---|
| `add_score` | `GradeBook&` | it changes the book |
| `list_students` | `const GradeBook&` | it only reads |
| `print_top` | `const GradeBook&` | it only reads |

The parameter types are the rule from Chapter 13. The `const` on the
two reading functions is a promise that the compiler checks. If
`list_students` used `book[name]` by mistake, which can add an entry,
it would not compile, as `exercises/15/06-const-map.cpp` showed.

`average` gets its own function, because both `list` and `top` need it.
It takes a `const std::vector<double>&` and returns a `double`. It does
not print. That makes it usable in both places, and easy to test on its
own.

## Building it in stages

Do not write the whole program and then compile it. Build one step at
a time, compile after each, and test the step before you start the
next. When something breaks, you then know it is in the last few lines
you wrote.

### Stage 1: store the scores

Fill in `add_score`. One line does it, with the behaviour of `[]` from
Chapter 15. To see that it works before `list` exists, print
`book.size()` and `book[name].size()` at the end of the function for
now. Test:

- the same student twice: the number of students stays the same, the
  number of scores grows
- two different students: the number of students grows

Remove the test output when you go on.

### Stage 2: list

Write `average` first, then `list_students`. Use a range-based `for`
over the map with a structured binding, as in Chapter 15, and
`std::format` with widths for the columns, as in Chapter 8. Choose the
widths so that the header and the rows line up: the header uses the
same widths as the rows. `std::ranges::max` from Chapter 16 gives the
best score.

`std::ranges::max` must not be called on an empty vector. Here that
cannot happen: a student only gets into the map through `add_score`,
which adds a score at the same moment. Write that reasoning down as a
comment in your code. It is the kind of thing that stops being true
after a later change, such as a `remove-score` command.

Test `list` with no students as well. It should print the header and
nothing else:

Input:

```text
list
top
quit
```

Output:

    Commands: add NAME SCORE, list, top, quit
    > list
    Name         Scores  Average   Best
    > top
    > quit

`top` with no students prints nothing at all. That is acceptable, but a
message such as "No students yet." would be friendlier. Decide for your
own version.

### Stage 3: top

`print_top` needs the students ordered by average, and a map is always
ordered by name. So build a vector of pairs, name and average, sort it
with a lambda, and print the first three with `std::views::take`, as in
the Chapter 16 challenge.

Give the function the number of places as a parameter, `count`, instead
of writing 3 inside it. `main` then decides how many to show, and a
`top 5` command later is a small change.

Test with fewer than three students, and with two students who have
the same average. In the example at the top, Budi and Keiko both have
91.0. A plain `sort` may put them in either order. Decide what you
want: `stable_sort` keeps the alphabetical order the entries had when
they came out of the map, and a second comparison, by name, makes the
rule visible in the code. `finished.cpp` uses `stable_sort`.

### Stage 4: wrong input

This stage is where most of the work is. Test each kind of wrong input
on its own:

| Input | What goes wrong | What should happen |
|---|---|---|
| `add Budi 120` | the number is outside 0 to 100 | a message, nothing stored |
| `add Arif ninety` | the score is not a number | a message, `std::cin` cleared |
| `add Keiko`, then Enter | the score is missing | see below |
| `remove Keiko` | unknown command with a word after it | one message |

After a failed read, `std::cin` refuses to read anything until it is
cleared, and the bad text is still waiting. Clear it and skip the rest
of the line, as in Chapter 10. `finished.cpp` puts those two lines in a
small function, `skip_line`, because two places need them.

The missing score is the surprising case. `std::cin >> score` does not
stop at the end of the line. It waits for the next word, whatever line
it is on:

Input:

```text
add Keiko
list
list
quit
```

Output:

    Commands: add NAME SCORE, list, top, quit
    > add Keiko
    list
    Usage: add NAME SCORE
    > list
    Name         Scores  Average   Best
    > quit

The first `list` was read as the score, failed, and was skipped
together with the rest of its line. Only the second `list` ran as a
command. Reading word by word cannot tell where a line ends. Reading a
whole line with `std::getline` and taking it apart would fix this, and
is a good extension once the rest works.

For an unknown command, the rest of the line must be skipped as well.
Without that, `remove Keiko` would give two messages: one for `remove`,
and one for `Keiko`, which the loop would read as the next command.
With `skip_line`, there is one:

Input:

```text
remove Keiko
quit
```

Output:

    Commands: add NAME SCORE, list, top, quit
    > remove Keiko
    Unknown command: remove
    > quit

### Stage 5: tidy up

Look at `main` again. Each command should be one `else if` with one
function call. If any branch has more than a line or two, move that
code into the function. Then check the parameter types once more
against the table above, and compile with all warnings. There should be
none.

Finally, run the complete session from the top of this page and compare
your output with it line by line.

## Hints

- `book[name].push_back(score)` creates the student if needed.
- Write `average` first. `list` and `top` both use it.
- For `top`, build a vector of name and average, then sort it as in the
  challenge of Chapter 16.
- After a failed read, clear `std::cin` and skip the line, as in Chapter
  10. `finished.cpp` has a small function for it, `skip_line`.
- In the starter, `main` reads the name and the score and passes them
  to `add_score`. In `finished.cpp`, `add_score` reads them itself, so
  that the checks for wrong input sit next to the reading. Both are
  reasonable. The second keeps `main` to one call per command.
- `std::accumulate` needs `0.0` as the start value for `double`s, or the
  sum loses its decimals. Chapter 16 shows why.

## Ideas to extend it

- A command `remove NAME`.
- A command `show NAME` that lists all scores of one student.
- A bar of `#` characters next to each average.
- A command `top N` that reads the number of places.
- A command `stats` that prints the average of all scores of all
  students. Think about whether that is the same as the average of the
  averages. It is not, when students have different numbers of scores.

Names are single words here, and everything is lost when the program
ends. Saving to a file comes in Part 7.

Next is [Chapter 17, Structs and enums](17-structs-and-enums.html).
