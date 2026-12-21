# 38. Handling errors

A program that reads files, arguments and typed input meets things it
cannot control: a file that is not there, a disk that is full, a line
that says `12x` where a number should be, memory that runs out. None of
these are bugs in the program. They are **errors**: things that go
wrong while it runs, and a good program expects them, notices them,
says what happened, and stops or goes on in a sensible way.

Many languages have **exceptions**: a failing function throws, and the
program jumps to code that catches it, or stops with a message. C has
nothing like that. In C, a function that fails says so through its
return value, and nothing happens unless the caller looks at it. A
failure that nobody checks is silent: the program goes on with a
`NULL` pointer, a half-written file, or a number that is not the one
the user typed.

This chapter covers:

1. The ways a C function reports a failure, and which one this book
   uses.
2. Saying which failure it was.
3. Checking every call that can fail, including `fprintf` and
   `fclose`.
4. Error messages and the exit status.
5. `strtol`, and `parse_int`, the number reader the rest of the book
   uses.
6. Cleaning up on error, with one exit path and `goto`.
7. `assert`, for mistakes in the program itself.

The examples are in `exercises/38/`.

## Four ways to report a failure

C programs and libraries use four styles. All four are in
`exercises/38/01-error-styles.c`:

```c
// Chapter 38 example: four ways a C function reports that it failed.
//   1. It returns bool, and hands the result back through a pointer.
//   2. It returns a pointer, and NULL means failure.
//   3. It returns a number, and -1 means failure.
//   4. A library function sets errno, and strerror turns it into text.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o error-styles exercises/38/01-error-styles.c
// Run:     ./error-styles

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Style 1. Stores a / b in *result. Returns false, and leaves *result
// unchanged, when b is 0.
bool divide(int a, int b, int *result) {
    if (b == 0) {
        return false;
    }
    *result = a / b;
    return true;
}

// Style 2. Returns a new copy of text, or NULL when there is not enough
// memory. The caller must free it.
char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;
    char *copy = malloc(size);
    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
}

// Style 3. Returns the index of the first wanted in text, or -1 if there
// is none. A real index is never negative.
int find_char(const char *text, char wanted) {
    for (size_t i = 0; text[i] != '\0'; i++) {
        if (text[i] == wanted) {
            return (int) i;
        }
    }
    return -1;
}

int main(void) {
    int quotient = 0;
    if (divide(7, 0, &quotient)) {
        printf("1. 7 / 0 is %d\n", quotient);
    } else {
        printf("1. divide failed: cannot divide by zero\n");
    }

    char *copy = copy_string("hello");
    if (copy == NULL) {
        printf("2. copy_string failed: not enough memory\n");
    } else {
        printf("2. copy_string made \"%s\"\n", copy);
        free(copy);
    }

    int at = find_char("hello", 'z');
    if (at == -1) {
        printf("3. find_char failed: no 'z' in \"hello\"\n");
    } else {
        printf("3. find_char found 'z' at %d\n", at);
    }

    // Style 4. fopen returns NULL, and errno says why.
    FILE *file = fopen("no-such-file.txt", "r");
    if (file == NULL) {
        int saved = errno;              // the next library call may change errno
        printf("4. fopen failed: errno is %d\n", saved);
        printf("4. strerror(errno) is \"%s\"\n", strerror(saved));
        errno = saved;
        perror("4. perror says");
    } else {
        fclose(file);
    }
    return 0;
}
```

Output:

    1. divide failed: cannot divide by zero
    2. copy_string made "hello"
    3. find_char failed: no 'z' in "hello"
    4. fopen failed: errno is 2
    4. strerror(errno) is "No such file or directory"
    4. perror says: No such file or directory

| Style | Failure looks like | Used by |
|---|---|---|
| Return `bool`, result through a pointer | `false` | this book's functions since Chapter 26 |
| Return a pointer | `NULL` | `malloc`, `fopen`, `fgets`, `strchr`, `copy_string` |
| Return a number | a value that cannot be an answer: `-1`, `EOF`, a count that is too small | `find_char`, `fprintf` (negative), `fclose` (`EOF`), `sscanf` |
| Set `errno` | `errno` holds an error number | most functions that talk to the system, together with one of the above |

- **`bool` and a pointer** is the style of this book. The return value
  says only "worked or not", and the result travels separately, so
  every possible result is allowed, including 0 and -1. `divide`
  cannot use -1 for "failed": -1 is a real answer of `-7 / 7`.
- **`NULL`** works when the result is a pointer anyway. It cannot say
  why: `copy_string` returns `NULL` only for one reason, so that is
  fine, but see the next section.
