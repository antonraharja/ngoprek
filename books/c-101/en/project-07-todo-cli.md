# Final project: To-do Tool

The last project of the book is a real command-line tool: `todo`, a
to-do list that lives in a text file. It uses all of Part 8: a file
read line by line and written back (Chapter 36), a command and options
from `argv` (Chapter 37), `parse_int`, messages on `stderr` and the
exit status (Chapter 38), unit tests and end-to-end tests (Chapter 39),
and a `Makefile` that builds and tests everything with one command
(Chapter 40). Inside, it is built from the tools of the earlier parts:
an opaque module around a growable array of structs (Parts 6 and 7),
split into headers and source files (Part 5).

## What you build

A program `todo` with five commands and a help option:

| Command | What it does |
|---|---|
| `add TEXT` | adds a task at the end of the list |
| `list` | shows every task with its number, and `[x]` for a done task |
| `done N` | marks task N as done |
| `remove N` | removes task N; the tasks after it move up by one number |
| `clear-done` | removes every done task |
| `--help` | shows the help |

The rules:

- Tasks are numbered from 1, in the order they were added. The numbers
  are positions in the list, not stored with the tasks: after
  `remove 1`, task 2 becomes task 1.
- The tasks are kept in `todo.txt` in the current folder, the folder
  you run `todo` from. The option `-f FILE`, before the command, uses
  another file. A file that does not exist yet is an empty list.
- The text of a task must not be empty and must not contain a line
  break. It is one argument, so text with spaces goes in quotes.
- Like the tools of Chapter 38, `todo` prints nothing when it works,
  except for `list` and `--help`. A `list` of an empty list prints
  nothing either.
- Every problem prints one line to `stderr` in the form
  `todo: what failed: reason`, and ends with `EXIT_FAILURE`. A mistake
  in how the tool was run also prints the usage line.

A session with the finished tool, in its folder:

```bash
make
```

Output:

    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o main.o main.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o task_list.o task_list.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o storage.o storage.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o read_line.o read_line.c
    gcc -std=c17 -Wall -Wextra -pedantic -MMD -MP -g -fsanitize=address -c -o parse.o parse.c
    gcc -g -fsanitize=address -o todo main.o task_list.o storage.o read_line.o parse.o 

```bash
./todo add "buy milk"
./todo add "call Arif"
./todo add "water the plants"
./todo list
```

Output:

      1 [ ] buy milk
      2 [ ] call Arif
      3 [ ] water the plants

```bash
./todo done 2
./todo list
```

Output:

      1 [ ] buy milk
      2 [x] call Arif
      3 [ ] water the plants

```bash
cat todo.txt
```

Output:

    todo|buy milk
    done|call Arif
    todo|water the plants

```bash
./todo remove 1
./todo list
```

Output:

      1 [x] call Arif
      2 [ ] water the plants

```bash
./todo add "pay the electricity bill"
./todo done 2
./todo clear-done
./todo list
```

Output:

      1 [ ] pay the electricity bill

Each run is a separate program: it loads `todo.txt`, does one command,
saves the file if the command changed the list, and ends. The list
survives between runs only because it is in the file.

And the mistakes:

```bash
./todo done 5
```

Output:

    todo: task 5: no such task

```bash
echo $?
```

Output:

    1

```bash
./todo done two
```

Output:

    todo: two: not a task number

```bash
./todo add buy bread
```

Output:

    todo: add: needs one argument, the text in quotes
    usage: ./todo [-f FILE] COMMAND [ARGUMENT]

```bash
./todo fly
```

Output:

    todo: fly: unknown command
    usage: ./todo [-f FILE] COMMAND [ARGUMENT]

```bash
./todo
```

Output:

    usage: ./todo [-f FILE] COMMAND [ARGUMENT]

`add buy bread` without quotes reaches the program as two arguments,
`buy` and `bread` (Chapter 37). The tool refuses it rather than guess
whether you meant one task or two.

The help, and a second list in another file:

```bash
./todo --help
```

Output:

    usage: ./todo [-f FILE] COMMAND [ARGUMENT]
    Keeps a to-do list in a text file.
    Commands:
      add TEXT     add a task; put TEXT in quotes
      list         show every task with its number
      done N       mark task N as done
      remove N     remove task N; the tasks after it move up
      clear-done   remove every done task
    Options:
      -f FILE      the task file (default: todo.txt in the current folder)
      --help       show this help

