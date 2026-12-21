# 37. Command-line arguments — Homework solutions

The `.c` solution files are in `exercises/37/homework/solutions/`.

## Problem 1 — Sum

**Problem.** Add up the whole numbers given as arguments.

**How to think about it.** Check the usage first: with `argc < 2`
there is nothing to add, and the program says so on `stderr`. Then one
loop from `argv[1]` to `argv[argc - 1]`, converting each argument with
`parse_int` before adding it. The first bad argument ends the program,
so it never prints a total that silently skipped something. The total
is a `long long`: several large `int`s can add up to more than an
`int` holds.

**Worked solution.**

```c
// Homework 37, problem 1 -- solution.
//
// The usage check comes first, so the loop only runs with at least one
// number. Each argument is converted before it is added; the first one
// that is not a whole number stops the program with a message naming
// it. The total is a long long, so many large ints do not overflow it.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// Converts text to an int in result. Returns false, and leaves result
// unchanged, when text is not a whole number with nothing after it.
bool parse_int(const char *text, int *result) {
    int value = 0;
    char extra = '\0';
    if (sscanf(text, "%d %c", &value, &extra) != 1) {
        return false;
    }
    *result = value;
    return true;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s NUMBER...\n", argv[0]);
        return EXIT_FAILURE;
    }

    long long total = 0;
    for (int i = 1; i < argc; i++) {
        int number = 0;
        if (!parse_int(argv[i], &number)) {
            fprintf(stderr, "sum: not a whole number: %s\n", argv[i]);
            return EXIT_FAILURE;
        }
        total += number;
    }
    printf("%lld\n", total);
    return EXIT_SUCCESS;
}
```

```bash
./sum 3 4 5
```

Output:

    12

```bash
./sum 10 -2.5 x
```

Output:

    sum: not a whole number: -2.5

```bash
./sum; echo $?
```

Output:

    usage: ./sum NUMBER...
    1

```bash
./sum 2147483647 1
```

Output:

    2147483648

`-2.5` is reported, not `x`, because the program stops at the first bad
argument. The last run shows why the total is a `long long`: 2147483647
is the largest `int`.

**Common mistakes.**

- Starting the loop at 0. `parse_int("./sum", ...)` fails, and every
  run reports the program's own name as a bad number.
- Using `atoi`. `./sum 10 x` then prints 10, as if `x` were 0.
- Printing the usage with `printf`. It works in the terminal, but
  `./sum > total.txt` then hides the message in the file.

## Problem 2 — Count lines, words and bytes

**Problem.** A small `wc` for files and for `stdin`.

**How to think about it.** Split the work in two. `count_stream` counts
one stream and knows nothing about file names; `main` decides which
streams to count, opens and closes them, prints and adds up. Counting
lines and bytes is one `if` and one `++` per character. Words need one
piece of state: was the previous character inside a word? A word
starts at a non-space character that follows a space, or that is the
first character. The three counts travel together in a struct, so the
function can return them as one value, and the total is one more
struct.

**Worked solution.**

```c
// Homework 37, problem 2 -- solution.
//
// count_stream reads one character at a time. Every character is a
// byte, every '\n' ends a line, and a word starts where a non-space
// character follows a space; in_word remembers which side of a word
// the previous character was on. Because the function takes a FILE *,
// main can give it stdin or an opened file. print_counts prints one
// line, with a name or without. Files that fail are skipped, and the
// status remembers that one failed.

#include <ctype.h>
#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct counts {
    long long lines;
    long long words;
    long long bytes;
};

// Counts the lines, words and bytes of in.
struct counts count_stream(FILE *in) {
    struct counts c = {0};
    bool in_word = false;
    int ch = fgetc(in);
    while (ch != EOF) {
        c.bytes++;
        if (ch == '\n') {
            c.lines++;
        }
        bool space = isspace(ch);
        if (!space && !in_word) {
            c.words++;
        }
        in_word = !space;
        ch = fgetc(in);
    }
    return c;
}

// Prints the three counts, then name when it is not NULL.
void print_counts(struct counts c, const char *name) {
    printf("%7lld %7lld %7lld", c.lines, c.words, c.bytes);
    if (name != NULL) {
        printf(" %s", name);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc == 1) {
        print_counts(count_stream(stdin), NULL);
        return EXIT_SUCCESS;
    }

    int status = EXIT_SUCCESS;
    struct counts total = {0};
    for (int i = 1; i < argc; i++) {
        FILE *in = fopen(argv[i], "r");
        if (in == NULL) {
            fprintf(stderr, "wc: %s: %s\n", argv[i], strerror(errno));
            status = EXIT_FAILURE;
            continue;
        }
        struct counts c = count_stream(in);
        fclose(in);
        print_counts(c, argv[i]);
        total.lines += c.lines;
        total.words += c.words;
        total.bytes += c.bytes;
    }
    if (argc > 2) {
        print_counts(total, "total");
    }
    return status;
}
```

