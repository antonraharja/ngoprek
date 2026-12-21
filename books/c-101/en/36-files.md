# 36. Files

Every program so far lost its data when it ended. Input came from the
keyboard or, in project 5, from a file sent in with `<`; output went to
the screen. A **file** keeps data between runs: a program can save a
list today and load it again tomorrow, and it can read text that
another program or an editor wrote.

This chapter starts Part 8, about writing command-line tools, and
covers:

1. Streams and the `FILE *` type.
2. Opening a file with `fopen`, writing with `fprintf`, closing with
   `fclose`.
3. What to do when `fopen` fails: `NULL`, `errno`, `perror`, and error
   messages on `stderr`.
4. Reading a file line by line, and lines that end with `"\r\n"`.
5. Why closing matters: buffered output.
6. The modes `"r"`, `"w"` and `"a"`.
7. Where a program looks for a file, and `<`, `>` compared with
   `fopen`.
8. Reading a whole file into memory.
9. Records: saving and loading an array of structs.

The examples are in `exercises/36/`.

## Streams and `FILE *`

You have used three files all along without opening them. `stdin`,
`stdout` and `stderr` are **streams**: values of type `FILE *` that
`<stdio.h>` sets up before `main` starts. `fgets(line, sizeof line,
stdin)` in Chapter 15 already named its stream. `FILE` is the struct
type that Chapter 33 found behind a typedef. It is the opaque type of
Chapter 35: a program never looks inside it and only passes the
pointer to library functions.

A file on disk works the same way: `fopen` gives you a `FILE *` for it,
the functions you know read or write through that pointer, and
`fclose` ends the work: the constructor and destructor of Chapter 35. Most of them have a form that takes the stream
as a parameter:

| Keyboard and screen | Any stream |
|---|---|
| `printf(format, ...)` | `fprintf(stream, format, ...)` |
| `puts(text)` (adds `'\n'`) | `fputs(text, stream)` (adds nothing) |
| `putchar(c)` | `fputc(c, stream)` |
| `getchar()` | `fgetc(stream)` |
| `fgets(line, size, stdin)` | `fgets(line, size, stream)` |

`printf(...)` is `fprintf(stdout, ...)`, and `getchar()` is
`fgetc(stdin)`.

## Writing a file

This is `exercises/36/01-write-file.c`:

```c
// Chapter 36 example: write a file. fopen with "w" creates the file, or
// empties it when it already exists; fputs and fprintf write to it the
// way puts and printf write to the screen; fclose finishes the file.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o write-file exercises/36/01-write-file.c
// Run:     ./write-file

#include <stdio.h>

int main(void) {
    const char *names[3] = {"Ana", "Budi", "Keiko"};
    const int scores[3] = {82, 75, 91};

    FILE *out = fopen("scores.txt", "w");
    if (out == NULL) {
        perror("scores.txt");
        return 1;
    }

    fputs("Name   Score\n", out);
    for (size_t i = 0; i < 3; i++) {
        fprintf(out, "%-6s %5d\n", names[i], scores[i]);
    }

    if (fclose(out) == EOF) {
        perror("scores.txt");
        return 1;
    }
    printf("Wrote 3 scores to scores.txt.\n");
    return 0;
}
```

Output:

    Wrote 3 scores to scores.txt.

The scores are not on the screen. They are in a new file, `scores.txt`,
in the folder you ran the program from:

```bash
cat scores.txt
```

Output:

    Name   Score
    Ana       82
    Budi      75
    Keiko     91

- **`FILE *out = fopen("scores.txt", "w");`** opens the file named by
  the first string, in the **mode** given by the second. `"w"` is for
  writing: the file is created if it does not exist, and **emptied** if
  it does. Run the program twice and `scores.txt` still holds one
  table, not two.
- **`if (out == NULL)`**: `fopen` returns `NULL` when it cannot open the
  file. The next section is about this check; every `fopen` in this
  book has one.
- **`fputs("Name   Score\n", out);`** writes a string. Unlike `puts`, it
  does not add a `'\n'`, so the string carries its own.
- **`fprintf(out, "%-6s %5d\n", ...)`** is `printf` with the stream
  first. Every format of Chapter 9 works the same.