```bash
./todo -f work.txt add "send the report"
./todo -f work.txt list
```

Output:

      1 [ ] send the report

```bash
./todo list
```

Output:

      1 [ ] pay the electricity bill

## The task file

The file has one task per line: the state, `todo` or `done`, a `|`,
and the text. This is the record format of Chapter 36:

    todo|buy milk
    done|call Arif

The text is everything after the **first** `|`, so a task such as
`compare prices | Toko A` is stored and read back correctly. A line
break cannot be part of a text, because it ends the record; that is
why `add` refuses one. Lines that end with `"\r\n"`, from a Windows
editor, are read the same way, and empty lines are skipped.

You can open the file in VS Code and change it. If you break a line,
`todo` refuses to work with the file and says where the problem is,
as `path:line:` from Chapter 36:

```bash
./todo -f bad.txt list
```

Output:

    todo: bad.txt:2: state is not todo or done

## File layout

Both versions are in `projects/07-todo-cli/`, with the same files:

    starter/  and  finished/
        Makefile
        main.c
        task_list.h     task_list.c     test_task_list.c
        storage.h       storage.c       test_storage.c
        read_line.h     read_line.c
        parse.h         parse.c
        check.h         check.c
        run-tests.sh
        tests/

- **`task_list`**: the list of tasks, an opaque module in the style of
  Chapter 35. It knows nothing about files or the command line.
- **`storage`**: loading a list from a file and saving it to one.
- **`read_line`**: `read_line` of Chapter 36, which reads a line of any
  length, with the result enum of Chapter 38, so that a caller can
  tell the end of the file from a memory failure.
- **`parse`**: `parse_int` from Chapter 38, for the task number.
- **`main.c`**: reads the options and the command, prints the list and
  the messages, and decides the exit status.
- **`check`**: the test module of Chapter 39, unchanged.
- **`test_task_list.c`**, **`test_storage.c`**: unit tests for the two
  modules. **`run-tests.sh`** and **`tests/`**: end-to-end tests of the
  whole tool.

The `Makefile` is the one from Chapter 40, with the object files of
this project. In your `~/c-work` folder, go into the starter and build
it:

    cd projects/07-todo-cli/starter
    make
    ./todo list

`make` builds `todo`, `make test` builds and runs all the tests, and
`make clean` removes what `make` made. Everything is built with
`-g -fsanitize=address`, as in Chapter 40. `todo.txt` is created in the
folder you run `./todo` from, here the `starter/` folder.

### What is finished in the starter

The starter compiles without warnings and runs. All headers, `main.c`,
`read_line.c`, `parse.c`, the check module, the tests and the
`Makefile` are finished. The work is in two files:

- **[`task_list.c`](../projects/07-todo-cli/starter/task_list.c)**:
  `task_text_is_valid`, `task_list_add` (with two helpers you write
  above it, `grow` and `copy_string`), `task_list_mark_done`,
  `task_list_remove_at` and `task_list_clear_done`. The struct,
  `task_list_new`, `task_list_free`, `task_list_count` and
  `task_list_get` are written.
- **[`storage.c`](../projects/07-todo-cli/starter/storage.c)**:
  `storage_load` (with a helper `parse_record`) and `storage_save`.

Each unfinished function returns a failure value: `false`, `0`, or
`NULL` with a `TODO` message. So the tool stops at once:

```bash
./todo list
```

Output:

    todo: todo.txt: TODO: storage_load is not written yet

And `make test` shows how far you are. In the starter, the first test
program fails 48 of its 66 checks, and `make` stops there, because a
command in the recipe failed (Chapter 40):

```bash
make test
```

Output:

    ...
    ./test-task-list
    test_task_list.c:24: check failed: task_text_is_valid("buy milk")
    test_task_list.c:25: check failed: task_text_is_valid(" ")
    test_task_list.c:26: check failed: task_text_is_valid("a|b")
    test_task_list.c:52: check failed: task_list_add(list, text, false)
    ...
    test_task_list.c:151: check failed: task_is(list, 99, "task 99", false)
    48 of 66 checks failed.
    make: *** [Makefile:30: test] Error 1