- **A special number** works when some values can never be real
  answers. An index is never negative, so -1 is free. The danger is
  that `-1` looks like a number: code that forgets the check uses it as
  an index.
- **`errno`** is not a way to report failure on its own. It is a
  global `int` from `<errno.h>`, which library functions set to an
  error number when they fail, and the return value still says
  *whether* they failed. `strerror(errno)` (from `<string.h>`) turns
  the number into text, and `perror("text")` prints the text, a colon
  and that message to `stderr` (Chapter 36).

Three rules for `errno`:

- **Look at it only after a call has failed.** A call that works may
  leave `errno` unchanged or change it; its value says nothing then.
- **Look at it at once.** The next library call, even a `printf`, may
  change it. `01-error-styles.c` saves it in `saved` first, as Chapter
  36 did.
- **Not every function sets it.** The C standard says `malloc` need
  not set `errno` when it fails (glibc does, but code should not count
  on it), and your own functions do not set it at all.

## Which failure was it?

Chapter 36's `read_file` returned `NULL` both when the file could not
be opened and when memory ran out, and `main` could not tell which;
`read_line` has the same problem with the end of the file and a memory
failure. A
function that can fail in more than one way can return an `enum`
(Chapter 33) that names the failure, and hand its result back through a
pointer. This is `exercises/38/02-which-failure.c`:

```c
// Chapter 38 example: a function that can fail in more than one way
// says which way with an enum. read_file of Chapter 36 returned NULL
// both when the file could not be opened and when memory ran out; this
// version returns a result code and hands the text back through a
// pointer.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o which-failure exercises/38/02-which-failure.c
// Run:     ./which-failure exercises/36/poem.txt

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum read_result {
    READ_OK,
    READ_CANNOT_OPEN,       // errno says why
    READ_NO_MEMORY,
    READ_RESULT_COUNT
};

// Reads the whole file at path into a new string and stores its address
// in *text. Returns READ_OK, or which step failed; then *text is left
// unchanged. The caller must free the string.
enum read_result read_file(const char *path, char **text) {
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        return READ_CANNOT_OPEN;
    }

    size_t capacity = 64;
    size_t length = 0;
    char *buffer = malloc(capacity);
    if (buffer == NULL) {
        fclose(in);
        return READ_NO_MEMORY;
    }

    int c = fgetc(in);
    while (c != EOF) {
        if (length + 1 == capacity) {   // keep room for the '\0'
            char *bigger = realloc(buffer, capacity * 2);
            if (bigger == NULL) {
                free(buffer);
                fclose(in);
                return READ_NO_MEMORY;
            }
            buffer = bigger;
            capacity *= 2;
        }
        buffer[length] = (char) c;
        length++;
        c = fgetc(in);
    }
    buffer[length] = '\0';
    fclose(in);
    *text = buffer;
    return READ_OK;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "usage: %s FILE\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *text = NULL;
    enum read_result result = read_file(argv[1], &text);
    switch (result) {
        case READ_OK:
            printf("%s: %zu bytes\n", argv[1], strlen(text));
            free(text);
            break;
        case READ_CANNOT_OPEN:
            fprintf(stderr, "which-failure: %s: %s\n", argv[1], strerror(errno));
            break;
        case READ_NO_MEMORY:
            fprintf(stderr, "which-failure: %s: not enough memory\n", argv[1]);
            break;
        case READ_RESULT_COUNT:
            break;
    }

    if (result != READ_OK) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
```

```bash
./which-failure exercises/36/poem.txt
```

Output:

    exercises/36/poem.txt: 208 bytes

```bash
./which-failure missing.txt
```

Output:

    which-failure: missing.txt: No such file or directory

- **`READ_OK` is the first enumerator**, so it is 0. Every failure has
  its own name, and the comment on `READ_CANNOT_OPEN` says that `errno`
  is valid for it.
- **`*text` is set only on success**, as with the `bool` style. On
  failure there is nothing to free.
- **The `switch` has a case for every enumerator** and no `default`, as
  in Chapter 33, so a new kind of failure added to the enum makes
  `-Wswitch` point at this `switch`.

The book keeps `bool` as its default and uses an enum only where the
caller acts differently for different failures. Often the caller does
the same thing for all of them (print a message, give up), and then
`bool` with a message printed inside the function, as later in this
chapter, is simpler.

## Check every call that can fail

The rule is short: **every call that can fail gets a check**, and the
check decides what happens next. The calls this book uses that can
fail:

| Call | Failure | Usual reason |
|---|---|---|
| `malloc`, `calloc`, `realloc` | `NULL` | not enough memory |
| `fopen` | `NULL` | no such file, no permission, no such folder |
| `fgets` | `NULL` | end of input, or a read error: `ferror` tells them apart |
| `fgetc`, `getchar` | `EOF` | the same |
| `fprintf`, `printf` | a negative number | the disk is full, the file was closed |
| `fclose` on a file you wrote | `EOF` | the last part of the buffer could not be written |
| `sscanf` | fewer conversions than asked for | the text did not match |
| `strtol` | see below | the text is not a number, or it is too large |

`fclose` is the one that surprises people. Output to a file waits in a
buffer (Chapter 36), so `fprintf` usually only copies bytes into
memory. The real writing happens when the buffer is full, and for the
last piece, in `fclose`. If the disk is full, that is the moment it
fails. This is `exercises/38/03-save-numbers.c`:

```c
// Chapter 38 example: writing a file and checking every call that can
// fail: fopen, each fprintf, and fclose. Errors go to stderr in the form
// "save-numbers: what failed: reason", and the exit status tells the
// shell whether the file was written.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o save-numbers exercises/38/03-save-numbers.c
// Run:     ./save-numbers numbers.txt

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "usage: %s FILE\n", argv[0]);
        return EXIT_FAILURE;
    }
    const char *path = argv[1];

    FILE *out = fopen(path, "w");
    if (out == NULL) {
        fprintf(stderr, "save-numbers: %s: %s\n", path, strerror(errno));
        return EXIT_FAILURE;
    }

    for (int i = 1; i <= 1000; i++) {
        if (fprintf(out, "%d\n", i) < 0) {
            fprintf(stderr, "save-numbers: %s: %s\n", path, strerror(errno));
            fclose(out);
            return EXIT_FAILURE;
        }
    }

    // fclose writes what is still waiting in the buffer, so it can fail.
    if (fclose(out) == EOF) {
        fprintf(stderr, "save-numbers: %s: %s\n", path, strerror(errno));
        return EXIT_FAILURE;
    }

    printf("Wrote 1000 numbers to %s.\n", path);
    return EXIT_SUCCESS;
}
```

Linux has a file that always behaves like a full disk, `/dev/full`.
Writing to it fails with "No space left on device", which makes it a
good test of write checks:

```bash
./save-numbers numbers.txt
```

Output:

    Wrote 1000 numbers to numbers.txt.

```bash
./save-numbers /dev/full
```

Output:

    save-numbers: /dev/full: No space left on device

```bash
./save-numbers no-dir/numbers.txt
```

Output:

    save-numbers: no-dir/numbers.txt: No such file or directory

```bash
./save-numbers /numbers.txt
```

Output:

    save-numbers: /numbers.txt: Permission denied

With `/dev/full`, `fopen` works, and all 1000 `fprintf` calls work as
well: the numbers fill only 3,893 bytes, which fit in the buffer. The
error comes from `fclose`. Without that last check, the program would
print `Wrote 1000 numbers` about a file that holds nothing.

::: try-this
Change the loop in `exercises/38/03-save-numbers.c` to write 100,000
numbers, compile, and run it with `/dev/full`. Which check reports the
error now? Then remove the check on `fclose` and run the original
version with `/dev/full`: what does it print?
:::

## Error messages and the exit status

### The message

Every error message in this book has the same form, the form most
command-line tools use:

    program: what failed: reason

- **`program`** is the name of the tool. When one tool runs another,
  or a script runs ten tools, the name says which one complained.
- **`what failed`** is the thing it was working on: a file name, a
  line, an argument. `save-numbers: No space left on device` would not
  say which file.
- **`reason`** is `strerror(errno)` when the failing call sets `errno`,
  or a short text of your own (`not a whole number`) when it does not.

The message goes to **`stderr`**. A user who sends the output to a file
with `> out.txt` still sees the errors in the terminal, and the file
holds only real output. The usage message of Chapter 37 goes to
`stderr` too; it uses `argv[0]`, the name the program was started with,
so it shows `./save-numbers`.

### The exit status

Since Chapter 18, `main` has returned 1 when the program could not do
its job, and Chapter 37 wrote that as `EXIT_FAILURE`. The value is the
program's **exit status**: the shell keeps it in `$?` until the next
command ends.

```bash
./save-numbers numbers.txt
```

Output:

    Wrote 1000 numbers to numbers.txt.

```bash
echo $?
```

Output:

    0

```bash
./save-numbers /dev/full
```

Output:

    save-numbers: /dev/full: No space left on device