- **`fclose(out)`** finishes the file and gives the `FILE` back to the
  library. After it, `out` must not be used. `fclose` returns `EOF`
  when the last writes failed, for example because the disk is full;
  for a file you wrote, check it. The section on buffers below shows
  why the last writes happen at `fclose`.

## When `fopen` fails

`fopen` fails for many reasons: the file does not exist, the folder
does not exist, you have no permission. This is
`exercises/36/02-open-error.c`:

```c
// Chapter 36 example: what fopen does when it cannot open a file. It
// returns NULL and stores an error number in errno; strerror turns the
// number into text, and perror prints that text to stderr after a
// prefix of your choice.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o open-error exercises/36/02-open-error.c
// Run:     ./open-error

#include <errno.h>
#include <stdio.h>
#include <string.h>

// Tries to open path with mode and reports what happened. A file that
// opens is closed again at once.
void try_open(const char *path, const char *mode) {
    FILE *f = fopen(path, mode);
    if (f == NULL) {
        int error = errno;      // save it: the next call may change errno
        fprintf(stderr, "fopen(\"%s\", \"%s\"): errno %d, %s\n",
                path, mode, error, strerror(error));
        return;
    }
    printf("fopen(\"%s\", \"%s\"): opened\n", path, mode);
    fclose(f);
}

int main(void) {
    try_open("exercises/36/poem.txt", "r");
    try_open("missing.txt", "r");
    try_open("no-such-folder/notes.txt", "w");
    try_open("/etc/shadow", "r");

    FILE *in = fopen("missing.txt", "r");
    if (in == NULL) {
        perror("missing.txt");
        return 1;
    }
    fclose(in);
    return 0;
}
```

Output:

    fopen("exercises/36/poem.txt", "r"): opened
    fopen("missing.txt", "r"): errno 2, No such file or directory
    fopen("no-such-folder/notes.txt", "w"): errno 2, No such file or directory
    fopen("/etc/shadow", "r"): errno 13, Permission denied
    missing.txt: No such file or directory

- **`errno`**, from `<errno.h>`, is an `int` that library functions set
  when they fail. Each number is one reason; `<errno.h>` names them,
  such as `ENOENT` (2, "no such entry") and `EACCES` (13, permission
  denied). `"w"` creates a file, but not the folders above it, so
  `no-such-folder/notes.txt` fails with the same `ENOENT`.
  `/etc/shadow` exists, but only the system administrator may read it.
- **`errno` is only meaningful right after a failure.** A call that
  succeeds may still change it, so `try_open` copies it into `error`
  before it calls anything else.
- **`strerror(error)`**, from `<string.h>`, returns the text for an
  error number.
- **`perror("missing.txt")`** prints its argument, `": "`, and the text
  for the current `errno`, on **`stderr`**. It is the short way, and
  the usual pattern for the rest of this book is:

  ```c
  FILE *in = fopen(path, "r");
  if (in == NULL) {
      perror(path);
      return 1;
  }
  ```

  The path is the best prefix: the message then says which file failed
  and why. The program ends with 1, the "it did not work" status of
  Chapter 18.

Without the check, the program goes on with a `NULL` stream, and the
first `fgets` on it crashes:

    Segmentation fault (core dumped)

Chapter 38 is about errors in general: more of `errno`, and how a
function reports failure to its caller.

### `stdout` and `stderr`

`stderr`, **standard error**, is the third stream. Results go to
`stdout`; messages about problems go to `stderr`, with
`fprintf(stderr, ...)` or `perror`. In the terminal both appear in the
same window, so they look alike. The difference shows when the output
goes somewhere else. `>` sends `stdout` to a file, and `stderr` still
reaches the screen:

```bash
./open-error > /dev/null
```

Output:

    fopen("missing.txt", "r"): errno 2, No such file or directory
    fopen("no-such-folder/notes.txt", "w"): errno 2, No such file or directory
    fopen("/etc/shadow", "r"): errno 13, Permission denied
    missing.txt: No such file or directory

`/dev/null` is a file that throws away everything written to it, so the
one line on `stdout` is gone. `2>` sends `stderr` to a file instead:

```bash
./open-error 2> errors.txt
```

Output:

    fopen("exercises/36/poem.txt", "r"): opened

