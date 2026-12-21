# Final project: Expense Tracker

The last project is a tool you can really use: `expenses` keeps track of
what you spend, in a text file. It brings together most of the book:
structs and classes, several files, maps and algorithms, errors, files,
arguments, CMake and tests.

It is larger than the earlier projects, so this page is mostly about
**how** to build it: in which order, what to test at each stage, and
why the parts are split the way they are. Read it once completely
before you start.

## What to build

The finished version comes without a build, so configure and build it
once first. From `~/Workspace/cpp` (the output of the two `cmake`
commands is left out):

```bash
cd projects/06-expense-tracker/finished
cmake -S . -B build
cmake --build build
./build/expenses add 2026-03-09 25000 food "lunch with Arif"
./build/expenses add 2026-03-08 15000 transport bus
./build/expenses add 2026-03-11 18000 food
./build/expenses list
```

Output:

      1  2026-03-08       15000  transport   bus
      2  2026-03-09       25000  food        lunch with Arif
      3  2026-03-11       18000  food

```bash
./build/expenses summary
```

Output:

    food             43000
    transport        15000
    total            58000

```bash
./build/expenses remove 1
./build/expenses summary
```

Output:

    food             43000
    total            43000

`add` prints nothing when it works, like most Linux tools: no news is
good news. The expenses were added out of order, and `list` shows them
sorted by date anyway. The bus trip is number 1 because it is the
earliest, so `remove 1` removes it.

Mistakes give one clear message and the exit status 1:

```bash
./build/expenses add 2026-02-31 5000 food
```

Output:

    expenses: not a date: 2026-02-31

```bash
./build/expenses add 2026-03-12 cheap food
```

Output:

    expenses: not an amount: cheap

```bash
./build/expenses remove 9
```

Output:

    expenses: there is no expense 9

```bash
./build/expenses
```

Output:

    usage: expenses COMMAND
      add DATE AMOUNT CATEGORY [NOTE]   add an expense, date as YYYY-MM-DD
      list                              show every expense with its number
      summary                           show the total of each category
      remove NUMBER                     remove an expense

Each message starts with the name of the program and says what was
wrong with which value. Without a command, the tool prints its usage,
so a user who forgot the commands can find them.

Requirements:

- The data is in `expenses.txt`, in the folder where you run the tool. A
  missing file is an empty list.
- Expenses are sorted by date. The numbers in `list` are positions.
- A damaged file is reported with the number of the line, and it is
  **not** overwritten.
- The tests pass, and the sanitizers stay silent.

## The file

One line for each expense, with `|` between the fields:

```bash
cat expenses.txt
```

Output:

    2026-03-09|25000|food|lunch with Arif
    2026-03-11|18000|food|

The note is everything after the third `|`, so it may contain a `|`
itself. You can open the file in an editor.

Why this format? Some choices, and the reasons:

| Choice | Reason |
|---|---|
| plain text, one line per expense | you can read and repair it in any editor, and a damaged line does not affect the others |
| `\|` between the fields | it rarely appears in a category or a note, unlike a space or a comma |
| the note as the last field | it may contain anything, also `\|`, because it simply runs to the end of the line |
| dates as `YYYY-MM-DD` | sorting the text sorts the dates: `2026-03-08` comes before `2026-03-11` letter by letter |
| amounts as whole rupiah in a `long long` | no fractions, so no rounding problems, as with `0.1 + 0.2` in Chapter 29, and room for very large sums |

The date format is worth a second look. A date such as `09-03-2026`
would sort the 9th of every month together, whatever the year. With the
year first, the order of the text and the order in time are the same,
so the ledger can sort by the date as a string.

## A damaged file

Someone edits `expenses.txt` by hand and types `lots` in place of an
amount. The tool reports the line and changes nothing:

```bash
echo "2026-03-10|lots|food|cake" >> expenses.txt
./build/expenses list; echo $?
```

Output:

    expenses: line 3 is not a valid expense
    1

```bash
./build/expenses add 2026-03-12 5000 food; echo $?
```

Output:

    expenses: line 3 is not a valid expense
    1

```bash
cat expenses.txt
```

Output:

    2026-03-09|25000|food|lunch with Arif
    2026-03-11|18000|food|
    2026-03-10|lots|food|cake

`add` also refuses, and the file still has the bad line and no new
one. That is the most important requirement of the project. Think about
what the obvious program would do: load the file, skip the lines it
cannot read, add the new expense, and save. The save would write only
the lines that were understood, and the damaged expense would be gone
for good, without a word. A tool that keeps your data must never
destroy it to get on with its work.

The design makes this easy. `add` is always "load, change, save", and
loading throws an exception at the first bad line. The exception leaves
`add` before the save is reached, and `main` prints the message. The
user can then open the file at line 3, fix it, and try again.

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

In `ledger.h`, `load` is declared as `static Ledger load(std::istream& in);`.
Chapter 18 used `static` for a constant that belongs to the class and
not to one object. A **static member function** is the same idea for a
function: it is called on the class name, `Ledger::load(file)`, with no
object in front, so there is no `this` and no members of an object to
use. That fits `load`: before loading there is no ledger yet. The
function makes one, fills it, and returns it.