```bash
echo $?
```

Output:

    1

0 means success; anything else means failure. `EXIT_SUCCESS` is 0 and
`EXIT_FAILURE` is 1 on Linux. Some tools use different non-zero values
for different failures (`grep` returns 1 for "nothing found" and 2 for
an error), which is worth it only when a caller needs to tell them
apart; this book uses `EXIT_FAILURE` for all of them.

The shell uses the status to decide what to run next. `&&` runs the
second command only when the first one succeeded, `||` only when it
failed:

```bash
./save-numbers out.txt && echo saved
```

Output:

    Wrote 1000 numbers to out.txt.
    saved

```bash
./save-numbers /dev/full && echo saved
```

Output:

    save-numbers: /dev/full: No space left on device

```bash
./save-numbers /dev/full || echo "not saved"
```

Output:

    save-numbers: /dev/full: No space left on device
    not saved

A script that runs a tool and goes on as if it worked, when the tool
returned 0 after a failure, does damage later. A tool's exit status is
part of what it promises, like its output. Two exit statuses you have
already seen came from somewhere else: AddressSanitizer changes the
status to 1 when it finds a leak (Chapter 30), and a program stopped by
`abort`, as in the `assert` section below, ends with 134.

### Ending from inside a function

The failure is usually noticed deep inside some function, and the
status is returned by `main`. The book's way is to pass the failure up:
the function returns `false` (after printing a message, or leaving that
to its caller), each caller checks it and returns `false` too, and
`main` turns it into `EXIT_FAILURE`, as `copy_file` and `main` do later
in this chapter.

`exit(EXIT_FAILURE);` from `<stdlib.h>` ends the program at once, from
any function. It is tempting, and this book does not use it outside
`main`: the callers never get the chance to free memory or close and
check their files, and a function that may end the whole program
cannot be tested for its failures (Chapter 39). It is fine in `main`,
where it means the same as `return`.

## Turning text into numbers: `strtol`

Chapter 14 used `atoi`, which returns 0 both for `"0"` and for `"abc"`.
Chapter 16 switched to `sscanf(line, "%d", &n)`, which reports whether
it found a number, but takes `17 x` as 17. Chapter 37's `parse_int`
added `" %c"` to catch text after the number. One problem is left, as
Chapter 37 said: a number too large for an `int`. For `%d`, the C standard says that a
number out of range is undefined behaviour, and glibc's `sscanf` turns
`3000000000` into -1294967296 and `99999999999999999999` into -1, and
still returns 1, "one number found".

`strtol` ("string to long"), from `<stdlib.h>`, reports everything:

```c
long strtol(const char *text, char **end, int base);
```

- It skips spaces at the start, reads an optional `+` or `-`, then as
  many digits as it can, in `base` (10 for normal numbers).
- It returns the number as a `long`.
- It stores in `*end` the address of the first character it did not
  use. If it found no digits at all, `*end` is `text` itself.
- When the number does not fit in a `long`, it returns `LONG_MAX` or
  `LONG_MIN` and sets `errno` to `ERANGE`. When it does fit, it leaves
  `errno` unchanged, so the caller sets `errno = 0` before the call.

`exercises/38/04-strtol.c` shows what it reports for different texts:

```c
// Chapter 38 example: what strtol reports. For each text it prints the
// value, how many characters strtol used (end - text), whether errno
// was set to ERANGE, and the rest of the text after the number.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o strtol exercises/38/04-strtol.c
// Run:     ./strtol

#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

void show(const char *text) {
    char *end = NULL;
    errno = 0;
    long value = strtol(text, &end, 10);

    char shown[30] = "";
    snprintf(shown, sizeof shown, "[%s]", text);
    printf("%-24s %20ld %5td  ", shown, value, end - text);
    if (errno == ERANGE) {
        printf("ERANGE ");
    } else {
        printf("0      ");
    }
    printf("[%s]\n", end);
}

int main(void) {
    printf("%-24s %20s %5s  %-7s%s\n", "text", "value", "used", "errno", "rest");
    show("42");
    show("-17");
    show("  8");
    show("12abc");
    show("12 ");
    show("abc");
    show("");
    show("-");
    show("3000000000");
    show("99999999999999999999");
    return 0;
}
```

Output:

    text                                    value  used  errno  rest
    [42]                                       42     2  0      []
    [-17]                                     -17     3  0      []
    [  8]                                       8     3  0      []
    [12abc]                                    12     2  0      [abc]
    [12 ]                                      12     2  0      [ ]
    [abc]                                       0     0  0      [abc]
    []                                          0     0  0      []
    [-]                                         0     0  0      [-]
    [3000000000]                       3000000000    10  0      []
    [99999999999999999999]    9223372036854775807    20  ERANGE []

