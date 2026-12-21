# 40. Building with make

The test program of Chapter 39 is compiled with this command:

    gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-parse exercises/39/03-test-parse/test_parse.c exercises/39/03-test-parse/parse.c exercises/39/03-test-parse/check.c

and the program it tests with another one, and `run-tests.sh` after
that. Typing those lines, or finding them again in the shell's history,
gets old after the third time, and one wrong letter builds the wrong
thing. The command also compiles every `.c` file each time, even when
only one of them changed. Chapter 25 showed how to compile files
separately with `-c` and link the object files afterwards, so that only
the changed file is compiled again, and left open who keeps track of
which files changed.

**make** does both jobs. It reads a file named `Makefile` that says
what to build, from which files, with which commands. Then `make`
compares the modification times of the files and runs only the commands
whose results are out of date. `make` was installed with
`build-essential` in Chapter 06; `make --version` shows that it is
there.

This chapter covers:

1. A first `Makefile`: rules, prerequisites and recipes, and the tab.
2. Variables: `CC`, `CFLAGS`, `LDLIBS`.
3. Object files and separate compilation, with automatic variables
   and a pattern rule.
4. `all`, `clean`, `.PHONY`, and `make -n` to look before running.
5. Timestamps: what is rebuilt after a change, and header
   dependencies, by hand and found by `gcc` with `-MMD -MP`.
6. A `test` target that builds the tests and runs them, and stops when
   one fails.
7. Building with AddressSanitizer, and `make -j`.

The examples are in `exercises/40/`. Each example is a folder with its
own `Makefile`.

## Running make in a folder

`make` looks for a file named `Makefile` in the folder it runs in. So
far every command in this book ran from `~/c-work`. In this chapter,
go into the example's folder first:

```bash
cd exercises/40/01-first-makefile
ls
```

Output:

    Makefile  main.c  parse.c  parse.h

The programs and object files that `make` builds land in that folder,
next to the source. `cd ~/c-work` takes you back.

The `.c` files keep their header comment. In a folder with a
`Makefile`, the Compile line of `main.c` is the command that builds it,
run from `~/c-work` like every Compile line, and the Run line is run
from the folder:

```c
// Compile: cd exercises/40/01-first-makefile && make
// Run:     printf '5\n7\n' | ./sum
```

`&&` runs the second command only if the first one worked (Chapter
38). After it, the terminal is in the folder.

## A first Makefile

`exercises/40/01-first-makefile/` holds `sum` from Chapter 39, which
adds one whole number per line: `main.c`, and the parse module,
`parse.c` and `parse.h`. All three are unchanged. This is its
`Makefile`:

```makefile
# Chapter 40 example: builds sum from main.c and parse.c with one rule.
# Run make in this folder: cd exercises/40/01-first-makefile && make

sum: main.c parse.c parse.h
	gcc -std=c17 -Wall -Wextra -pedantic -o sum main.c parse.c
```

Lines that start with `#` are comments. Every `Makefile` in this book
starts with one that names the chapter and what it builds. The rest is
one **rule**:

```makefile
sum: main.c parse.c parse.h
	gcc -std=c17 -Wall -Wextra -pedantic -o sum main.c parse.c
```

- **`sum`**, before the colon, is the **target**: the file this rule
  makes.
- **`main.c parse.c parse.h`**, after the colon, are the
  **prerequisites**: the files the target is made from. `parse.h` is
  among them, because both `.c` files include it, so a change to it
  can change the program.
- **The line below**, indented with one tab character, is the
  **recipe**: the shell command that makes the target. A rule can have
  several recipe lines; each starts with a tab.

Run it:

```bash
make
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -o sum main.c parse.c

```bash
printf '5\n7\n' | ./sum
```

Output:

    12

`make` without a name builds the target of the first rule in the file,
and prints each recipe line before it runs it. Run it again:

```bash
make
```

Output:

    make: 'sum' is up to date.

Nothing was compiled. This is the core of `make`: every file has a
modification time, the moment it was last written, and `ls -l` shows
it. A target is **out of date** when it does not exist, or when one of
its prerequisites is newer than it. `sum` was written after all three
source files, so it is up to date. Save `main.c` in the editor, or
change its time with `touch`, which sets a file's modification time to
now without changing its contents:

```bash
touch main.c
make
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -o sum main.c parse.c

`main.c` is now newer than `sum`, so `make` runs the recipe again.