The split follows one rule: the further down, the less a part knows
about the world. `Expense` knows nothing about files or the command
line. `Ledger` knows about lines of text, but not where they come from.
Only `main.cpp` knows about `expenses.txt`, `argv` and `std::cerr`.
Everything below `main.cpp` can be tested with a few strings, and
everything in `main.cpp` is thin enough to try by hand.

`Ledger` keeps its vector private and offers `expenses()` for reading
it. Outside code can look at the expenses, but cannot add one without
`add`, which keeps them sorted. That is the class from Chapter 18
guarding a rule.

## The starter

`projects/06-expense-tracker/starter/` is a complete frame: the headers,
the tests and the `CMakeLists.txt` are finished. The bodies in
`expense.cpp`, `ledger.cpp` and `main.cpp` are yours. It builds as it
is, and nearly all tests fail:

```bash
cd ../starter
cmake -S . -B build
cmake --build build
```

The output of the first command is left out:

Output:

    [ 14%] Building CXX object CMakeFiles/ledger.dir/expense.cpp.o
    [ 28%] Building CXX object CMakeFiles/ledger.dir/ledger.cpp.o
    [ 42%] Linking CXX static library libledger.a
    [ 42%] Built target ledger
    [ 57%] Building CXX object CMakeFiles/expenses.dir/main.cpp.o
    [ 71%] Linking CXX executable expenses
    [ 71%] Built target expenses
    [ 85%] Building CXX object CMakeFiles/ledger_test.dir/ledger_test.cpp.o
    [100%] Linking CXX executable ledger_test
    [100%] Built target ledger_test

```bash
./build/ledger_test
```

Output:

    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:10: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:11: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:12: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:13: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:20: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:21: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:23: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:24: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:29: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:30: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:32: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:33: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:42: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:43: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:44: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:46: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:48: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:49: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:57: check failed
    /home/budi/Workspace/cpp/projects/06-expense-tracker/starter/ledger_test.cpp:66: check failed

The build makes three targets: the library `ledger` with `expense.cpp`
and `ledger.cpp`, the program `expenses`, and the test program
`ledger_test`. Both programs are linked to the same library, as in
Chapter 29.

Each failing check prints its file and line. Open `ledger_test.cpp`
next to the output, and the line numbers lead to the checks. A few
checks pass already, because the bodies in the starter happen to give
the right answer for them. Make the others pass from top to bottom:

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

`SANITIZE` is an `option` in `CMakeLists.txt`: a switch with a default,
here `ON`, that `-D` on the command line can change. `if(SANITIZE)`
then adds the options from Chapter 24: `add_compile_options` to every
compile, as in Chapter 29, and `add_link_options` to every link.

## Building it in stages

After each stage, run `cmake --build build` and `./build/ledger_test`.
The list of failures gets shorter. Do not go to the next stage while a
check of the current one fails: later stages build on earlier ones.

### Stage 1: amounts

The checks for `parse_amount` are the first five lines of tests. They
ask for a number above 0, with nothing else in the text. The
`parse_int` of Chapter 27 does nearly all of this. Two differences: the
type is `long long`, and 0 and negative numbers are refused.

The finished `expense.cpp` writes the reading part once, as a template
`parse_number<T>`, and uses it for the amount and for the three parts
of a date. It names the type in the call, `parse_number<long long>(text)`,
as `larger<double>` does in Chapter 26, because `T` cannot be deduced
from a text. The template is inside `namespace { ... }`, an **unnamed
namespace**: what is in it can only be used in that one file, so it
cannot clash with a function of the same name in another file.

Done when: the failures no longer include lines 10 to 14.

### Stage 2: dates

A date must have the form `YYYY-MM-DD`, with the dashes at positions 4
and 7, and it must exist. Check the form first: the length, then the
dashes, then that the three parts are numbers. Only then ask whether
the date exists. The checks include 29 February in a leap year and in
a year that is not, `2026-3-9`, which is a real date in the wrong
form, and `-026-03-09`, whose year starts with a minus sign.

`std::chrono::year_month_day` is built from a `std::chrono::year`, a
`std::chrono::month` and a `std::chrono::day`, and `ok()` says whether
that day exists. 2026 is not a leap year:

```cpp
std::chrono::year_month_day date{std::chrono::year{2026}, std::chrono::month{2}, std::chrono::day{29}};
std::cout << std::boolalpha << date.ok() << "\n";
```

    false

In `is_date`, the three numbers come from the text, as `int` for the
year and `unsigned` for the month and the day, the types these
constructors take. `std::from_chars` reads `-026` as the `int` -26,
so a year below 0 must be refused too. If that is too much new library
at once, your `days_in_month` and `is_leap` from Chapter 27 do the same
job.

Done when: the failures no longer include the lines of
`test_is_date`.

### Stage 3: one line of text

`to_line` is one `std::format`. `from_line` is the reverse, and the
harder one. Use `std::getline` with `'|'` for the first three fields
and a plain `std::getline` for the rest, as in the CSV homework of
Chapter 28. Then check every field: a real date, an amount above 0, a
category that is not empty. The note may be empty.