Each line answers one question:

- **Were there digits?** `used` is 0 for `abc`, the empty text and `-`
  alone: `end` stayed at `text`, and the value 0 means nothing.
- **Was there anything after the number?** `rest` is not empty for
  `12abc` and `12 `. `strtol` stops at the first character that is not
  a digit and is happy with what it has; the caller decides whether the
  rest is allowed.
- **Did it fit?** `99999999999999999999` is too large even for a
  `long`: `ERANGE`, and the value is `LONG_MAX`. `3000000000` fits in a
  `long`, which is 8 bytes on 64-bit Linux, but not in an `int`; that
  check is the caller's too. (On Windows compilers `long` is 4 bytes,
  and there `3000000000` gives `ERANGE` already.)
- `end - text` is a pointer difference, printed with `%td` (Chapter
  27).

### `parse_int`

All those checks belong in one function, written once.
`exercises/38/05-parse-int.c`:

```c
// Chapter 38 example: parse_int, a strtol wrapper that accepts a line
// only when all of it is one whole number that fits in an int. The rest
// of the book uses it instead of atoi. Each input line is checked and
// the result printed.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o parse-int exercises/38/05-parse-int.c
// Run:     ./parse-int
// End the input with Ctrl+D on a new line.

#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Converts text to an int and stores it in *out. Returns false, and
// leaves *out unchanged, when text is not a whole number in base 10,
// has anything after the number, or does not fit in an int. Spaces
// before the number are allowed (strtol skips them); spaces after it
// are not.
bool parse_int(const char *text, int *out) {
    char *end = NULL;
    errno = 0;
    long value = strtol(text, &end, 10);

    if (end == text) {                  // no digits at all
        return false;
    }
    if (*end != '\0') {                 // something after the number
        return false;
    }
    if (errno == ERANGE || value < INT_MIN || value > INT_MAX) {
        return false;                   // too large for long, or for int
    }
    *out = (int) value;
    return true;
}

int main(void) {
    char line[50] = "";
    int number = 0;

    while (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        if (parse_int(line, &number)) {
            printf("[%s] -> %d\n", line, number);
        } else {
            printf("[%s] -> not a whole number\n", line);
        }
    }
    return 0;
}
```

```bash
printf '42\n-17\n  8\n12abc\n12 \n\nabc\n+5\n0x1F\n2147483647\n2147483648\n-2147483648\n-2147483649\n99999999999999999999\n' | ./parse-int
```

Output:

    [42] -> 42
    [-17] -> -17
    [  8] -> 8
    [12abc] -> not a whole number
    [12 ] -> not a whole number
    [] -> not a whole number
    [abc] -> not a whole number
    [+5] -> 5
    [0x1F] -> not a whole number
    [2147483647] -> 2147483647
    [2147483648] -> not a whole number
    [-2147483648] -> -2147483648
    [-2147483649] -> not a whole number
    [99999999999999999999] -> not a whole number

The checks, in order:

1. **`end == text`**: no digits. This covers the empty text, `abc`,
   `-` and a line of only spaces.
2. **`*end != '\0'`**: something follows the number. The whole text
   must be the number, so `12abc`, `12 `, `4.5` and `0x1F` fail. This is
   why the newline from `fgets` must be removed first: `"42\n"` has a
   `'\n'` after the number.
3. **`errno == ERANGE`**: too large for a `long`.
4. **`value < INT_MIN || value > INT_MAX`**: fits in a `long` but not
   in an `int`. `INT_MIN` and `INT_MAX` come from `<limits.h>`
   (Chapter 12). The conversion `(int) value` is safe only after this
   check.

`*out` is written only at the end, when every check passed; a caller
that gets `false` still has its old value. Spaces before the number are
accepted, because `strtol` skips them; spaces after it are not. That is
a choice, written in the comment above the function, and Chapter 39
tests it. Chapter 37's version accepted spaces after the number too;
this one is stricter, and otherwise a drop-in replacement: same name,
same parameters, same meaning of `true` and `false`.

From here on, this book reads whole numbers with `parse_int`: the line
or argument goes in, `true` or `false` comes out. `atoi` is for text
the program wrote itself; `sscanf` stays for lines with several values
in a fixed form. `strtod` does the same for `double`, with the same
`end` and `ERANGE` checks.

::: try-this
Feed `exercises/38/05-parse-int.c` the line `-0`, the line `000042`,
and a line of 60 digits. Explain each result. (For the last one,
remember the size of `line`.)
:::