When `task_list.c` is done, `make test` gets one step further and runs
`./test-storage`, which then fails 12 of its 30 checks, until
`storage.c` is done too. Your job is to make `make test` end with
`All tests passed.`

## The plan

Before writing code, the design decisions, and why.

**Who does what.** `main.c` is the only file that knows about `argv`
and the only one that prints. `task_list` and `storage` take and return
values. That split is what makes them testable (Chapter 39): a test
calls `task_list_remove_at` directly and checks the result, with no
command line and no output to compare. The flow of one run, in `main`:

```c
    char error[ERROR_SIZE] = "";
    struct task_list *list = storage_load(path, error, sizeof error);
    if (list == NULL) {
        fprintf(stderr, "todo: %s\n", error);
        return EXIT_FAILURE;
    }

    bool changed = false;
    bool ok = run_command(list, argv[0], argv[i], &argv[i + 1], argc - i - 1, &changed);
    if (ok && changed && !storage_save(path, list, error, sizeof error)) {
        fprintf(stderr, "todo: %s\n", error);
        ok = false;
    }

    task_list_free(list);
```

`&argv[i + 1]` is the array of arguments after the command, and
`argc - i - 1` how many there are (Chapter 27: an array parameter is a
pointer to its first element). `list` and a failed `done` do not
change the list, so they do not write the file.

**Task numbers are positions.** A task could carry an `id` that never
changes, but then `remove` leaves gaps (1, 2, 4), and the file has to
store the id, and `add` has to find the highest one. With positions,
task N is `tasks[N - 1]`, the file stores only state and text, and the
numbers on the screen are always 1, 2, 3. The price: a number is only
valid until the next `remove` or `clear-done`, so run `list` again
before using the numbers. For a list that one person edits by hand,
that is the better trade.

**`struct task_list` is opaque, `struct task` is not.** As in the
Inventory project: the list owns memory and has rules, so only
`task_list.c` can change it; `main.c` needs both members of a task to
print it, so `struct task` is in the header, and the functions hand out
`const struct task *`.

```c
struct task {
    bool done;
    char *text;
};

struct task_list;
```

**The modules do not print, and storage has many ways to fail.** A
failed load can be a missing permission, a bad line 3, or no memory,
and the user needs to know which. `storage_load` and `storage_save`
take a buffer `char *error, size_t error_size` and write the message
into it with `snprintf`, for example `todo.txt:3: empty task text`.
`main.c` prints it after `todo: `. A test can compare the message with
`strcmp`, which it could not do with a message printed to `stderr`.

**A bad line stops the load.** Chapter 36's `load_items` reported a
bad line and skipped it. That is fine for a program that only reads.
`todo` writes the list back after every change, and a skipped line is
not in the list, so the next `add` would delete it from the file
without a word. Stopping, with the line number, leaves the file as it
is until you fix it.

**Saving goes through a temporary file.** `fopen(path, "w")` empties
the file at once. If anything goes wrong after that, the disk is full,
the program crashes, the computer loses power, the old list is gone and
the new one is half written. So `storage_save` writes the whole list to
a second file, `path` with `.tmp` added (`todo.txt.tmp`), checks every
`fprintf` and the `fclose` (Chapter 36: the last buffered lines are
written by `fclose`), and only then puts the new file in place of the
old one with `rename` from `<stdio.h>`:

```c
    if (rename(temp_path, path) != 0) {
        snprintf(error, error_size, "%s: %s", path, strerror(errno));
        goto cleanup;
    }
```

`rename(old, new)` gives the file `old` the name `new` and returns 0
when it works. On Linux, when `new` exists already, it is replaced in
one step: any program that opens `todo.txt` sees either the old file or
the new one, never a half-written one. (The C standard leaves the case
of an existing `new` to the system; Linux and other POSIX systems
replace it.) When a step fails, `storage_save` deletes the temporary
file with `remove(temp_path)`, also from `<stdio.h>`, and `todo.txt`
is untouched. Both files are in the same folder, which matters:
`rename` cannot move a file to another disk.

One way to make a save fail is a folder that does not exist:

```bash
./todo -f no-such-folder/todo.txt add "x"
```

Output:

    todo: no-such-folder/todo.txt.tmp: No such file or directory

## Step by step

