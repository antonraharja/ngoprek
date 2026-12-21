# Final project: Expense Tracker

The last project is a tool you can really use: `expenses` keeps track of
what you spend, in a text file. It brings together most of the book:
structs and classes, several files, maps and algorithms, errors, files,
arguments, CMake and tests.

## What to build

    $ cd projects/06-expense-tracker/finished
    $ ./build/expenses add 2026-03-09 25000 food "lunch with Arif"
    $ ./build/expenses add 2026-03-08 15000 transport bus
    $ ./build/expenses add 2026-03-11 18000 food
    $ ./build/expenses list
      1  2026-03-08       15000  transport   bus
      2  2026-03-09       25000  food        lunch with Arif
      3  2026-03-11       18000  food
    $ ./build/expenses summary
    food             43000
    transport        15000
    total            58000
    $ ./build/expenses remove 1
    $ ./build/expenses summary
    food             43000
    total            43000

Mistakes give one clear message and the exit status 1:

    $ ./build/expenses add 2026-02-31 5000 food
    expenses: not a date: 2026-02-31
    $ ./build/expenses add 2026-03-12 cheap food
    expenses: not an amount: cheap
    $ ./build/expenses remove 9
    expenses: there is no expense 9
    $ ./build/expenses
    usage: expenses COMMAND
      add DATE AMOUNT CATEGORY [NOTE]   add an expense, date as YYYY-MM-DD
      list                              show every expense with its number
      summary                           show the total of each category
      remove NUMBER                     remove an expense

Requirements:

- The data is in `expenses.txt`, in the folder where you run the tool. A
  missing file is an empty list.
- Expenses are sorted by date. The numbers in `list` are positions.
- A damaged file is reported with the number of the line, and it is
  **not** overwritten.
- The tests pass, and the sanitizers stay silent.

## The file

One line for each expense, with `|` between the fields:

    $ cat expenses.txt
    2026-03-09|25000|food|lunch with Arif
    2026-03-11|18000|food|

The note is everything after the third `|`, so it may contain a `|`
itself. You can open the file in an editor.

## The parts

| File | Task | Reads or prints? |
|---|---|---|
| `expense.h`, `.cpp` | one expense, and its line of text | no |
| `ledger.h`, `.cpp` | the list, the totals, load and save | only through streams it is given |
| `main.cpp` | commands, messages, opening files | yes |
| `ledger_test.cpp`, `check.h` | the tests | |
| `CMakeLists.txt` | the build | |

`Ledger::load` takes a `std::istream&` and not a file name. The program
gives it a file, and the tests give it a `std::istringstream`. So the
tests do not need any files.

## The starter

`projects/06-expense-tracker/starter/` is a complete frame: the headers,
the tests and the `CMakeLists.txt` are finished. The bodies in
`expense.cpp`, `ledger.cpp` and `main.cpp` are yours. It builds as it
is, and nearly all tests fail:

    $ cd projects/06-expense-tracker/starter
    $ cmake -S . -B build
    $ cmake --build build
    $ ./build/ledger_test

Each failing check prints its file and line. Make them pass from top to
bottom:

1. `parse_amount`, with `std::from_chars` as in Chapter 27.
2. `is_date`. `std::chrono::year_month_day` from `<chrono>` has `ok()`,
   which knows the calendar. Or reuse your own code from Chapter 27.
3. `to_line` and `from_line`.
4. `add`, `remove`, `total` and `totals_by_category`.
5. `load` and `save`.
6. The commands in `main.cpp`, one at a time, tried by hand.

The `CMakeLists.txt` switches the sanitizers on. For a faster version
without them, run `cmake -S . -B release -DSANITIZE=OFF` and build the
folder `release`.

## Hints

- Let the functions in `main.cpp` throw `std::runtime_error` with a
  message, and catch everything in one place in `main`.
- `add` is always: load the file, change the ledger, save the file.
- Test the file again after writing. A full disk shows up only then.
- After building an `Expense` from the arguments, turn it into a line
  and back. If the result differs, the category contains something that
  would damage the file.

## Ideas to extend it

- `summary 2026-03` for one month only.
- A budget for each category, with a warning when you pass it.
- Today as the date when none is given. Look at
  `std::chrono::system_clock::now()`.
- Write to a new file first and rename it when it is complete, so that a
  crash never destroys your data.

Write a test before each one.

## What comes next

You can now write useful programs in C++. Some directions from here:

- **Build something of your own.** Nothing teaches as much. Choose
  something small that you would use.
- **Data structures and algorithms**, if you like puzzles and contests.
- **Graphics and games**, with a library such as SFML or raylib.
- **Threads**: doing several things at once, with `std::jthread`.
- **Read good code.** Open the source of a small open source tool and
  follow one command from `main`.

For looking things up, use <https://en.cppreference.com>. It is precise
and complete, and after this book you can read it.