When someone saves a program's results with `>`, error messages that
went to `stdout` would end up in the results, unseen. So from this
chapter on, error messages go to `stderr`; `puts("Not enough memory.")`
of the earlier chapters becomes `fprintf(stderr, "Not enough memory.\n")`.

## Reading a file line by line

Chapter 18 read lines from the keyboard until the end of input and said
that files are read with the same loop. This is
`exercises/36/03-read-lines.c`, which reads `exercises/36/poem.txt`:

```c
// Chapter 36 example: read a file line by line. The loop is the one of
// Chapter 18; only the stream changes, from stdin to the opened file.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-lines exercises/36/03-read-lines.c
// Run:     ./read-lines

#include <stdio.h>
#include <string.h>

int main(void) {
    const char *path = "exercises/36/poem.txt";
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        perror(path);
        return 1;
    }

    char line[100] = "";
    int number = 0;
    while (fgets(line, sizeof line, in) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        number++;
        printf("%2d: %s\n", number, line);
    }

    fclose(in);
    printf("%d lines\n", number);
    return 0;
}
```

Output:

     1: Rain on the tin roof,
     2: a kettle starts to sing,
     3: the cat goes to the window
     4: to watch the water bring
     5: small rivers down the glass.
     6: 
     7: By noon the street is dry,
     8: and only the puddles keep
     9: a small piece of the sky.
    9 lines

- **`fopen(path, "r")`** opens for reading. The file must exist.
- **The loop is Chapter 18's**, with `in` where `stdin` was. A file has
  a real end, so `fgets` returns `NULL` after the last line without
  anyone pressing Ctrl+D. Line 6 is empty: `fgets` reads just `"\n"`,
  and the program prints an empty text.
- **A line longer than the buffer** comes in pieces, as in Chapter 18:
  `fgets` stops when `line` is full, and the next call goes on in the
  same line. For lines of any length, `read_line` of Chapter 29 can
  read from a file too; the challenge of this chapter changes it.
- **`fgets` returns `NULL` at the end of the file and also when reading
  fails**, which is rare for a file on disk. `ferror(in)` tells the two
  apart; Chapter 38 uses it.
- **`fclose(in)`** also for a file that was only read. A program can
  have only a limited number of files open at the same time
  (`ulimit -n` in the terminal shows the limit), and a long-running
  program that never closes runs out.

::: try-this
Change `path` in `exercises/36/03-read-lines.c` to
`"exercises/36/01-write-file.c"`, so the program prints its own source
code with line numbers. Then change `line[100]` to `line[10]` and see
how the long lines come in pieces.
:::

## Lines from Windows editors

Linux ends each line of a text file with one character, `'\n'`.
Windows ends it with two, `'\r'` and `'\n'`, written `"\r\n"`
("carriage return, line feed", from typewriters). A file made with a
Windows program and copied into `~/c-work`, or saved by an editor set
to Windows line endings, has a `'\r'` before every `'\n'`, and the
strip of Chapter 15 removes only the `'\n'`. This is
`exercises/36/04-crlf.c`:

```c
// Chapter 36 example: a file with Windows line endings. Each line ends
// with "\r\n", so stripping only '\n' leaves a '\r' at the end of the
// line, and the line no longer equals "Ana". strcspn with "\r\n" stops
// at whichever of the two comes first.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o crlf exercises/36/04-crlf.c
// Run:     ./crlf

#include <stdio.h>
#include <string.h>

// Reads the first line of path and strips it at the first character
// from strip. Prints its length, its last character and whether it
// equals "Ana".
void check_first_line(const char *path, const char *strip, const char *label) {
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        perror(path);
        return;
    }
    char line[50] = "";
    if (fgets(line, sizeof line, in) != NULL) {
        line[strcspn(line, strip)] = '\0';
        size_t length = strlen(line);
        printf("%s length %zu, last character code %d, equals \"Ana\": %d\n",
               label, length, line[length - 1], strcmp(line, "Ana") == 0);
    }
    fclose(in);
}

int main(void) {
    FILE *out = fopen("crlf.txt", "w");
    if (out == NULL) {
        perror("crlf.txt");
        return 1;
    }
    fputs("Ana\r\nBudi\r\n", out);      // what a Windows editor may save
    fclose(out);

    check_first_line("crlf.txt", "\n", "strip \"\\n\":  ");
    check_first_line("crlf.txt", "\r\n", "strip \"\\r\\n\":");
    return 0;
}
```