```bash
./wc exercises/36/poem.txt exercises/36/stock.txt
```

Output:

          9      43     208 exercises/36/poem.txt
          6      10      91 exercises/36/stock.txt
         15      53     299 total

```bash
printf 'a b\nc\n' | ./wc
```

Output:

          2       3       6

```bash
./wc exercises/36/poem.txt nothing.txt; echo $?
```

Output:

          9      43     208 exercises/36/poem.txt
    wc: nothing.txt: No such file or directory
          9      43     208 total
    1

The numbers match the real `wc` of Ubuntu, which prints the same three
counts with less space between them. The empty line of the poem holds
only `'\n'`, a space character, so it adds a line and a byte but no
word.

- **`struct counts` is returned by value.** It holds three plain
  numbers, the "small struct" case of Chapter 32.
- **`print_counts(c, NULL)`** prints without a name. `NULL` is the
  usual way to say "no string".

**Common mistakes.**

- Counting a word at every space. Two spaces in a row, or a line that
  starts with a space, then add words that are not there.
- Counting words in `main` instead of in a function. The code for
  `stdin` and the code for a file then have to be written twice.
- `return EXIT_FAILURE;` at the first file that cannot be opened. The
  other files are then not counted. Remember the failure in `status`
  and go on.

## Problem 3 — Find text in files

**Problem.** Print every line of the named files that contains a text,
optionally ignoring case.

**How to think about it.** First the arguments: an optional `-i` in
`argv[1]`, then `TEXT`, then at least one file. `first` is the index
of `TEXT`, so "at least one file after it" is `argc - first >= 2`.
Then one function searches one open stream, with the name only for
printing. For `-i`, compare lower-case copies: `TEXT` is lowered once,
before the loop; each line is lowered into a second buffer used only
for `strstr`, so the line is printed as it is in the file.

**Worked solution.**

```c
// Homework 37, problem 3 -- solution.
//
// The option, if there is one, must be argv[1]; first then says where
// TEXT is, and the files follow it. find_in_file searches one open
// file, so main only opens, reports and closes. For -i, TEXT is lowered
// once, before the loop, and each line is lowered into a second buffer
// that is only used for strstr; the original line is what gets printed.

#include <ctype.h>
#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Writes a lower-case copy of text into out, cut to fit size.
void lower_into(char *out, size_t size, const char *text) {
    size_t i = 0;
    while (text[i] != '\0' && i + 1 < size) {
        out[i] = (char) tolower(text[i]);
        i++;
    }
    out[i] = '\0';
}

// Prints the lines of in that contain text, as name:number: line. With
// ignore_case, text must already be in lower case.
void find_in_file(FILE *in, const char *name, const char *text, bool ignore_case) {
    char line[200] = "";
    char lower[200] = "";
    int number = 0;
    while (fgets(line, sizeof line, in) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        number++;
        const char *haystack = line;
        if (ignore_case) {
            lower_into(lower, sizeof lower, line);
            haystack = lower;
        }
        if (strstr(haystack, text) != NULL) {
            printf("%s:%d: %s\n", name, number, line);
        }
    }
}

int main(int argc, char *argv[]) {
    bool ignore_case = false;
    int first = 1;      // index of TEXT
    if (argc > 1 && strcmp(argv[1], "-i") == 0) {
        ignore_case = true;
        first = 2;
    }
    if (argc - first < 2 || argv[first][0] == '-') {
        fprintf(stderr, "usage: %s [-i] TEXT FILE...\n", argv[0]);
        return EXIT_FAILURE;
    }

    char text[200] = "";
    if (ignore_case) {
        lower_into(text, sizeof text, argv[first]);
    } else {
        snprintf(text, sizeof text, "%s", argv[first]);
    }

    int status = EXIT_SUCCESS;
    for (int i = first + 1; i < argc; i++) {
        FILE *in = fopen(argv[i], "r");
        if (in == NULL) {
            fprintf(stderr, "find-text: %s: %s\n", argv[i], strerror(errno));
            status = EXIT_FAILURE;
            continue;
        }
        find_in_file(in, argv[i], text, ignore_case);
        fclose(in);
    }
    return status;
}
```