## Cleaning up on error

A function that opens two files and fails halfway has to close what it
opened before it returns. With an early `return` at each failure, every
`return` repeats the cleanup of everything opened so far. Here is a
function that copies a file, written that way:

```c
bool copy_file(const char *from, const char *to) {
    FILE *in = fopen(from, "r");
    if (in == NULL) {
        fprintf(stderr, "copy: %s: %s\n", from, strerror(errno));
        return false;
    }
    FILE *out = fopen(to, "w");
    if (out == NULL) {
        fprintf(stderr, "copy: %s: %s\n", to, strerror(errno));
        fclose(in);
        return false;
    }

    char line[100] = "";
    while (fgets(line, sizeof line, in) != NULL) {
        if (fprintf(out, "%s", line) < 0) {
            fprintf(stderr, "copy: %s: %s\n", to, strerror(errno));
            fclose(out);
            fclose(in);
            return false;
        }
    }
    if (ferror(in)) {
        fprintf(stderr, "copy: %s: %s\n", from, strerror(errno));
        fclose(out);
        fclose(in);
        return false;
    }
    if (fclose(out) == EOF) {
        fprintf(stderr, "copy: %s: %s\n", to, strerror(errno));
        fclose(in);
        return false;
    }
    fclose(in);
    return true;
}
```

It is correct, and it has five `return`s, each with its own list of
`fclose` calls. Add a third resource, a buffer from `malloc`, and every
list gets longer; forget one entry, and the function leaks on exactly
the path that tests rarely reach.

The usual answer in C is **one exit path**: every failure jumps to one
place at the end of the function, which cleans up whatever exists and
returns. The jump is `goto`. `goto label;` continues the program at the
line `label:` in the same function. This is `exercises/38/06-cleanup.c`:

```c
// Chapter 38 example: cleaning up on error with one exit path. copy_file
// opens two files; whichever step fails, it jumps to cleanup, which
// closes what was opened. Like cp, the program prints nothing when it
// works; the exit status says it did.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o copy exercises/38/06-cleanup.c
// Run:     ./copy FROM TO

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Copies the file from to the file to. Returns false after printing a
// message to stderr when a step fails.
bool copy_file(const char *from, const char *to) {
    bool ok = false;
    FILE *in = NULL;
    FILE *out = NULL;
    char line[100] = "";

    in = fopen(from, "r");
    if (in == NULL) {
        fprintf(stderr, "copy: %s: %s\n", from, strerror(errno));
        goto cleanup;
    }
    out = fopen(to, "w");
    if (out == NULL) {
        fprintf(stderr, "copy: %s: %s\n", to, strerror(errno));
        goto cleanup;
    }

    while (fgets(line, sizeof line, in) != NULL) {
        if (fprintf(out, "%s", line) < 0) {
            fprintf(stderr, "copy: %s: %s\n", to, strerror(errno));
            goto cleanup;
        }
    }
    if (ferror(in)) {                   // fgets stopped on an error, not the end
        fprintf(stderr, "copy: %s: %s\n", from, strerror(errno));
        goto cleanup;
    }
    ok = true;

cleanup:
    if (out != NULL && fclose(out) == EOF) {
        fprintf(stderr, "copy: %s: %s\n", to, strerror(errno));
        ok = false;
    }
    if (in != NULL) {
        fclose(in);
    }
    return ok;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "usage: %s FROM TO\n", argv[0]);
        return EXIT_FAILURE;
    }
    if (!copy_file(argv[1], argv[2])) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
```

```bash
./copy exercises/38/06-cleanup.c copy.txt
echo $?
```

Output:

    0

```bash
./copy notes.txt copy.txt
```

Output:

    copy: notes.txt: No such file or directory

```bash
./copy exercises/38/06-cleanup.c /dev/full
```

Output:

    copy: /dev/full: No space left on device

```bash
./copy exercises/38 copy.txt
```

Output:

    copy: exercises/38: Is a directory

How it works:

- **Everything starts empty.** `in` and `out` are `NULL`, and `ok` is
  `false`. All variables are declared before the first `goto`, so the
  jump never skips a declaration.
- **Every failure prints its message and jumps to `cleanup`.** Only the
  line `ok = true;`, reached when every step worked, changes the
  result.
- **`cleanup:` frees what exists.** A `NULL` pointer means that step
  never happened, so it is skipped. The cleanup runs on success too:
  there is one way out of the function, and every path takes it.
- **`fclose(out)` is still checked.** If it fails, the copy is not
  complete, and `ok` becomes `false` even after a successful loop.