Read [`task_list.h`](../projects/07-todo-cli/starter/task_list.h) and
[`storage.h`](../projects/07-todo-cli/starter/storage.h) first: they
describe every function exactly, and the tests check what the comments promise. Then work in
this order, running `make test` after each function.

### 1. `task_list.c`

- **`task_text_is_valid`**: not empty (`text[0] != '\0'`), and
  `strchr` (Chapter 28) finds neither `'\n'` nor `'\r'`.
- **`copy_string`** is the one from Chapter 29, and **`grow`** is the
  `grow` of the Inventory project with `struct task`: 4 at first, then
  twice as many, `realloc` into `bigger`.
- **`task_list_add`**: grow when `count == capacity`, then copy the
  text, then fill `tasks[count]` and count it. If either step fails,
  return `false` with nothing changed.
- **`task_list_mark_done`** and **`task_list_remove_at`** check
  `index >= list->count` first and return `false` then. Remove frees
  the text, then moves each later task one place down with struct
  assignment, the loop of Chapter 23, as in `inventory_remove`.
- **`task_list_clear_done`** removes several tasks in one pass, without
  calling `task_list_remove_at` for each one. It walks the tasks with
  `i` and keeps a second index, `kept`, where the next task that stays
  goes:

  ```c
  size_t kept = 0;
  for (size_t i = 0; i < list->count; i++) {
      if (list->tasks[i].done) {
          free(list->tasks[i].text);
      } else {
          list->tasks[kept] = list->tasks[i];
          kept++;
      }
  }
  ```

  At the end, `count - kept` tasks were removed, and `kept` is the new
  count. Trace it by hand (Chapter 4) on `x a x b` (x = done) before
  you trust it.

When `./test-task-list` says `All 66 checks passed.` with no report
from AddressSanitizer, go on.

### 2. `storage_load`

- **`parse_record(char *line, bool *done, char **text)`** returns
  `NULL` for a good line, or a short description of what is wrong.
  Find the `|` with `strchr`; no `|` is the problem
  `"no '|' between state and text"`. Write `'\0'` over the `|`: now
  `line` is the state alone, and `bar + 1` is the text. Compare the
  state with `"todo"` and `"done"` (otherwise
  `"state is not todo or done"`), and refuse an empty text
  (`"empty task text"`). The exact texts are in `test_storage.c`.