The check `from_line(to_line(lunch)) == lunch` is a **round trip**:
whatever is written must come back unchanged. It works because
`Expense` has a defaulted `==`, which compares all four members.

Done when: `test_lines` is silent.

### Stage 4: the ledger

`add` must keep the vector sorted by date. The simplest way is to add
at the end and sort again. Use a sort that keeps expenses with the same
date in the order in which they were added, such as
`std::ranges::stable_sort`. A plain sort may swap them, and then the
numbers in `list` would change for no visible reason.

`remove` counts from 1, as `list` does. Positions 0 and beyond the last
must return `false` and change nothing. Those are the edges the tests
check.

`totals_by_category` is the counting pattern with a `std::map`, from
Chapter 15.

Done when: `test_ledger` is silent.

### Stage 5: load and save

`save` writes one line per expense. `load` reads line by line, builds
each expense with `from_line`, and throws `std::runtime_error` for the
first line that is not valid. The message must contain `line` and the
number, counted from 1, because the test looks for `line 2`.

The test for `save` writes into a `std::ostringstream`, the output
version of `std::istringstream` from Chapter 28. It works like
`std::cout`, but keeps the text, and `out.str()` returns it as a
string, which the test compares with the expected lines.

Decide what to do with an empty line, such as one left at the end by
an editor. The finished version skips it. Whatever you decide, the
line numbers must still count it, or the message would point at the
wrong line.

Done when: the test program prints `all checks passed`.

### Stage 6: the commands

Now `main.cpp`. Write one function per command and try each by hand
before writing the next. A plan for trying them:

| Try | Expected |
|---|---|
| `list` with no `expenses.txt` | nothing, exit status 0 |
| `add` with a valid expense, then `list` | the expense, number 1 |
| three `add`s out of date order, then `list` | sorted by date |
| `add 2026-02-31 5000 food` | `not a date`, exit status 1, file unchanged |
| `add 2026-03-12 cheap food` | `not an amount`, exit status 1 |
| `add` with too few or too many arguments | a message that lists the arguments of `add`, exit status 1 |
| `remove 0`, `remove 9`, `remove x` | a message, exit status 1, file unchanged |
| `summary` | one line per category, sorted, and the total |
| a bad line in `expenses.txt`, then `list` and `add` | the line number, exit status 1, file unchanged |

Use `cat expenses.txt` after each command that changes something, and
`echo $?` after each one that should fail. When everything works, the
finished version, built at the top of this page, passes the same tests:

```bash
cd ../finished
./build/ledger_test
```

Output:

    all checks passed

```bash
ctest --test-dir build
```

Output:

    Test project /home/budi/Workspace/cpp/projects/06-expense-tracker/finished/build
        Start 1: ledger
    1/1 Test #1: ledger ...........................   Passed    0.01 sec

    100% tests passed, 0 tests failed out of 1

    Total Test time (real) =   0.01 sec

## Hints

- Let the functions in `main.cpp` throw `std::runtime_error` with a
  message, and catch everything in one place in `main`.
- `add` is always: load the file, change the ledger, save the file.
- Test the file again after writing. A full disk shows up only then.
- After building an `Expense` from the arguments, turn it into a line
  and back. If the result differs, the category contains something that
  would damage the file.

Some details behind these hints:

- With one `catch` in `main`, every command can stop with a message
  from wherever the problem is found, and `main` turns it into one line
  on `std::cerr` and exit status 1. No function has to pass error codes
  up by hand.
- A missing `expenses.txt` is not an error. `std::filesystem::exists`
  from Chapter 28 tells the difference between "no file yet", which is
  an empty ledger, and "a file that cannot be opened", which is an
  error.
- The round trip in the last hint catches a category such as
  `food|drinks`. Written to the file, it would become two fields, and
  the next `load` would fail on that line. Refusing it in `add` keeps
  the file valid.

## Ideas to extend it

- `summary 2026-03` for one month only.
- A budget for each category, with a warning when you pass it.
- Today as the date when none is given. Look at
  `std::chrono::system_clock::now()`.
- Write to a new file first and rename it when it is complete, so that a
  crash never destroys your data.

Write a test before each one.

For today's date: `system_clock::now()` is the current time,
`std::chrono::floor<std::chrono::days>` cuts it to the day, and a
`year_month_day` made from that is printed by `std::format` as
`YYYY-MM-DD`. Run on 21 December 2026:

```cpp
const auto now = std::chrono::system_clock::now();
const std::chrono::year_month_day today{std::chrono::floor<std::chrono::days>(now)};
std::cout << std::format("{}", today) << "\n";
```

    2026-12-21

The clock counts in UTC. Indonesia is 7 to 9 hours ahead of UTC, so
in the first hours after midnight this is still the date of the day
before.

For the last idea: today, `save` empties `expenses.txt` and then writes
it again. If the program is stopped halfway, for example by a power
failure, the file is left half written. Writing to `expenses.txt.new`
and then renaming it with `std::filesystem::rename` replaces the old
file in one step, so the file is always either the old version or the
new one.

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