### When a command fails

`make` checks the exit status of every command it runs (Chapter 38).
Remove the `;` after `sum += number` in `main.c` and run `make`:

```bash
make
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -o sum main.c parse.c
    main.c: In function 'main':
    main.c:30:22: error: expected ';' before '}' token
       30 |         sum += number
          |                      ^
          |                      ;
       31 |     }
          |     ~
    make: *** [Makefile:5: sum] Error 1

```bash
echo $?
```

Output:

    2

The error is GCC's, as in Chapter 10. The path is now `main.c`, not
`exercises/40/01-first-makefile/main.c`, because `gcc` runs in the
folder. The last line is from `make`: the recipe in line 5 of the
`Makefile`, for the target `sum`, failed with exit status 1
("Error 1"), and `make` stopped. `make` itself then exits with status
2. Put the `;` back.

### The tab

The recipe line must start with a tab character, not with spaces. It is
the rule of `make` that catches everyone once. Replace the tab before
`gcc` with four spaces and run `make`:

```bash
make
```

Output:

    Makefile:5: *** missing separator.  Stop.

`make` reads a line that starts with spaces as a new rule or variable,
finds no `:` or `=` in it, and stops at line 5. When you see
`missing separator`, look at the indentation of that line.

VS Code knows the rule: in a file named `Makefile`, the Tab key puts in
a real tab. Code copied from a web page can arrive with
spaces instead of the tab; this page shows the `Makefile`s as they are
in `exercises/40/`, so use those files, or type the tab yourself.

::: try-this
Add a second recipe line under the `gcc` line, also starting with a
tab: `ls -l sum`. Run `make` (nothing happens: `sum` is up to date),
then `touch parse.h` and run it again. Both lines run, in order.
:::

## Variables

The compiler and its options appear in every recipe. A **variable**
holds them in one place:

```makefile
CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -pedantic

sum: main.c parse.c parse.h
	$(CC) $(CFLAGS) -o sum main.c parse.c
```

`NAME = text` defines a variable, and `$(NAME)` is replaced by its text
before the command runs. `make` prints the command after the
replacement, so the output is the same as before:

```bash
make
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -o sum main.c parse.c

The names are a convention that almost every C `Makefile` follows, and
`make`'s own built-in rules use them too:

| Variable | Holds |
|---|---|
| `CC` | the C compiler |
| `CFLAGS` | options for compiling C: standard, warnings, `-g` |
| `LDLIBS` | libraries for the link step, such as `-lm` |

A variable can be set on the command line, which wins over the
`Makefile`:

```bash
make -B CFLAGS=-O2
```

Output:

    gcc -O2 -o sum main.c parse.c

`-B` builds everything, even what is up to date. Without it, `make`
would say `sum` is up to date: `make` compares times, and does not
notice that the options changed. The section on AddressSanitizer
returns to this.

## Object files

Chapter 25 compiled each `.c` file into an object file with `-c`, then
linked the object files into a program. After a change to `main.c`,
only `main.c` has to be compiled again. In a `Makefile`, every object
file becomes a target of its own:

```makefile
CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -pedantic

sum: main.o parse.o
	$(CC) -o sum main.o parse.o

main.o: main.c parse.h
	$(CC) $(CFLAGS) -c -o main.o main.c

parse.o: parse.c parse.h
	$(CC) $(CFLAGS) -c -o parse.o parse.c
```

The rules form a chain. To build `sum`, `make` needs `main.o` and
`parse.o`; each of those has a rule of its own, so `make` first checks
them, and their prerequisites, and works its way back up:

```bash
make
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -c -o main.o main.c
    gcc -std=c17 -Wall -Wextra -pedantic -c -o parse.o parse.c
    gcc -o sum main.o parse.o

```bash
touch main.c
make
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -c -o main.o main.c
    gcc -o sum main.o parse.o

After the change to `main.c`, `main.o` is out of date and is compiled
again. `parse.o` is newer than `parse.c` and `parse.h`, so it stays.
`sum` is now older than the new `main.o`, so it is linked again. The
link step gets object files, not C, so it needs no `CFLAGS`. `-o`
names the output file, which for `-c` is the `.o` name anyway; writing
it makes the rule say what it makes.

Each object file depends on its own `.c` file **and on every header
that file includes**. `main.c` includes `parse.h`, so a change to the
prototype of `parse_int` must make `main.o` out of date as well.