- **`ferror(in)`** tells why `fgets` returned `NULL` (Chapter 36): end
  of file, or a read error. A folder opens on Linux, but reading it
  fails with "Is a directory", which is what the last run shows.
  Chapter 37's `count-lines` reported 0 lines and success for a folder,
  because it did not ask.
- **Silence on success.** `copy` prints nothing when it works, like
  `cp`; the exit status says it worked.

`goto` has a bad name, from old programs that jumped back and forth
until nobody could follow them. Used this way, only forward, only to
the cleanup at the end of the same function, it is the common pattern
in C code that has to be reliable; the Linux kernel is full of it. The
rules this book keeps:

- jump only forward, to a label near the end of the same function;
- one or two labels per function, named for what follows (`cleanup`);
- set every resource to an "empty" value (`NULL`, `list_init`) before
  the first `goto`;
- the cleanup code handles both cases: resource there, resource not
  there.

For a function with one resource, an early `return` with one `fclose`
is clear and fine. Use the cleanup label when there are two or more.

::: try-this
Add a third resource to `copy_file` in `exercises/38/06-cleanup.c`:
make `line` a block of 100 bytes from `malloc` instead of an array.
What has to change in the code before `cleanup:`, and what after it?
Compare with what would change in the version with five `return`s.
:::

## Mistakes in the program: `assert`

Everything so far is about failures that come from outside: input,
files, the system. A program must handle those, every time, in the
build that users run. A different kind of problem is a **mistake in
the program itself**: a function called with arguments that its own
code should never pass. `average` of no values, `stack_pop` on a
`NULL` stack, an index past the end that some loop got wrong.

For those, C has `assert` from `<assert.h>`. `assert(condition);` does
nothing when the condition is true. When it is false, it prints the
file, the line, the function and the condition, and stops the program
with `abort`. This is `exercises/38/07-assert.c`:

```c
// Chapter 38 example: assert for mistakes in the program itself. Calling
// average with no values is a bug in the calling code, not bad input, so
// average checks it with assert. The second call in main is that bug.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o assert exercises/38/07-assert.c
// Run:     ./assert

#include <assert.h>
#include <stddef.h>
#include <stdio.h>

// Returns the average of the count values. count must not be 0.
double average(const int *values, size_t count) {
    assert(values != NULL);
    assert(count > 0);

    int sum = 0;
    for (size_t i = 0; i < count; i++) {
        sum += values[i];
    }
    return (double) sum / count;
}

int main(void) {
    const int scores[4] = {70, 85, 90, 64};
    printf("Average of 4: %.2f\n", average(scores, 4));
    printf("Average of 0: %.2f\n", average(scores, 0));     // the bug
    return 0;
}
```

```bash
./assert
```

