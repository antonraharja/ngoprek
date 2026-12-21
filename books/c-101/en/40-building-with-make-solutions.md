# 40. Building with make — Homework solutions

The solution files are in `exercises/40/homework/solutions/`, one
folder per problem, each with the finished `Makefile` and a copy of the
C files. Run every command below inside the folder.

## Problem 1 — Write a Makefile

**Problem.** Write a complete `Makefile` for a program of two `.c`
files and one header, where one file uses `<math.h>`.

**How to think about it.** Start from the files. `main.c` and
`geometry.c` each become an object file, and both object files are
linked into `distance`. Then look at the `#include` lines: both `.c`
files include `geometry.h`, so both object files depend on it.
`geometry.c` calls `sqrt`, so the link step needs `-lm`, in `LDLIBS`,
at the end of the command. Then the parts every `Makefile` in the
chapter has: `all` first, `clean`, and `.PHONY` for both.

**Worked solution.** `exercises/40/homework/solutions/01-write-makefile/Makefile`:

```makefile
# Homework 40, problem 1 -- solution.
# geometry.c uses sqrt, so LDLIBS is -lm. It goes at the end of the
# link command, after the object files that need it. Both object files
# include geometry.h, so both depend on it.
# Run make in this folder: cd exercises/40/homework/solutions/01-write-makefile && make

CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -pedantic
LDLIBS = -lm

.PHONY: all clean

all: distance

distance: main.o geometry.o
	$(CC) -o $@ $^ $(LDLIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

main.o: geometry.h
geometry.o: geometry.h

clean:
	rm -f distance *.o
```

```bash
make
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -c -o main.o main.c
    gcc -std=c17 -Wall -Wextra -pedantic -c -o geometry.o geometry.c
    gcc -o distance main.o geometry.o -lm

```bash
make
```

Output:

    make: Nothing to be done for 'all'.

```bash
printf '0 0 3 4\n1 2 7 10\n' | ./distance
```

Output:

    distance 5.00, middle (1.50, 2.00)
    distance 10.00, middle (4.00, 6.00)

Without `-lm` (run `make clean`, then `make LDLIBS=`), everything
compiles, and the link step fails:

```bash
make LDLIBS=
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -c -o main.o main.c
    gcc -std=c17 -Wall -Wextra -pedantic -c -o geometry.o geometry.c
    gcc -o distance main.o geometry.o
    /usr/bin/x86_64-linux-gnu-ld.bfd: geometry.o: in function `point_distance':
    geometry.c:(.text+0x97): undefined reference to `sqrt'
    collect2: error: ld returned 1 exit status
    make: *** [Makefile:16: distance] Error 1

The message comes from the linker (Chapter 25), and names
`geometry.o`, the object file that calls `sqrt`.

**Common mistakes.**

- `-lm` in `CFLAGS`. The compile steps do not link, so it does nothing
  there, and the link step does not use `CFLAGS`.
- `-lm` before the object files: `$(CC) $(LDLIBS) -o $@ $^`. The
  linker looks in a library only for names that the files before it
  need, so the order matters.
- Only `geometry.o: geometry.h`. `main.c` uses `struct point` from the
  header, so a change to the struct must rebuild `main.o` too.
- Spaces instead of the tab before a recipe line.

## Problem 2 — Fix the Makefile

**Problem.** A `Makefile` with two bugs: one that stops `make`, and one
that only shows after a change to a header.

**How to think about it.** The first bug is reported with a line
number:

```bash
make
```

Output:

    Makefile:20: *** missing separator.  Stop.

Line 20 is the recipe of the pattern rule, and it starts with four
spaces. Replace them with a tab. Then the build works:

```bash
make
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -c -o main.o main.c
    gcc -std=c17 -Wall -Wextra -pedantic -c -o bar.o bar.c
    gcc -o chart main.o bar.o

```bash
./chart
```

Output:

            +--------------------+
    Ani     |#################   | 85
    Budi    |########            | 40
    Citra   |####################| 100
    Dewi    |#############       | 65
            +--------------------+

After `BAR_WIDTH` changes to 30:

```bash
make
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -c -o bar.o bar.c
    gcc -o chart main.o bar.o

```bash
./chart
```

Output:

            +--------------------+
    Ani     |#########################     | 85
    Budi    |############                  | 40
    Citra   |##############################| 100
    Dewi    |###################           | 65
            +--------------------+

The bars are 30 wide, the rulers still 20. Read what `make` did: it
compiled `bar.c` and not `main.c`. The rulers are printed by
`print_ruler` in `main.c`, which uses `BAR_WIDTH` too, but `main.o`
was compiled when it was still 20. Why did `make` not compile it?
Because no rule says that `main.o` depends on `bar.h`. Only
`bar.o: bar.h` is there.

**Worked solution.** Both bugs fixed, with the missing line added:

```makefile
# Homework 40, problem 2 -- solution.
# Bug 1: the recipe of the pattern rule started with four spaces, so
# make stopped with "missing separator". A recipe line starts with a
# tab.
# Bug 2: main.c includes bar.h and uses BAR_WIDTH, but only bar.o was
# listed as depending on bar.h. After a change to bar.h, make compiled
# bar.c again and linked the old main.o, so the rulers kept the old
# width. main.o: bar.h fixes it.
# Run make in this folder: cd exercises/40/homework/solutions/02-fix-makefile && make

CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -pedantic

.PHONY: all clean

all: chart

chart: main.o bar.o
	$(CC) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

main.o: bar.h
bar.o: bar.h

clean:
	rm -f chart *.o
```

With `BAR_WIDTH` changed from 20 to 30 after a build, both object
files are compiled:

```bash
make
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -c -o main.o main.c
    gcc -std=c17 -Wall -Wextra -pedantic -c -o bar.o bar.c
    gcc -o chart main.o bar.o

```bash
./chart
```

Output:

            +------------------------------+
    Ani     |#########################     | 85
    Budi    |############                  | 40
    Citra   |##############################| 100
    Dewi    |###################           | 65
            +------------------------------+

**Common mistakes.**

- Fixing the stale build with `make clean` and `make`. The chart is
  right afterwards, and the bug is still in the `Makefile`, waiting for
  the next change to `bar.h`.
- Fixing only the line that `make` reported. A `Makefile` that runs is
  not yet a `Makefile` that is right.
- Finding missing header lines by hand in a larger program. `-MMD -MP`
  (the Challenge) makes this kind of bug impossible.

## Problem 3 — Add a test target

**Problem.** Add a test program and a `test` target to a `Makefile`
that builds only the program.

**How to think about it.** Two rules are needed. One links
`test-text`, from the object files of the test, the module and the
check runner; the pattern rule already knows how to make each of them.
The other is `test`, which depends on `test-text` and runs it. Then the
small parts: `test` is a job, so it goes into `.PHONY`; `clean` removes
the new program; the new `.d` files go into the `-include` line.

**Worked solution.** `exercises/40/homework/solutions/03-add-test/Makefile`:

```makefile
# Homework 40, problem 3 -- solution.
# test-text gets a link rule like trim, from its own object files. test
# depends on test-text, so make builds it first, and runs it as the
# recipe. When a check fails, test-text exits with status 1, and make
# stops with "Error 1". test is a name, not a file, so it is .PHONY.
# Run make in this folder: cd exercises/40/homework/solutions/03-add-test && make test

CC = gcc
SANITIZE = -g -fsanitize=address
CFLAGS = -std=c17 -Wall -Wextra -pedantic -MMD -MP $(SANITIZE)

.PHONY: all test clean

all: trim

trim: main.o text.o
	$(CC) $(SANITIZE) -o $@ $^

test-text: test_text.o text.o check.o
	$(CC) $(SANITIZE) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

test: test-text
	./test-text

clean:
	rm -f trim test-text *.o *.d

-include main.d text.d test_text.d check.d
```

```bash
make test
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o test_text.o test_text.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o text.o text.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o check.o check.c
    gcc -g -fsanitize=address -o test-text test_text.o text.o check.o
    ./test-text
    All 7 checks passed.

To break `text_trim`, delete the loop that moves `end` back over the
spaces at the end:

```bash
make test
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o text.o text.c
    gcc -g -fsanitize=address -o test-text test_text.o text.o check.o
    ./test-text
    test_text.c:13: check failed: strcmp(both, "hi") == 0
    test_text.c:33: check failed: strcmp(one_padded, "x") == 0
    test_text.c:37: check failed: strcmp(inside, "a  b") == 0
    3 of 7 checks failed.
    make: *** [Makefile:26: test] Error 1

Only `text.c` was compiled again, and the three checks with spaces at
the end failed. `test-text` returned `EXIT_FAILURE`, so `make`
reported `Error 1` for line 26, the line `./test-text`.

**Common mistakes.**

- `test: test_text.c text.c check.c` with a `gcc` line that compiles
  all three. It works, but compiles everything every time, and the
  object files of the program and the test are not shared.
- Forgetting `.PHONY: test`. It works until a file named `test`
  appears, and then `make test` does nothing.
- A recipe line `test-text` without `./`. Programs named without a
  folder are looked for only in the system folders, not in the current
  folder, so `make` reports
  `make: test-text: No such file or directory` and `Error 127`.

## Problem 4 — Add clean

**Problem.** Add `clean`, then see what happens when a file of the same
name exists.

**How to think about it.** `clean` removes what `make` made: the
program and the object files. Nothing more: never `*.c`, and nothing
outside the folder. With `rm -f`, a missing file is no error, so
`make clean` works twice in a row.

Then the file named `clean`. Without `.PHONY`:

```bash
touch clean
make clean
```

Output:

    make: 'clean' is up to date.

`make` asks of every target whether it is out of date. The target
`clean` is now a file that exists, and it has no prerequisites that
could be newer, so it is up to date, and the recipe is not run. Nothing
was deleted.

**Worked solution.** `exercises/40/homework/solutions/04-add-clean/Makefile`:

```makefile
# Homework 40, problem 4 -- solution.
# clean has no prerequisites, so as long as no file named clean exists,
# make always runs its recipe. Once one exists, make sees a target that
# is up to date and does nothing: "make: 'clean' is up to date.".
# .PHONY tells make that all and clean are names of jobs, not files, so
# it runs them whatever files exist.
# Run make in this folder: cd exercises/40/homework/solutions/04-add-clean && make

CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -pedantic

.PHONY: all clean

all: stack

stack: main.o stack.o
	$(CC) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

main.o: stack.h
stack.o: stack.h

clean:
	rm -f stack *.o
```

```bash
make clean
```

Output:

    rm -f stack *.o

```bash
touch clean
make
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -c -o main.o main.c
    gcc -std=c17 -Wall -Wextra -pedantic -c -o stack.o stack.c
    gcc -o stack main.o stack.o

```bash
make clean
```

Output:

    rm -f stack *.o

```bash
rm clean
```

With `.PHONY`, `make` runs the recipe whatever files exist. `all` gets
the same treatment: a file named `all` would stop plain `make` from
building anything.

**Common mistakes.**

- `rm *.o stack` without `-f`. When the files are already gone, `rm`
  fails, and `make` reports an error for a job that has nothing left
  to do.
- `rm -f *`. It deletes the source files too.
- `.PHONY` for `stack` or `main.o`. Those are real files; marking them
  makes `make` rebuild them every time.

## Challenge — Automatic dependencies

**Problem.** A `Makefile` for `main.c` and three modules that lists no
header by hand.

**How to think about it.** First draw the includes:

    main.c   includes  rpn.h
    rpn.c    includes  parse.h  rpn.h  stack.h
    stack.c  includes  stack.h
    parse.c  includes  parse.h

`rpn.o` depends on three headers, `main.o` only on `rpn.h`. These
would be four lines written by hand, and one more each time `rpn.c`
starts using another module. With `-MMD -MP`, `gcc` writes them. The
`Makefile` needs `-MMD -MP` in `CFLAGS`, `-include` for the four `.d`
files, and `*.d` in `clean`.

**Worked solution.** `exercises/40/homework/solutions/05-auto-deps/Makefile`:

```makefile
# Homework 40, problem 5 -- solution.
# -MMD makes gcc write a .d file next to each object file, listing the
# headers it included; -MP adds an empty rule for each header, so that a
# deleted header does not stop make. -include reads the .d files, and
# the - lets the first make run before they exist. No header is listed
# by hand.
# Run make in this folder: cd exercises/40/homework/solutions/05-auto-deps && make

CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -pedantic -MMD -MP

.PHONY: all clean

all: rpn

rpn: main.o rpn.o stack.o parse.o
	$(CC) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f rpn *.o *.d

-include main.d rpn.d stack.d parse.d
```

```bash
make
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -c -o main.o main.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -c -o rpn.o rpn.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -c -o stack.o stack.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -c -o parse.o parse.c
    gcc -o rpn main.o rpn.o stack.o parse.o

```bash
cat rpn.d
```

Output:

    rpn.o: rpn.c parse.h rpn.h stack.h
    parse.h:
    rpn.h:
    stack.h:

```bash
printf '3 4 + 2 *\n10 3 /\n1 0 /\n2 +\n' | ./rpn
```

Output:

    14
    3
    rpn: line 3: cannot evaluate: [1 0 /]
    rpn: line 4: cannot evaluate: [2 +]

`rpn.d` is the line that would have been written by hand, and the
empty rules from `-MP`. Now the check from the problem:

```bash
touch stack.h
make -n
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -c -o rpn.o rpn.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -c -o stack.o stack.c
    gcc -o rpn main.o rpn.o stack.o parse.o

and after `make`, a change to `rpn.h`:

```bash
touch rpn.h
make -n
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -c -o main.o main.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -c -o rpn.o rpn.c
    gcc -o rpn main.o rpn.o stack.o parse.o

Each matches the drawing: exactly the files that include the changed
header.

**Common mistakes.**

- `include` without the `-`. The first `make`, before any `.d` file
  exists, stops with an error.
- Leaving out `-MP`. Everything works until a header is deleted; then
  the old `.d` file still names it, and `make` stops with
  `No rule to make target`.
- `*.d` missing from `clean`. Old `.d` files stay, and can name
  headers that no longer exist.
- Keeping the hand-written header lines as well. They do no harm, but
  they are what this problem removes, and they go stale.

## Done?

You can now write a `Makefile` with rules, variables and a pattern rule;
compile each file separately and let `make` decide what is out of date;
list header dependencies, by hand or with `-MMD -MP`; add `all`,
`clean` and `test` as `.PHONY` targets; run the tests from `make` and
let a failing test stop it; build with or without AddressSanitizer; and
look before running with `make -n`. The
[final project, the To-do Tool](project-07-todo-cli.html), puts all of
Part 8 together: files, arguments, error handling, tests and a
`Makefile`.