### Automatic variables

The object file rules repeat their file names: the target in `-o`, the
source after it. Inside a recipe, `make` sets three **automatic
variables** to the names of the current rule:

| Variable | Is replaced by | In `main.o: main.c parse.h` |
|---|---|---|
| `$@` | the target | `main.o` |
| `$<` | the first prerequisite | `main.c` |
| `$^` | all prerequisites, without repeats | `main.c parse.h` |

So the link rule is `$(CC) -o $@ $^`: the target, made from all the
object files, however many there are. The compile rules are
`$(CC) $(CFLAGS) -c -o $@ $<`: only the first prerequisite, the `.c`
file, is compiled. Headers are listed as prerequisites but not given
to `gcc`; it reads them through `#include`.

### A pattern rule

With automatic variables, the two compile rules have the same recipe.
A **pattern rule** writes it once:

```makefile
%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<
```

`%` matches any name. The rule says: a file `NAME.o` is made from
`NAME.c` with this recipe. `make` uses it for `main.o` and for
`parse.o`, and for any object file added later.

The headers still have to be listed. A rule without a recipe only adds
prerequisites to a target, and `make` collects all prerequisites of a
target from every rule that names it:

```makefile
main.o: parse.h
parse.o: parse.h
```

Together with the pattern rule, `main.o` depends on `main.c` and
`parse.h`, and is made by the pattern rule's recipe.

## all, clean and .PHONY

This is the whole `Makefile` of `exercises/40/02-objects/`:

```makefile
# Chapter 40 example: builds sum from main.c and parse.c. Each .c file
# is compiled to an object file of its own, so make compiles again only
# what changed. make clean removes everything make made.
# Run make in this folder: cd exercises/40/02-objects && make

CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -pedantic
# Libraries for the link step: -lm when the program uses <math.h>.
# sum uses none.
LDLIBS =

.PHONY: all clean

all: sum

sum: main.o parse.o
	$(CC) -o $@ $^ $(LDLIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

# Which headers each object file depends on, written by hand.
main.o: parse.h
parse.o: parse.h

clean:
	rm -f sum *.o
```

Besides the pattern rule and the header lines, there are three new
parts.

**`all`** is the first rule, so plain `make` builds it. It has no
recipe; it only depends on `sum`. There is no file named `all`, so
`all` is always out of date, and `make` makes sure everything it
depends on is up to date. A folder with two programs lists both:
`all: sum other`.

**`clean`** has a recipe and no prerequisites. It removes everything
`make` built, so that the next `make` starts from nothing. `rm -f`
does not complain about files that are not there.

```bash
make
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -c -o main.o main.c
    gcc -std=c17 -Wall -Wextra -pedantic -c -o parse.o parse.c
    gcc -o sum main.o parse.o

```bash
make
```

Output:

    make: Nothing to be done for 'all'.

```bash
make clean
```

Output:

    rm -f sum *.o

```bash
ls
```

Output:

    Makefile  main.c  parse.c  parse.h

`make clean` names a target. `make sum` or `make parse.o` build just
that target, and what it needs.

**`.PHONY: all clean`** tells `make` that `all` and `clean` are names
of jobs, not files. Without it, a file named `clean` in the folder
would be up to date (it has no prerequisites that could be newer), and
`make clean` would do nothing. Homework Problem 4 shows it.

**`LDLIBS`** is empty here: `sum` needs no library. A program that
uses `<math.h>` sets `LDLIBS = -lm`. It is at the end of the link
command, after the object files that use the library, which is where
`-lm` must be (Chapter 12).

::: note
`make` has built-in rules, including one for `%.o: %.c` that uses
`CC` and `CFLAGS`. The `Makefile`s in this book still write their
pattern rule, so that every command that runs is visible in the file.
:::

## Look before running: make -n

`make -n` prints the commands `make` would run, and runs none of
them. It shows what a change will cost before you pay for it:

```bash
touch main.c
make -n
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -c -o main.o main.c
    gcc -o sum main.o parse.o

Use it after editing a `Makefile`, and on a new folder before running a
`clean` that someone else wrote: `make -n clean` shows what it deletes.

## Timestamps: what is rebuilt

Each change makes a different set of files out of date. In
`exercises/40/02-objects/`, after a first `make`:

| You change | `make` compiles | then links |
|---|---|---|
| `main.c` | `main.o` | `sum` |
| `parse.c` | `parse.o` | `sum` |
| `parse.h` | `main.o` and `parse.o` | `sum` |
| nothing | nothing | nothing |

```bash
touch parse.h
make
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -c -o main.o main.c
    gcc -std=c17 -Wall -Wextra -pedantic -c -o parse.o parse.c
    gcc -o sum main.o parse.o

A header is pasted into every file that includes it (Chapter 25), so a
change to it changes all of them. If the line `main.o: parse.h` were
missing, `make` would compile `parse.c` after a change to `parse.h`,
but link it with the old `main.o`, compiled against the old header. A
constant in the header could then have one value in `main.o` and
another in `parse.o`. Such a **stale build** compiles without a
warning and runs wrong, and `make clean` followed by `make` makes it
go away, which hides the cause. Homework Problem 2 has one.

::: try-this
In `exercises/40/02-objects/`, predict what `make` compiles after
`touch parse.c`, then check with `make -n`. Then `touch main.o` and run
`make -n` again. Why is only `sum` linked?
:::

## Letting gcc find the header dependencies

The header lines are written by hand, and must be changed by hand each
time an `#include` is added or removed. In a larger program, one will
be forgotten. `gcc` already reads every header a file includes, so it
can write the list itself. Two options do it:

- **`-MMD`**: while compiling `main.c` to `main.o`, also write
  `main.d`, a small file in `Makefile` form that lists the headers
  `main.c` included. System headers such as `<stdio.h>` are left out;
  they do not change.
- **`-MP`**: add an empty rule for each header to the `.d` file. If a
  header is later deleted, and its `#include` with it, `make` would
  otherwise stop with "No rule to make target" for a file that no
  longer matters.

`exercises/40/03-tests/` uses them. The options go into `CFLAGS`, and
one line at the end reads the `.d` files:

```makefile
CFLAGS = -std=c17 -Wall -Wextra -pedantic -MMD -MP $(SANITIZE)

-include main.d parse.d check.d test_parse.d
```

`include` reads another file as part of the `Makefile`. The `-` in
front makes it quiet when a file does not exist, which is the case
before the first build. After `make`, the folder has `main.d` and
`parse.d`:

```bash
cat main.d
```

Output:

    main.o: main.c parse.h
    parse.h:

```bash
cat parse.d
```

Output:

    parse.o: parse.c parse.h
    parse.h:

The first line is exactly the dependency that was written by hand
before; the second is the empty rule from `-MP`. Now an added
`#include` is picked up the next time the file is compiled, and the
`Makefile` has no header lines at all. `make clean` removes the `.d`
files with the rest.

Why is it correct for the first build to have no `.d` files? Then no
object file exists either, so everything is compiled anyway. The
header list is only needed from the second build on, and by then it is
there.

## A test target

Chapter 39 ended with three commands to run after every change: build
the program, build and run `test-parse`, and run `run-tests.sh`.
`exercises/40/03-tests/` has `sum`, the parse module, the check module,
`test_parse.c`, and `run-tests.sh` with its `tests/` folder, all from
Chapter 39. (The `crlf` case is not copied.) This is its `Makefile`:

```makefile
# Chapter 40 example: builds sum and its tests. make builds sum, make
# test builds test-parse and runs it and run-tests.sh, make clean
# removes everything make made. gcc finds the header dependencies
# (-MMD -MP). Everything is built with AddressSanitizer; after make
# clean, make SANITIZE= builds without it.
# Run make in this folder: cd exercises/40/03-tests && make

CC = gcc
SANITIZE = -g -fsanitize=address
CFLAGS = -std=c17 -Wall -Wextra -pedantic -MMD -MP $(SANITIZE)
LDLIBS =

.PHONY: all test clean

all: sum

sum: main.o parse.o
	$(CC) $(SANITIZE) -o $@ $^ $(LDLIBS)

test-parse: test_parse.o parse.o check.o
	$(CC) $(SANITIZE) -o $@ $^ $(LDLIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

test: sum test-parse
	./test-parse
	bash run-tests.sh

clean:
	rm -f sum test-parse *.o *.d

# The .d files that gcc writes with -MMD. The - in front tells make to
# go on when they do not exist yet.
-include main.d parse.d check.d test_parse.d
```

There are two programs, each with a link rule that lists its own
object files. `parse.o` is in both lists, and is compiled once. The
target `test` depends on both programs, so they are built first, and
its recipe runs the tests:

```bash
make test
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o main.o main.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o parse.o parse.c
    gcc -g -fsanitize=address -o sum main.o parse.o
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o test_parse.o test_parse.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o check.o check.c
    gcc -g -fsanitize=address -o test-parse test_parse.o parse.o check.o
    ./test-parse
    All 25 checks passed.
    bash run-tests.sh
    pass: bad-line
    pass: blank-lines
    pass: empty
    pass: large
    pass: simple
    All tests passed.

One command builds what is out of date, and runs every test. `test` is
`.PHONY`: it is a job, not a file, so it runs every time. Run
`make test` again: nothing is compiled, and both test runs repeat.

### make stops when a test fails

`make` stops at a recipe line that fails, and a test program fails by
its exit status: `check_summary` returns `EXIT_FAILURE`, and
`run-tests.sh` ends with `exit 1`. That is what Chapter 39 built the
exit status for. Delete the check `if (*end != '\0')` from `parse.c`,
as in Chapter 39, and run the tests:

```bash
make test
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o parse.o parse.c
    gcc -g -fsanitize=address -o sum main.o parse.o
    gcc -g -fsanitize=address -o test-parse test_parse.o parse.o check.o
    ./test-parse
    test_parse.c:24: check failed: !parse_int("8 ", &n)
    test_parse.c:33: check failed: !parse_int("12abc", &n)
    test_parse.c:34: check failed: !parse_int("4.5", &n)
    test_parse.c:35: check failed: !parse_int("0x1F", &n)
    test_parse.c:36: check failed: !parse_int("1 2", &n)
    test_parse.c:37: check failed: !parse_int("12\n", &n)
    6 of 25 checks failed.
    make: *** [Makefile:27: test] Error 1

`make` compiled only `parse.c` again, linked both programs, ran
`test-parse`, saw exit status 1, and stopped. `run-tests.sh` did not
run: once the module is known to be broken, the rest is not worth
running. Put the check back. Then, as in Chapter 39, make `sum` an
`int` in `main.c` and print it with `%d`:

```bash
make test
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o main.o main.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o parse.o parse.c
    gcc -g -fsanitize=address -o sum main.o parse.o
    gcc -g -fsanitize=address -o test-parse test_parse.o parse.o check.o
    ./test-parse
    All 25 checks passed.
    bash run-tests.sh
    pass: bad-line
    pass: blank-lines
    pass: empty
    1c1
    < 4294967294
    ---
    > -2
    FAIL: large
    pass: simple
    1 test(s) failed.
    make: *** [Makefile:28: test] Error 1

`parse.c` was compiled again because putting the check back changed
it. The module tests pass, the end-to-end test finds the overflow, and
`make` reports line 28, the `run-tests.sh` line. Undo the change.

The same goes for AddressSanitizer: a leak report makes the exit
status 1 (Chapter 30), so a test run with a leak stops `make` even
when every check passed.

## Building with AddressSanitizer

Chapter 39's rule is that every test run is under AddressSanitizer.
`exercises/40/03-tests/` builds everything with it, through one
variable:

```makefile
SANITIZE = -g -fsanitize=address
CFLAGS = -std=c17 -Wall -Wextra -pedantic -MMD -MP $(SANITIZE)
```

`$(SANITIZE)` is in `CFLAGS`, for compiling, and in both link rules:
`-fsanitize=address` must be given when linking too, so that the
AddressSanitizer library is linked in. One variable can use another:
`$(SANITIZE)` inside `CFLAGS` is replaced when a command uses
`CFLAGS`.

To build without AddressSanitizer, for a program that runs at full
speed, set the variable to nothing on the command line. But first
`make clean`, and see why:

```bash
make SANITIZE=
```

Output:

    make: Nothing to be done for 'all'.

```bash
make clean
```

Output:

    rm -f sum test-parse *.o *.d

```bash
make SANITIZE=
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP  -c -o main.o main.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP  -c -o parse.o parse.c
    gcc  -o sum main.o parse.o

The first `make SANITIZE=` did nothing: `make` compares times, not
options, and every file was up to date. The same happens the other
way: after a build without it, a plain `make` says "Nothing to be
done", and the program still has no AddressSanitizer. **After changing
options, `make clean` first.** (The double spaces in the commands are
where `$(SANITIZE)` was replaced by nothing.)