```bash
./find-text -i RAIN exercises/36/poem.txt exercises/36/stock.txt
```

Output:

    exercises/36/poem.txt:1: Rain on the tin roof,

```bash
./find-text small exercises/36/poem.txt exercises/36/stock.txt
```

Output:

    exercises/36/poem.txt:5: small rivers down the glass.
    exercises/36/poem.txt:9: a small piece of the sky.

```bash
./find-text the; echo $?
```

Output:

    usage: ./find-text [-i] TEXT FILE...
    1

The output form `NAME:NUMBER: LINE` is what `grep -n` prints for
several files.

**Common mistakes.**

- Lowering the line in place and printing it. The output then shows
  `rain on the tin roof,` instead of the line in the file.
- Lowering only the line, not `TEXT`. `-i RAIN` then never matches,
  because a lowered line has no capitals.
- `argc < 3` as the only check. `./find-text -i the` passes it: `the`
  is taken as `TEXT`, no file is left, and the program searches nothing
  and reports success.

## Problem 4 — Fix the shout

**Problem.** Four mistakes in a short program that uses `argv`.

**How to think about it.** Run it both ways first. With arguments,
AddressSanitizer reports a `SEGV` in `print_upper`, on an address of
0: a read through a `NULL` pointer. The only pointer `print_upper`
gets is an element of `argv`, and the only `NULL` in `argv` is
`argv[argc]`. So the loop goes one step too far: `i <= argc`. Without
arguments, the program crashes the same way instead of printing the
usage, so the check above the loop never fires: `argc` is never below
1. The other two mistakes are in what happens once the check does
fire.

**Worked solution.**

```c
// Homework 37, problem 4 -- solution.
//
// The four mistakes:
// 1. argc < 1 is never true: argc counts the program's name, so it is
//    at least 1. "No words" is argc < 2.
// 2. The usage went to stdout with EXIT_SUCCESS. It is an error
//    message, so it goes to stderr, and the status is EXIT_FAILURE.
// 3. The loop started at 0, so the program's own name was printed.
//    The words start at argv[1].
// 4. The loop ran while i <= argc, so its last round read argv[argc],
//    which is NULL; print_upper then read through a NULL pointer, and
//    AddressSanitizer reported a SEGV. The words end at argv[argc - 1].
// With the loop starting at 1, the space goes before every word but
// the first: i > 1.

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

// Prints text in upper case, without a newline.
void print_upper(const char *text) {
    for (const char *p = text; *p != '\0'; p++) {
        putchar(toupper(*p));
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s WORD...\n", argv[0]);
        return EXIT_FAILURE;
    }

    for (int i = 1; i < argc; i++) {
        if (i > 1) {
            putchar(' ');
        }
        print_upper(argv[i]);
    }
    putchar('\n');
    return EXIT_SUCCESS;
}
```

```bash
./shout hello "big world"
```

Output:

    HELLO BIG WORLD

```bash
./shout; echo $?
```

Output:

    usage: ./shout WORD...
    1

The four changes, in the order the comment lists them:

| Was | Is | Why |
|---|---|---|
| `argc < 1` | `argc < 2` | `argc` counts the program's name |
| `printf(...)`, `EXIT_SUCCESS` | `fprintf(stderr, ...)`, `EXIT_FAILURE` | a usage error is an error |
| `int i = 0` | `int i = 1` | `argv[0]` is the program, not a word |
| `i <= argc` | `i < argc` | `argv[argc]` is `NULL` |

**Common mistakes.**

- Fixing only `i <= argc`. The crash is gone, and the output becomes
  `./SHOUTHELLO BIG WORLD`, with the program's name in it.