Output:

    Average of 4: 77.25
    assert: exercises/38/07-assert.c:14: average: Assertion `count > 0' failed.
    Aborted (core dumped)

```bash
echo $?
```

Output:

    134

The message names the condition that failed and where, which is where
to start looking. The program stopped at the moment the mistake
happened, not three functions later with a wrong number. 134 is the
status of a program stopped by `abort`.

### `assert` or a check?

| Situation | Use |
|---|---|
| The user typed `abc` where a number belongs | a check and a message |
| A file is missing, the disk is full | a check and a message |
| `malloc` returned `NULL` | a check: memory really can run out |
| `average` called with 0 values by your own code | `assert` |
| A pointer parameter that must never be `NULL` | `assert` |
| A `switch` that should cover every case reached the end | `assert` |

The question to ask: **could this happen if the program had no bugs?**
If yes, it is an error to handle. If it can happen only through a bug,
it is a mistake to `assert`. A user must never see an `Assertion
failed` because of something they typed.

This also answers which errors a function should check, the question
Chapter 35 left open. A function checks what can go wrong while it
runs (memory, files, the content of text it was given), and reports
it. It trusts what its header says the caller must pass: `stack_push`
does not check for a `NULL` stack, because passing one is the
caller's bug. Such a rule can be written in the header comment and, if
you like, guarded with an `assert`, but it is not handled.

### `NDEBUG`

When the name `NDEBUG` is defined, every `assert` is removed from the
program before it is compiled: it costs nothing and checks nothing.
`-DNDEBUG` on the command line defines it:

```bash
gcc -std=c17 -Wall -Wextra -pedantic -DNDEBUG -o assert exercises/38/07-assert.c
./assert
```

Output:

    Average of 4: 77.25
    Average of 0: -nan

Without the `assert`, `average` divides 0 by 0 and prints `-nan`, "not a
number". Release builds of many programs are made with `-DNDEBUG`, and
that has two consequences:

- **Never use `assert` for errors.** The check would be gone exactly
  in the build that users run.
- **Never put work inside `assert`.** `assert(parse_int(line, &n));`
  calls `parse_int` only when `NDEBUG` is not defined; with it, `n` is
  never set. Homework Problem 4 has this bug. The test programs of
  Chapter 35 put calls like `stack_push` inside `assert`, which works
  because tests are not compiled with `-DNDEBUG`; Chapter 39 builds a
  test checker that does not depend on that.

The book does not use `-DNDEBUG` for its examples, so every `assert`
stays active.

## A checklist

For every function you write that can fail:

1. Decide how it reports failure: `bool` and a pointer, `NULL`, or an
   enum when the caller needs to know which failure.
2. Write that in the comment above it, with what happens to the
   pointer arguments on failure.
3. Check every call inside it that can fail.
4. Clean up on every path: early `return` for one resource, one exit
   path with `goto cleanup` for more.

And for every program:

1. Messages to `stderr`, as `program: what failed: reason`.
2. `EXIT_FAILURE` when it did not do its job.
3. Numbers from text through `parse_int`.
4. `assert` only for mistakes in the program.

## Homework

Homework files are in `exercises/38/homework/`. Each starter compiles
and runs. `scores.txt` and `bad-scores.txt` there are input for
Problems 2 and 3.

::: homework
### Problem 1 — Read in range, checked

Open `exercises/38/homework/01-read-in-range.c`. `read_in_range` is
the one from Chapter 26, which reads with `sscanf` and takes `7abc` as
7. Change it to use `parse_int`, so that only a line that is one whole
number from `low` to `high` counts:

    Month (1 to 12): 7abc
    Enter a whole number from 1 to 12: 4.5
    Enter a whole number from 1 to 12: 13
    Enter a whole number from 1 to 12: 4
    Day (1 to 31):  31
    Month 4, day 31

### Problem 2 — Check every call

Open `exercises/38/homework/02-number-lines.c`. It copies a file with a
line number in front of each line, and checks none of its calls. Add a
check to every call that can fail, with a message
`number-lines: FILE: reason` on `stderr`, and `EXIT_FAILURE`:

```bash
./number-lines exercises/38/homework/scores.txt numbered.txt
./number-lines missing.txt numbered.txt
```

Output:

    number-lines: missing.txt: No such file or directory

```bash
./number-lines exercises/38/homework/scores.txt /dev/full
```

Output:

    number-lines: /dev/full: No space left on device

### Problem 3 — Score statistics

Open `exercises/38/homework/03-score-stats.c`. Write `print_stats`: read
one whole number per line from a file with `parse_int`, keep them in
the `int_list`, and print them sorted, with their average. A bad line
stops it with the file name and line number. The file and the list
both need cleaning up on every path; use `goto cleanup`:

```bash
./score-stats exercises/38/homework/scores.txt
```

Output:

    5 scores: 65 71 78 88 92
    Average: 78.80

```bash
./score-stats exercises/38/homework/bad-scores.txt
```

Output:

    score-stats: exercises/38/homework/bad-scores.txt:4: not a whole number: [8O]

### Problem 4 — Assert or check?

Open `exercises/38/homework/04-grades.c`. It uses `assert` both for
bad input and for a mistake in the program. Run it, then build it with
`-DNDEBUG` and run it again on the same input. Then fix it: a bad line
gets a message and the program goes on, and the exit status is
`EXIT_FAILURE` if any line was bad:

```bash
printf '95\n71\nabc\n150\n58\n' | ./grades
```

Output:

    95 A
    71 C
    grades: line 3: not a score from 0 to 100: [abc]
    grades: line 4: not a score from 0 to 100: [150]
    58 F

### Challenge — A calculator that cannot be fooled

Open `exercises/38/homework/05-calc.c`. `calc` takes a number, an
operator (`+ - x /`) and a number as arguments, and prints the
result. Every failure gets its own message and `EXIT_FAILURE`: a bad
number, an unknown operator, division by zero, and a result that does
not fit in an `int`:

```bash
./calc 6 x 7
```

Output:

    42

```bash
./calc 12 % 5
```

Output:

    calc: unknown operator: %

```bash
./calc 7 / 0
```

Output:

    calc: division by zero

```bash
./calc 2147483647 + 1
```

Output:

    calc: result does not fit in an int
:::

Stuck or finished? Open the
[homework solutions page](38-handling-errors-solutions.html).