Output:

    strip "\n":   length 4, last character code 13, equals "Ana": 0
    strip "\r\n": length 3, last character code 97, equals "Ana": 1

With only `'\n'` stripped, the line is `"Ana\r"`: four characters, the
last with code 13. It prints like `Ana`, because `'\r'` moves the
cursor back to the start of the line, but `strcmp` sees the difference,
and a search for `Ana` fails without a visible reason. `cat -A` shows
the hidden characters: `^M` is `'\r'`, and `$` marks the end of a line.

```bash
cat -A crlf.txt
```

Output:

    Ana^M$
    Budi^M$

**`line[strcspn(line, "\r\n")] = '\0';`** fixes it. `strcspn` returns
the position of the first character that is in its second string, so
it stops at the `'\r'` when there is one and at the `'\n'` otherwise.
For a line from Linux it does exactly what the old strip did. From now
on, this book strips lines with `"\r\n"`.

VS Code shows `LF` or `CRLF` at the right of its status bar for the open
file; click it to change the line endings of that file.

## Why `fclose` matters: buffers

Writing to a disk is slow compared with writing to memory, so `fprintf`
does not go to the disk each time. The `FILE` struct has a **buffer**, a
block of a few thousand bytes, and writes collect there; the library
sends them to the file when the buffer is full, when you call
**`fflush(stream)`**, or at `fclose`. This is
`exercises/36/05-buffer.c`, which looks at the file from outside while
it writes:

```c
// Chapter 36 example: output to a file waits in a buffer in memory and
// reaches the file in larger pieces. fflush sends what is waiting;
// fclose sends it and closes the file. count_bytes opens the file a
// second time to see what is really in it.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o buffer exercises/36/05-buffer.c
// Run:     ./buffer

#include <stdio.h>

// Returns the number of bytes in the file, or -1 if it cannot be opened.
long long count_bytes(const char *path) {
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        return -1;
    }
    long long count = 0;
    while (fgetc(in) != EOF) {
        count++;
    }
    fclose(in);
    return count;
}

int main(void) {
    const char *path = "buffer.txt";
    FILE *out = fopen(path, "w");
    if (out == NULL) {
        perror(path);
        return 1;
    }

    fprintf(out, "First line.\n");
    printf("After fprintf: %lld bytes in the file\n", count_bytes(path));

    fflush(out);
    printf("After fflush:  %lld bytes in the file\n", count_bytes(path));

    fprintf(out, "Second line.\n");
    printf("After fprintf: %lld bytes in the file\n", count_bytes(path));

    fclose(out);
    printf("After fclose:  %lld bytes in the file\n", count_bytes(path));
    return 0;
}
```

Output:

    After fprintf: 0 bytes in the file
    After fflush:  12 bytes in the file
    After fprintf: 12 bytes in the file
    After fclose:  25 bytes in the file

After the first `fprintf`, the file is still empty: the 12 bytes of
`"First line.\n"` are in the buffer. `fflush` sends them. The second
line waits in the buffer again until `fclose`.

When `main` returns, the library flushes and closes every file still
open, so a short program that forgets `fclose` usually loses nothing.
But a program that crashes loses whatever was in its buffers, and a
program that keeps running holds its data back from everyone else who
reads the file. Close each file when you are done with it, and check
the result of `fclose` for files you wrote: a write that could not
happen is reported there.

The screen has buffers too. `stdout` to the terminal is sent at each
`'\n'`, and `stderr` is not buffered at all, so error messages appear
at once. When `stdout` goes to a file or a pipe, it is sent in large
blocks; then the lines of `stdout` and `stderr` can come out in a
different order than in the terminal.

## Modes

The second argument of `fopen`:

| Mode | Opens for | If the file exists | If it does not |
|---|---|---|---|
| `"r"` | reading | reads from the start | fails, `ENOENT` |
| `"w"` | writing | empties it | creates it |
| `"a"` | appending | writes go to the end | creates it |

There are also `"r+"`, `"w+"` and `"a+"`, which open for reading and
writing together. They are for programs that change a file in place,
which this book does not do; it reads the whole file, changes the data
in memory, and writes a new file.