- Changing the space check to `i > 0` along with the start. With the
  loop starting at 1, that puts a space before the first word.
- Leaving the usage on `stdout`. The output looks right, but
  `./shout; echo $?` then prints 0, and a script cannot tell that it
  failed.

## Challenge — Word frequency with arguments

**Problem.** Give the word counter an option `-n COUNT` and an optional
file name.

**How to think about it.** Do the arguments in two steps. First parse
and check them all, without opening anything: an optional `-n COUNT`
in `argv[1]` and `argv[2]`, then at most one more argument. Only then
open the file, if one was named. That order keeps the error paths
short: a usage error returns before anything needs closing or freeing.

`in` starts as `stdin` and becomes the opened file when there is a
name, so `count_words` is called once for both cases. After it,
close the file, but only if it was opened by the program: `stdin`
belongs to whoever started it.

**Worked solution.** Only `main` is new; the rest is the starter.

```c
int main(int argc, char *argv[]) {
    int top = 10;
    int first = 1;      // index of FILE, if there is one
    if (argc > 1 && strcmp(argv[1], "-n") == 0) {
        if (argc == 2 || !parse_int(argv[2], &top) || top < 1) {
            fprintf(stderr, "usage: %s [-n COUNT] [FILE]\n", argv[0]);
            return EXIT_FAILURE;
        }
        first = 3;
    }
    if (argc - first > 1 || (first < argc && argv[first][0] == '-')) {
        fprintf(stderr, "usage: %s [-n COUNT] [FILE]\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *in = stdin;
    if (first < argc) {
        in = fopen(argv[first], "r");
        if (in == NULL) {
            fprintf(stderr, "word-freq: %s: %s\n", argv[first], strerror(errno));
            return EXIT_FAILURE;
        }
    }

    struct word_list words;
    word_list_init(&words);
    int total = 0;
    bool counted = count_words(in, &words, &total);
    if (in != stdin) {
        fclose(in);
    }
    if (!counted) {
        fprintf(stderr, "Not enough memory.\n");
        word_list_free(&words);
        return EXIT_FAILURE;
    }

    print_report(&words, total, top);
    word_list_free(&words);
    return EXIT_SUCCESS;
}
```

The whole program is in
`exercises/37/homework/solutions/05-word-freq.c`.

```bash
./word-freq -n 5 projects/05-word-frequency/sample.txt
```

Output:

    182 words, 105 different
     1. the          29
     2. and          9
     3. in           5
     4. river        5
     5. a            4

```bash
printf "The cat and the dog\n" | ./word-freq -n 2
```

Output:

    5 words, 4 different
     1. the          2
     2. and          1

```bash
./word-freq -n 3 nothing.txt; echo $?
```

Output:

    word-freq: nothing.txt: No such file or directory
    1

```bash
./word-freq -n 3 a b
```

Output:

    usage: ./word-freq [-n COUNT] [FILE]

Without arguments, `./word-freq < projects/05-word-frequency/sample.txt`
prints the same top 10 as project 5. Compiled with
`-g -fsanitize=address`, every one of these runs ends with no report.

- **`argc - first > 1`** means more than one argument after the
  options. `first < argc && argv[first][0] == '-'` catches an unknown
  option such as `-x`, which would otherwise be taken as a file name.
- **`counted` keeps the result** of `count_words` so the file can be
  closed before the result is acted on, on both paths.

**Common mistakes.**

- `fclose(stdin)` when no file was named. It does no harm at the end of
  this program, but a function that closes a stream it did not open
  breaks every caller that wants to read on.
- Opening the file before checking the rest of the arguments. A usage
  error then has to close it, and the check for each later mistake
  grows.
- Ignoring what `parse_int` returns and checking only `top < 1`.
  `parse_int` leaves `top` at 10 when it fails, so `-n abc` runs with
  the default instead of being reported.

## Done?

You can now read the command line through `argc` and `argv`, know how
the shell splits and quotes it, print a usage line on `stderr` and end
with `EXIT_FAILURE`, check numbers from arguments, parse options by
hand, and write tools that take file names or read `stdin`. The next
chapter, [Handling errors](38-handling-errors.html), looks at errors as
a whole: `strtol`, `errno` and `ferror`, exit statuses, and how
functions report failure to their callers.