Building with AddressSanitizer by default means that every run during
development is checked, not only the test runs. `make SANITIZE=` is
for the version you hand to someone.

## make -j

The two object files of `sum` do not depend on each other, so they can
be compiled at the same time. `make -j4` runs up to four recipes at
once, on several processor cores:

```bash
make clean
```

Output:

    rm -f sum test-parse *.o *.d

```bash
make -j4 test
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o main.o main.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o parse.o parse.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o test_parse.o test_parse.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o check.o check.c
    gcc -g -fsanitize=address -o sum main.o parse.o
    gcc -g -fsanitize=address -o test-parse test_parse.o parse.o check.o
    ./test-parse
    All 25 checks passed.
    bash run-tests.sh
    pass: bad-line
    pass: blank-lines
    pass: empty
    pass: large
    pass: simple
    All tests passed.

All four object files were compiled before the first link; the order
of those lines can differ from run to run. `make` still waits for the
prerequisites of a target before running its recipe, and the lines of
one recipe still run one after another, so the tests run after both
programs exist. For a program of three files the difference is
invisible; for fifty it is large. `-j` only works if the prerequisites
are complete: a missing dependency that never mattered in order can
make a parallel build use a file before it is written.

## A Makefile for your own program

The `Makefile` of `exercises/40/03-tests/` is a template for any
program in this book:

1. Set `CC`, `CFLAGS` (with `-MMD -MP` and `$(SANITIZE)`), and
   `LDLIBS` if a library is needed.
2. `all` first, depending on the program.
3. One link rule per program, listing its object files.
4. The pattern rule `%.o: %.c`.
5. A `test` target depending on the test programs, with one recipe
   line per test.
6. `clean`, removing the programs, `*.o` and `*.d`.
7. `.PHONY` for `all`, `test` and `clean`, and `-include` for the
   `.d` files.

The final project, the To-do Tool, is built this way.

## What this chapter did not cover

`make` can do much more: functions such as `$(wildcard *.c)` that find
the source files, conditionals, rules that run in other folders
(`make -C folder` runs `make` there without `cd`), and installation
targets. Larger projects often use a tool that writes the `Makefile`,
such as CMake or Meson. For programs of the size in this book, a
`Makefile` like the one above is all that is needed, and every line of
it can be read.

## Homework

Homework files are in `exercises/40/homework/`, one folder per
problem. Run `make` inside the folder. The C code is finished in every
problem; the task is in the `Makefile`, whose comment at the top
describes it.

::: homework
### Problem 1 — Write a Makefile

Folder: `exercises/40/homework/01-write-makefile/`. `distance` reads
lines of four numbers and prints the distance between the two points.
`geometry.c` uses `sqrt`. Write the `Makefile`: variables, `all`, the
link rule with `LDLIBS`, a pattern rule, the header dependencies by
hand, `clean`, and `.PHONY`. Running `make` twice must end with:

    make: Nothing to be done for 'all'.

### Problem 2 — Fix the Makefile

Folder: `exercises/40/homework/02-fix-makefile/`. `make` stops at once.
Fix that, then run `./chart`, change `BAR_WIDTH` in `bar.h` from 20 to
30, run `make` and `./chart` again, and look at the rulers. Find the
second bug and fix it, so that a change to `bar.h` rebuilds everything
that uses it.

### Problem 3 — Add a test target

Folder: `exercises/40/homework/03-add-test/`. The `Makefile` builds
`trim`. Add a rule for `test-text`, and a `test` target that builds and
runs it. Then break `text_trim` on purpose and check that `make test`
fails with `Error 1`.

### Problem 4 — Add clean

Folder: `exercises/40/homework/04-add-clean/`. The `Makefile` builds
`stack` from Chapter 35, but cannot remove what it built. Add `clean`.
Then `touch clean`, run `make clean` again, explain what `make` says,
and fix it.

### Challenge — Automatic dependencies

Folder: `exercises/40/homework/05-auto-deps/`. `rpn` is a calculator
for expressions like `3 4 + 2 *`, made of `main.c` and three modules:
`rpn`, `stack` and `parse`. Write a `Makefile` that lists no header by
hand, using `-MMD -MP`. Then check it: after `touch stack.h`,
`make -n` must show `stack.o` and `rpn.o` compiled, `main.o` and
`parse.o` not.
:::

Stuck or finished? Open the
[homework solutions page](40-building-with-make-solutions.html).