A `b` in the mode, as in `"rb"` or `"wb"`, means **binary**: the bytes
are read and written exactly as they are. On Windows C libraries, the
text modes turn `"\r\n"` into `'\n'` when reading and back when writing,
and `b` turns that off. On Linux there is no difference: `"rb"` is
`"r"`. You will see `b` in code that is meant to run on both systems.

`"a"` is for a file that grows, like a log. This is
`exercises/36/06-append.c`:

```c
// Chapter 36 example: add to the end of a file with mode "a". The
// program counts the lines already in runs.txt (a file that does not
// exist yet has none), then appends one more. Run it several times.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o append exercises/36/06-append.c
// Run:     ./append

#include <stdio.h>

// Returns the number of lines in path; 0 when it cannot be opened.
int count_lines(const char *path) {
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        return 0;
    }
    int lines = 0;
    int c = fgetc(in);
    while (c != EOF) {
        if (c == '\n') {
            lines++;
        }
        c = fgetc(in);
    }
    fclose(in);
    return lines;
}

int main(void) {
    const char *path = "runs.txt";
    int run = count_lines(path) + 1;

    FILE *out = fopen(path, "a");
    if (out == NULL) {
        perror(path);
        return 1;
    }
    fprintf(out, "Run %d\n", run);
    if (fclose(out) == EOF) {
        perror(path);
        return 1;
    }

    printf("This is run %d.\n", run);
    return 0;
}
```

Three runs:

```bash
./append
```

Output:

    This is run 1.

```bash
./append
```

Output:

    This is run 2.

```bash
./append
```

Output:

    This is run 3.

```bash
cat runs.txt
```

Output:

    Run 1
    Run 2
    Run 3

`count_lines` treats a file it cannot open as empty. For the first run
that is right, since `runs.txt` does not exist yet, but it would also
start counting again at 1 if the file existed and could not be read.
Problem 3 of the homework tells the two cases apart with `errno`.

::: try-this
Change the mode in `exercises/36/06-append.c` from `"a"` to `"w"`, run
it three times, and look at `runs.txt` after each run.
:::

## Where files are found

`"scores.txt"` and `"exercises/36/poem.txt"` are **relative paths**.
They are looked up from the **working directory**: the folder the shell
was in when it started the program, which `pwd` prints. It is not the
folder of the program, and not the folder of the `.c` file. All the
examples run from `~/c-work`, so `exercises/36/poem.txt` is found. Run
the same program from another folder and it is not:

```bash
cd exercises
../read-lines
```

Output:

    exercises/36/poem.txt: No such file or directory

`../read-lines` starts the program in the folder above, but the working
directory is now `~/c-work/exercises`, and there is no
`exercises/36/poem.txt` inside it. Files that a program writes, like
`scores.txt`, also land in the working directory.

A path that starts with `/` is an **absolute path**, and does not
depend on the working directory: `/home/budi/c-work/exercises/36/poem.txt`.
In WSL the Windows drives are under `/mnt`, so `C:\Users\Budi\notes.txt`
is `/mnt/c/Users/Budi/notes.txt`. Writing absolute paths into a
program ties it to one computer; Chapter 37 takes the file name from
the command line instead.

## Redirection or `fopen`

Project 5 read its text with `<`:

    ./word-frequency < projects/05-word-frequency/sample.txt

The shell opens the file and connects it to the program's `stdin`; the
program does not know that a file is involved. `>` does the same for
`stdout`:

```bash
./read-lines > lines.txt
head -n 3 lines.txt
```

Output:

     1: Rain on the tin roof,
     2: a kettle starts to sing,
     3: the cat goes to the window

`head -n 3` prints the first three lines of a file. Chapter 37 writes a
small version of it.

| | `<`, `>`, `>>`, `2>` in the shell | `fopen` in the program |
|---|---|---|
| Who opens the file | the shell, before the program starts | the program |
| How many files | one input, one output, one error stream | as many as needed |
| Who picks the name | whoever runs the program | the program |
| Works in a pipe (`\|`) | yes | no |
| Error when the file is missing | the shell reports it, the program never runs | the program reports it |

`>>` appends, like mode `"a"`. `>` empties the file before the program
starts, even when the program then fails:

```bash
cd exercises
../read-lines > lines.txt
```