- **`storage_load`** holds three resources: the list, the open file,
  and the current line. That is the case for one exit path with
  `goto cleanup` (Chapter 38). Set all three to `NULL` first. Then:
  - make the list with `task_list_new`;
  - `fopen(path, "r")`; when it fails and `errno == ENOENT`, the file
    does not exist yet, which is a success with an empty list
    (Chapter 36's solutions page did the same check); any other error
    is `"%s: %s"` with `path` and `strerror(errno)`;
  - read with `read_line(in, &line)` until it returns `READ_END`;
    count every line, empty ones too, so the line numbers match what
    the user sees in the editor; skip an empty line; give the others
    to `parse_record` and `task_list_add`; free each line after use
    and set `line` back to `NULL`, so `cleanup` does not free it twice;
  - after the loop, `ferror(in)` tells a read error from the end of the
    file;
  - at `cleanup:`, free the line, close the file, and on failure free
    the list and return `NULL`.

### 3. `storage_save`

- Build the temporary name in a block from `malloc`:
  `strlen(path) + sizeof ".tmp"` bytes. `sizeof ".tmp"` is 5, the four
  letters and the `'\0'`, so the size is exact. Then
  `snprintf(temp_path, size, "%s.tmp", path)`.
- Open it with `"w"`, write each task as `"%s|%s\n"` with `"todo"` or
  `"done"`, and check that `fprintf` did not return a negative number.
- Check `fclose`. Set `out` to `NULL` right after the call, whether it
  worked or not, so that `cleanup` does not close it again.
- `rename`, as above.
- At `cleanup:`, close `out` if it is still open, `remove` the
  temporary file on failure, and free the name.

### 4. `main.c`

[`main.c`](../projects/07-todo-cli/finished/main.c) is finished; read
it once the modules work. The option loop
is the one of `repeat` in Chapter 37. `run_command` checks the number
of arguments for each command with `check_arguments`, and turns a task
number into an index with `task_index`, which uses `parse_int` and
then checks the range. `parse_int` accepts `" 1"`, with a space in
front (Chapter 38), and refuses `1x`, `1.5` and a number too large for
an `int`. A number below 1 or above the count is `no such task`.

## Testing

`make test` runs three things, in order, and stops at the first that
fails:

```bash
make test
```

Output:

    ...
    ./test-task-list
    All 66 checks passed.
    ./test-storage
    All 40 checks passed.
    bash run-tests.sh
    pass: add-list
    pass: bad-file
    pass: bad-numbers
    pass: clear-done
    pass: crlf
    pass: done
    pass: no-file
    pass: remove
    pass: text
    pass: usage
    All tests passed.

- **`test_task_list.c`** checks the list module: valid and invalid
  texts, an empty list, the order after `add`, `done` twice, removing
  the first, the middle, the last and the only task, `clear-done` with
  some, none and all done, and 100 tasks so that the array grows
  several times.
- **`test_storage.c`** writes small files and loads them: a missing
  file, `"\r\n"` line ends, an empty line, a `|` in the text, a last
  line without `"\n"`, each kind of bad line with its exact message, a
  save followed by a load, the saved bytes, that no `.tmp` file is left
  behind, and a save that fails. It writes `test-storage.txt` in the
  current folder and removes it at the end.
- **`run-tests.sh`** tests the whole tool, from the outside, in the
  style of Chapter 39. Because `todo` takes its input from arguments and
  a file, not from `stdin`, each `tests/NAME-input.txt` holds commands,
  one per line, without the program name:

      add "buy milk"
      add "call Arif"
      done 2
      list
      done 2
      done 3
      list

  The script runs each line as `./todo -f test-todo.txt LINE` and
  collects the command, its output and messages, and its exit status;
  at the end it adds the task file as it is then. That is compared
  with `tests/NAME-expected.txt`:

      $ todo add "buy milk"
      exit status 0
      $ todo add "call Arif"
      exit status 0
      $ todo done 2
      exit status 0
      $ todo list
        1 [ ] buy milk
        2 [x] call Arif
      exit status 0
      $ todo done 2
      exit status 0
      $ todo done 3
      todo: task 3: no such task
      exit status 1
      $ todo list
        1 [ ] buy milk
        2 [x] call Arif
      exit status 0
      --- test-todo.txt
      todo|buy milk
      done|call Arif

  When there is a `tests/NAME-data.txt`, the task file starts as a copy
  of it; that is how `crlf` and `bad-file` start from a file with
  Windows line ends, or with a broken line. The new part of the script
  is this loop:

  ```bash
  while IFS= read -r command; do
      echo "\$ todo $command"
      eval "./todo -f $data $command" 2>&1
      echo "exit status $?"
  done < "$input" > actual.txt
  ```

  `read -r command` reads one line of the input file into `command`
  (`IFS=` and `-r` keep spaces and backslashes as they are). `eval`
  runs a line as if it had been typed in the shell, so the quotes in
  `add "buy milk"` group the words exactly as on the command line.

Since everything is built with AddressSanitizer, every test also checks
memory. Leave out the `free` of the text in `task_list_remove_at`, and
every check still passes, but the run does not:

```bash
make test
```

Output:

    ...
    ./test-task-list
    All 66 checks passed.

    =================================================================
    ==322559==ERROR: LeakSanitizer: detected memory leaks
    ...
    SUMMARY: AddressSanitizer: 8 byte(s) leaked in 4 allocation(s).
    make: *** [Makefile:30: test] Error 1

The leak changes the exit status of `test-task-list` to 1 (Chapter 30),
and `make` stops. In `run-tests.sh` the same leak would show as
`exit status 1` where the expected file says 0.

Then use the tool for real, as in the session above. Try the cases
that the tests cannot see: open `todo.txt` in VS Code, break a line,
and run `./todo list`; make the folder read-only with `chmod a-w .`
and try an `add` (put it back with `chmod u+w .`).

::: note
For a `todo` to keep and use every day, build it without
AddressSanitizer, as Chapter 40 showed: `make clean`, then
`make SANITIZE=`. The program is smaller and starts faster. Wherever
you run it from, it uses the `todo.txt` of the current folder, or the
file you name with `-f`.
:::

## A stretch (optional)

- **Undo.** Add `undone N`, which marks a done task as not done. It
  needs a function in the module: write its comment and prototype in
  `task_list.h` and its tests first.
- **Edit.** Add `edit N TEXT`, which changes the text of a task, with
  the same check as `add`. The new text must be copied before the old
  one is freed (Chapter 32).
- **Filter.** Add `list --todo`, which shows only the tasks not done
  yet, with their real numbers.
- **Priorities.** Give each task a priority, `high` or `normal`, as a
  third field in the file: `todo|high|buy milk`. Old files with two
  fields should still load. Write the test cases for both formats
  before you change `parse_record`.

None of these is required to finish the project.

## What the book covered

This is the last page of C 101. Looking back over the eight parts:

- **Part 1, before you write code**: what a program is, solving a
  problem on paper and drawing it as a flowchart, the three building
  blocks (sequence, decision, repetition), tracing a program by hand,
  naming things and breaking a problem into steps.
- **Part 2, getting started**: WSL2 with Ubuntu, GCC and VS Code; the
  first program; comments; `printf` and its formats; reading the
  compiler's errors and warnings instead of fearing them.
- **Part 3, the basics**: variables and types, integer and floating
  point math, characters and strings as arrays of `char` ending in
  `'\0'`, working with text, and reading input with `fgets`.
- **Part 4, decisions and repeating**: `if`, `else` and `switch`,
  boolean logic, `while`, `for` and `do ... while`, nested loops, and
  the common loop patterns: count, sum, find, the largest, validate.
- **Part 5, functions and arrays**: functions with parameters and
  return values, arrays and the size that travels with them, scope and
  lifetime, and splitting a program into headers and source files.
- **Part 6, pointers and memory**: addresses and pointers, how arrays
  and strings are pointers in disguise, `malloc`, `realloc` and `free`,
  and finding memory bugs with AddressSanitizer.
- **Part 7, structs**: structs and pointers to them, `enum`, `typedef`
  and `union`, linked lists, and designing a module with an opaque type
  and an interface that says who owns what.
- **Part 8, command-line tools**: files, command-line arguments,
  handling every error and reporting it the way tools do, testing with
  unit tests and end-to-end tests, and building with `make`.

The To-do Tool uses something from every part: it was planned before it
was written (Part 1), and every one of its functions is made of
sequence, decisions and loops, on strings, structs and memory that it
manages itself.

## Where to go next

You can now write small command-line tools in C on your own. A few
directions from here:

- **Read more about C.** *The C Programming Language* by Brian
  Kernighan and Dennis Ritchie, known as K&R, is the classic book by
  the authors of C. Its second edition is from 1988 and describes the
  C of that time, without `bool`, `//` comments or declarations in the
  middle of a block, but its examples and exercises are still
  excellent practice. *Modern C* by Jens Gustedt covers the current
  standards and goes deeper into the language than this book did.
- **Use the reference.** The C pages of cppreference.com
  (`https://en.cppreference.com/w/c`) describe every standard library
  function: its parameters, its return value, and what it does on
  failure. In Ubuntu, `sudo apt install manpages-dev` installs the
  manual pages of the library functions, and `man 3 fopen` shows the
  one for `fopen` right in the terminal.
- **Build small tools.** Pick something you would use yourself, keep it
  small, and give it tests and a `Makefile` from the start. Some ideas:
  - `wc`, `head`, `tail` or `uniq`: copies of standard tools, whose
    real versions you can compare your output against;
  - a `grep` for fixed text, with `-i` for ignoring case and `-n` for
    line numbers;
  - a hex dump that prints the bytes of any file in hexadecimal;
  - a tool that sums or averages one column of a CSV file;
  - a flashcard quiz that reads questions and answers from a file and
    remembers which ones you got wrong;
  - a calculator for expressions such as `2 * (3 + 4)`.
- **Read other people's C.** Small, well-known programs are a good
  start: the source of the tools you use in the terminal is public. You
  will see the patterns of this book everywhere: checked calls,
  `goto cleanup`, opaque types, and a `Makefile` next to the code.

## Done?

When `make test` ends with `All tests passed.`, and your `todo` keeps
your tasks from one run to the next, the project is complete, and so
is C 101.