Output:

    exercises/36/poem.txt: No such file or directory

Afterwards there is an empty `lines.txt` in the `exercises` folder.

A program that reads `stdin` and writes `stdout` is the most flexible:
it works with the keyboard, with files through `<` and `>`, and in
pipes. Programs that need several files, or must both read and write
the same data, use `fopen`. Chapter 37 combines the two: a tool that
reads the files named on its command line, and `stdin` when none are
named.

## Reading a whole file

For a file that fits in memory, reading it into one string is often the
simplest: the whole text can then be searched with `strstr` or walked
with a pointer. This is `exercises/36/07-read-file.c`:

```c
// Chapter 36 example: read a whole file into one string on the heap.
// read_file grows its block with realloc, the way read_line of
// Chapter 29 does, but reads with fgetc from the file until EOF, so
// the string keeps every '\n'.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-file exercises/36/07-read-file.c
// Run:     ./read-file

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns the whole content of path as a string, or NULL when the file
// cannot be opened or memory runs out. The caller must free it.
char *read_file(const char *path) {
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        return NULL;
    }

    size_t capacity = 64;
    size_t length = 0;
    char *text = malloc(capacity);
    if (text == NULL) {
        fclose(in);
        return NULL;
    }

    int c = fgetc(in);
    while (c != EOF) {
        if (length + 1 == capacity) {   // keep room for the '\0'
            char *bigger = realloc(text, capacity * 2);
            if (bigger == NULL) {
                free(text);
                fclose(in);
                return NULL;
            }
            text = bigger;
            capacity *= 2;
        }
        text[length] = (char) c;
        length++;
        c = fgetc(in);
    }
    text[length] = '\0';
    fclose(in);
    return text;
}

int main(void) {
    const char *path = "exercises/36/poem.txt";
    char *text = read_file(path);
    if (text == NULL) {
        perror(path);
        return 1;
    }

    size_t bytes = strlen(text);
    int lines = 0;
    for (size_t i = 0; i < bytes; i++) {
        if (text[i] == '\n') {
            lines++;
        }
    }
    printf("%s: %zu bytes, %d lines\n", path, bytes, lines);
    printf("First line: %.*s\n", (int) strcspn(text, "\n"), text);

    const char *found = strstr(text, "sky");
    if (found != NULL) {
        printf("\"sky\" starts at byte %td\n", found - text);
    }

    free(text);
    return 0;
}
```

Output:

    exercises/36/poem.txt: 208 bytes, 9 lines
    First line: Rain on the tin roof,
    "sky" starts at byte 203

- **The growth is `read_line`'s** from Chapter 29: start with a small
  block, double it with `realloc` into `bigger` when it is full, and
  keep one byte for the `'\0'`.
- **`fgetc(in)`** reads one character from the file and returns it as
  an `int`, or `EOF` at the end; `c` is an `int` for the same reason as
  with `getchar` in Chapter 18. The loop stops only at `EOF`, so the
  `'\n'`s stay in the text.
- **Every way out closes the file.** When `malloc` or `realloc` fails,
  the function frees what it has and closes `in` before it returns
  `NULL`. A function that opens a file is responsible for closing it,
  the same way as for freeing memory it allocated.
- **`read_file` returns `NULL` for two different failures.** `main`
  calls `perror`, whose text fits a failed `fopen`; after a failed
  `malloc`, C does not promise that `errno` says so. Chapter 38 shows
  how a function can report which failure it was.

A whole file in memory is fine for text files, which are rarely more
than a few megabytes. For larger files, read a line or a block at a
time.

## Records: one item per line

A list of structs can be saved as text: one **record** per line, and
the members, the **fields**, separated by a character that never
appears in the data. This chapter uses `|`. `exercises/36/stock.txt`
was written in an editor, with two mistakes in it:

    rice|12|1.25
    cooking oil|4|2.80
    eggs (box of 10)|7|1.90
    salt|ten|0.40
    |3|0.75
    sugar|5|1.10

This is `exercises/36/08-records.c`:

```c
// Chapter 36 example: records in a text file, one per line, with the
// fields separated by '|'. load_items reads each line with fgets and
// takes it apart with sscanf; a line that does not fit is reported on
// stderr with its line number and skipped. save_items writes the
// records back with fprintf in the same format.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o records exercises/36/08-records.c
// Run:     ./records

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 20

struct item {
    char name[30];
    int quantity;
    double price;
};

// Reads up to capacity items from path into items and stores how many
// through count. Returns false when the file cannot be opened.
bool load_items(const char *path, struct item items[], size_t capacity, size_t *count) {
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        perror(path);
        return false;
    }

    char line[100] = "";
    int number = 0;
    *count = 0;
    while (fgets(line, sizeof line, in) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        number++;
        if (*count == capacity) {
            fprintf(stderr, "%s:%d: more than %zu items, the rest is skipped\n",
                    path, number, capacity);
            break;
        }
        struct item *it = &items[*count];
        if (sscanf(line, "%29[^|]|%d|%lf", it->name, &it->quantity, &it->price) != 3) {
            fprintf(stderr, "%s:%d: not name|quantity|price, skipped: %s\n",
                    path, number, line);
            continue;
        }
        (*count)++;
    }

    fclose(in);
    return true;
}

// Writes count items to path, one per line. Returns false when the file
// cannot be written.
bool save_items(const char *path, const struct item items[], size_t count) {
    FILE *out = fopen(path, "w");
    if (out == NULL) {
        perror(path);
        return false;
    }
    for (size_t i = 0; i < count; i++) {
        fprintf(out, "%s|%d|%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
    if (fclose(out) == EOF) {
        perror(path);
        return false;
    }
    return true;
}

int main(void) {
    struct item items[MAX_ITEMS];
    size_t count = 0;

    if (!load_items("exercises/36/stock.txt", items, MAX_ITEMS, &count)) {
        return 1;
    }

    double total = 0.0;
    for (size_t i = 0; i < count; i++) {
        double value = items[i].quantity * items[i].price;
        printf("%-18s %3d x %5.2f = %6.2f\n",
               items[i].name, items[i].quantity, items[i].price, value);
        total += value;
    }
    printf("%zu items, total %.2f\n", count, total);

    items[0].quantity += 10;
    if (!save_items("stock-saved.txt", items, count)) {
        return 1;
    }
    printf("Saved to stock-saved.txt.\n");
    return 0;
}
```

Output:

    exercises/36/stock.txt:4: not name|quantity|price, skipped: salt|ten|0.40
    exercises/36/stock.txt:5: not name|quantity|price, skipped: |3|0.75
    rice                12 x  1.25 =  15.00
    cooking oil          4 x  2.80 =  11.20
    eggs (box of 10)     7 x  1.90 =  13.30
    sugar                5 x  1.10 =   5.50
    4 items, total 45.00
    Saved to stock-saved.txt.

And the file it wrote, with 10 more rice:

```bash
cat stock-saved.txt
```

Output:

    rice|22|1.25
    cooking oil|4|2.80
    eggs (box of 10)|7|1.90
    sugar|5|1.10

- **`%29[^|]`** is a **scanset**: it reads characters as long as they
  are not `|`, at most 29 of them, into a `char` array. Spaces are
  read too, so `cooking oil` is one name. It stores a `'\0'` after
  them, so the width must leave room for it: 29 for `char name[30]`.
  Like `%s`, it takes the array without `&`.
- **The `|` in the format** must match a `|` in the line. Then `%d`
  reads the quantity and `%lf` the price: `sscanf` needs `%lf` for a
  `double`, where `printf` takes `%f`.
- **`!= 3`** catches both bad lines. In `salt|ten|0.40`, `%d` fails on
  `t`, and `sscanf` returns 1. In `|3|0.75`, `%[` fails at once,
  because it must read at least one character, and returns 0.
- **The message names the file and the line number** in the form
  `path:line:`, the form GCC uses for its errors. The program goes on
  with the next line: one bad line does not lose the whole file.
- **`struct item *it = &items[*count];`** points at the next free
  struct, so `sscanf` writes straight into its members. A line that
  fails leaves garbage in that struct, but `*count` does not grow, and
  the next line overwrites it.
- **`save_items`** writes the same format back with `fprintf`, so the
  saved file can be loaded again. `%.2f` keeps the prices as they were
  written.

Other separators work the same. With a tab, `"%29[^\t]\t%d\t%lf"` reads
the fields. Whatever the separator, it must not appear inside a field:
a name with a `|` in it would break this format. A comma is a poor
choice for that reason, since names and addresses contain commas. The
`strchr` split of Chapter 28 is the other way to take a line apart, and
handles empty fields, which `%[` cannot.

### `fscanf`, and why this book does not use it

`fscanf(in, format, ...)` is `sscanf` reading straight from a stream,
and could replace `fgets` plus `sscanf`:

```c
while (fscanf(in, "%29[^|]|%d|%lf\n", it->name, &it->quantity, &it->price) == 3) {
```

It works on a file without mistakes. On `salt|ten|0.40`, `fscanf`
stops at the `t` of `ten`, with the rest of the line still unread. The
next call starts in the middle of the bad line, and every line after
it can be read wrongly. There is also no line number to report, since
`fscanf` does not care where lines start and end: the `\n` in its
format skips any amount of white space, including empty lines.

`fgets` takes exactly one line, and `sscanf` can only fail within it,
so a bad line stays one bad line. It is the problem of `scanf` in
Chapter 15, which left the rest of a line behind for the next read, and
the answer is the same: `fgets` (or `read_line`) for the line, `sscanf`
for the fields.

::: try-this
Edit `exercises/36/stock.txt` in VS Code: add a line with a name of
more than 29 characters, and one with a price but no quantity. Run
`exercises/36/08-records.c` and explain what happens to each. Then
make `stock-saved.txt` the file that `main` loads, so each run adds 10
more rice.
:::

## The steps, in one place

| Step | Code |
|---|---|
| Open | `FILE *f = fopen(path, "r");` (or `"w"`, `"a"`) |
| Check | `if (f == NULL) { perror(path); return 1; }` |
| Read lines | `while (fgets(line, sizeof line, f) != NULL)` |
| Strip | `line[strcspn(line, "\r\n")] = '\0';` |
| Fields | `if (sscanf(line, "%29[^\|]\|%d", name, &n) != 2)` |
| Write | `fprintf(f, "%s\|%d\n", name, n);` |
| Close | `fclose(f);`, and for a written file `if (fclose(f) == EOF)` |
| Errors | `fprintf(stderr, ...)` or `perror(...)` |

## Homework

Homework files are in `exercises/36/homework/`. Each starter compiles
and runs as it is. Run them from `~/c-work`, so the paths in them are
found; the files they write appear there too.

::: homework
### Problem 1 — A shopping list file

Open `exercises/36/homework/01-shopping-list.c`. Write `save_list`,
which writes the items to a file as a numbered list and returns `false`
after `perror` when it cannot. `main` saves the list and prints the
file back:

    Saved 4 items to shopping.txt.
    1. rice
    2. eggs
    3. cooking oil
    4. bananas

Then change the path to `"no-such-folder/shopping.txt"` and run it
again.

### Problem 2 — The longest line

Open `exercises/36/homework/02-longest-line.c`. Write `longest_line`,
which finds the number and the text of the longest line in a file.
For the poem, and for a file that does not exist:

    Line 5 is the longest (28 characters): small rivers down the glass.
    missing.txt: No such file or directory

### Problem 3 — A score list that remembers

Open `exercises/36/homework/03-scores.c`. Write `list_load` and
`list_save` for the `struct int_list` of Chapter 32, with one number
per line. A file that does not exist yet is an empty list, not an
error. Each run adds one score:

```bash
./scores
```

Output:

    New score: 80
    Scores: [80] (1 used, capacity 4)
    Average: 80.0

```bash
./scores
```

Output:

    New score: 92
    Scores: [80, 92] (2 used, capacity 4)
    Average: 86.0

### Problem 4 — Grades with bad lines

Open `exercises/36/homework/04-grades.c`. Read the records in
`exercises/36/homework/grades.txt`, `name|score`, print the good ones
and their average, and report each bad line on `stderr` with its line
number. The expected output is in the file.

### Challenge — Number the lines

Open `exercises/36/homework/05-number-lines.c`. Change `read_line` to
read from a `FILE *` and strip a `'\r'`, then copy the poem to
`poem-numbered.txt` with a line number before each line. Both files
are open at once; every way out of `main` closes what it opened. Check
it with AddressSanitizer.
:::

Stuck or finished? Open the
[homework solutions page](36-files-solutions.html).
