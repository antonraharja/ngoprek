# 37. Command-line arguments

The programs of Chapter 36 had their file names written into the code.
To read another file, you had to change the program and compile it
again. The tools you use in the terminal do not work that way. You
tell them what to do when you start them:

    head -n 3 lines.txt
    gcc -std=c17 -Wall -o args exercises/37/01-args.c

Every word after the program's name is a **command-line argument**.
This chapter covers:

1. `argc` and `argv`: how `main` receives the arguments.
2. How the shell splits a command line, and quoting.
3. Usage messages, the exit status, `EXIT_SUCCESS` and `EXIT_FAILURE`.
4. Turning an argument into a number.
5. Options such as `-n 5` and `--help`, parsed by hand.
6. File names as arguments: a line counter and a small `head`.

The examples are in `exercises/37/`. Each one is run with arguments,
which the `Run:` line in its header shows.

## `argc` and `argv`

`main` can take two parameters. This is `exercises/37/01-args.c`:

```c
// Chapter 37 example: the command-line arguments. argc counts them,
// including the program's own name; argv[0] is that name, argv[1] to
// argv[argc - 1] are the words typed after it, and argv[argc] is NULL.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o args exercises/37/01-args.c
// Run:     ./args hello "two words" 42

#include <stdio.h>

int main(int argc, char *argv[]) {
    printf("argc = %d\n", argc);
    for (int i = 0; i < argc; i++) {
        printf("argv[%d] = \"%s\"\n", i, argv[i]);
    }
    if (argv[argc] == NULL) {
        printf("argv[%d] = NULL\n", argc);
    }
    return 0;
}
```

Run with three arguments:

```bash
./args hello "two words" 42
```

Output:

    argc = 4
    argv[0] = "./args"
    argv[1] = "hello"
    argv[2] = "two words"
    argv[3] = "42"
    argv[4] = NULL

And with none:

```bash
./args
```

Output:

    argc = 1
    argv[0] = "./args"
    argv[1] = NULL

- **`int main(int argc, char *argv[])`** is the second form of `main`
  that C allows. The names are a convention: **arg**ument **c**ount
  and **arg**ument **v**ector (an old word for array). Write them this
  way; every C programmer reads them at once.
- **`argc`** counts the strings in `argv`, including the program's own
  name, so it is at least 1. The arguments you typed are `argc - 1`.
- **`argv`** is an array of pointers to strings. As a parameter it is
  really `char **argv` (Chapter 27), and you will see both spellings.
  The strings belong to the program until it ends; you may read them
  and pass them around without copying.
- **`argv[0]`** is the program's name as it was typed, here `./args`.
  The arguments start at `argv[1]`, so loops over them start at 1.
- **`argv[argc]` is `NULL`**: one pointer past the last argument, like
  the `'\0'` after a string.
- **`42` is a string**, `"42"`, like every argument. A number has to be
  converted, which is a section of its own below.

A program that takes no arguments keeps `int main(void)`.

## How the shell splits the line

The shell, not your program, cuts the command line into arguments.
Spaces separate them, and quotes keep words together:

```bash
./args "it's" '$HOME' "$HOME" exercises/36/*.txt
```

Output:

    argc = 6
    argv[0] = "./args"
    argv[1] = "it's"
    argv[2] = "$HOME"
    argv[3] = "/home/budi"
    argv[4] = "exercises/36/poem.txt"
    argv[5] = "exercises/36/stock.txt"
    argv[6] = NULL

- **The quotes are removed** before the program sees the argument.
  `"two words"` above arrived as `two words`.
- **Single quotes** keep everything inside exactly as typed.
  **Double quotes** still let the shell replace `$HOME` with the path
  of your home folder. A `'` inside double quotes is an ordinary
  character, so `"it's"` works.
- **`*` is expanded by the shell.** `exercises/36/*.txt` became one
  argument for each matching file, in alphabetical order. The program
  never sees the `*`. Quoted, it stays as it is:

  ```bash
  ./args 'exercises/36/*.txt'
  ```

  Output:

      argc = 2
      argv[0] = "./args"
      argv[1] = "exercises/36/*.txt"
      argv[2] = NULL

A file name with a space in it must be quoted, or it arrives as two
arguments: `./count-lines "my notes.txt"`.

## Usage messages and the exit status

When a program is started the wrong way, it should say how to start it
and end with a failure status. This is `exercises/37/02-greet.c`:

```c
// Chapter 37 example: a usage message and the exit status. Without
// names the program prints how to run it, on stderr, and ends with
// EXIT_FAILURE; otherwise it greets each name and ends with
// EXIT_SUCCESS. Check the status with echo $? after each run.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o greet exercises/37/02-greet.c
// Run:     ./greet Ana "Budi Santoso"

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s NAME...\n", argv[0]);
        return EXIT_FAILURE;
    }

    for (int i = 1; i < argc; i++) {
        printf("Hello, %s!\n", argv[i]);
    }
    return EXIT_SUCCESS;
}
```

Two runs:

```bash
./greet Ana "Budi Santoso"
```

Output:

    Hello, Ana!
    Hello, Budi Santoso!

```bash
./greet
```

Output:

    usage: ./greet NAME...

- **The usage line** follows the form of other tools: words in capitals
  stand for something you fill in, `...` means "one or more", and
  `[ ]`, used below, means "optional". `argv[0]` makes the line show
  the name the program was started with.
- **It goes to `stderr`**, like every message about a problem
  (Chapter 36).
- **`EXIT_FAILURE`** and **`EXIT_SUCCESS`**, from `<stdlib.h>`, are the
  standard names for the value `main` returns. On Linux they are 1 and
  0, and `return 0;` means the same as `return EXIT_SUCCESS;`. The
  tools in this book use the names from here on, because they say what
  the number means.

The value `main` returns is the program's **exit status**. Chapter 18
said that a value other than 0 tells whoever started the program that
it did not do its job. In the shell, `$?` holds the status of the last
command:

```bash
./greet; echo $?
```

Output:

    usage: ./greet NAME...
    1

```bash
./greet Ana > /dev/null; echo $?
```

Output:

    0

`;` runs two commands one after the other. `&&` runs the second only
when the first succeeded, which is how scripts use the status:

```bash
./greet Ana && echo "greet worked"
```

Output:

    Hello, Ana!
    greet worked

```bash
./greet && echo "greet worked"
```

Output:

    usage: ./greet NAME...

Chapter 38 continues with the exit status: which values tools use, and
how a program ends with the right one from deep inside its functions.

## Numbers from arguments

An argument is text, and Chapter 14 converted text with `atoi`. This
is `exercises/37/03-numbers.c`, which compares `atoi` with a checked
conversion:

```c
// Chapter 37 example: arguments are strings, so a number must be
// converted. atoi gives 0 for text that is not a number and stops
// quietly at the first character that does not fit. parse_int accepts
// only text that is a whole number from start to end, and says so.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o numbers exercises/37/03-numbers.c
// Run:     ./numbers 42 -7 abc 12abc 3.5 " 8 "

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// Converts text to an int in result. Returns false, and leaves result
// unchanged, when text is not a whole number with nothing after it.
// (Numbers too large for an int are not caught; Chapter 38 does that.)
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
    for (int i = 1; i < argc; i++) {
        int number = 0;
        printf("%-8s atoi: %3d   parse_int: ", argv[i], atoi(argv[i]));
        if (parse_int(argv[i], &number)) {
            printf("%d\n", number);
        } else {
            printf("not a whole number\n");
        }
    }
    return 0;
}
```

```bash
./numbers 42 -7 abc 12abc 3.5 " 8 " ""
```

Output:

    42       atoi:  42   parse_int: 42
    -7       atoi:  -7   parse_int: -7
    abc      atoi:   0   parse_int: not a whole number
    12abc    atoi:  12   parse_int: not a whole number
    3.5      atoi:   3   parse_int: not a whole number
     8       atoi:   8   parse_int: 8
             atoi:   0   parse_int: not a whole number

- **`atoi`** never complains. `abc` and the empty argument `""` give 0,
  as a real `0` would; `12abc` and `3.5` give the number at their
  start. For text you typed into your own program that is acceptable.
  For arguments from a user, `./repeat -n abc` would quietly mean
  `-n 0`.
- **`parse_int`** reads with `sscanf(text, "%d %c", ...)`. `%d` reads
  the number; `" %c"` then skips spaces and tries to read one more
  character. For a clean number there is none, and `sscanf` returns 1.
  For `12abc` it reads the `a` and returns 2; for `abc`, `%d` fails and
  it returns 0. Spaces before and after the number are allowed.
- **`parse_int` returns `bool` and hands the number back through a
  pointer**, the pattern of Chapter 26. `result` changes only on
  success, so a caller can set a default first.
- **One gap is left:** a number too large for an `int`, such as
  `99999999999`, is not caught: the C standard does not say what
  `sscanf` does with it. Chapter 38 replaces `parse_int`'s inside with `strtol`, which
  reports that too.

`atoi` is fine in examples; use `parse_int` for anything a user types.

## Options

Many tools take **options**: arguments that start with `-` and change
how the program works. Some stand alone, like `-u`; some take the next
argument as their value, like `-n 3`. This is
`exercises/37/04-repeat.c`:

```c
// Chapter 37 example: options parsed by hand. Arguments that start with
// '-' come first and are read one by one; "-n" takes the next argument
// as its value. The first argument that is not an option starts the
// words. --help prints the help on stdout and succeeds; a mistake
// prints a message and the usage line on stderr and fails.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o repeat exercises/37/04-repeat.c
// Run:     ./repeat -n 3 -u hello world

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

void print_usage(FILE *out, const char *program) {
    fprintf(out, "usage: %s [-n COUNT] [-u] WORD...\n", program);
}

void print_help(const char *program) {
    print_usage(stdout, program);
    printf("Prints the words COUNT times (default 2).\n");
    printf("  -n COUNT  how many times, 1 to 100\n");
    printf("  -u        in upper case\n");
    printf("  --help    show this help\n");
}

// Prints text in upper case, without a newline.
void print_upper(const char *text) {
    for (const char *p = text; *p != '\0'; p++) {
        putchar(toupper(*p));
    }
}

int main(int argc, char *argv[]) {
    int count = 2;
    bool upper = false;

    int i = 1;
    while (i < argc && argv[i][0] == '-') {
        if (strcmp(argv[i], "--help") == 0) {
            print_help(argv[0]);
            return EXIT_SUCCESS;
        } else if (strcmp(argv[i], "-u") == 0) {
            upper = true;
            i++;
        } else if (strcmp(argv[i], "-n") == 0) {
            if (i + 1 == argc) {
                fprintf(stderr, "%s: -n needs a number\n", argv[0]);
                return EXIT_FAILURE;
            }
            if (!parse_int(argv[i + 1], &count) || count < 1 || count > 100) {
                fprintf(stderr, "%s: -n: not a number from 1 to 100: %s\n", argv[0], argv[i + 1]);
                return EXIT_FAILURE;
            }
            i += 2;
        } else {
            fprintf(stderr, "%s: unknown option: %s\n", argv[0], argv[i]);
            print_usage(stderr, argv[0]);
            return EXIT_FAILURE;
        }
    }

    if (i == argc) {
        print_usage(stderr, argv[0]);
        return EXIT_FAILURE;
    }

    for (int round = 0; round < count; round++) {
        for (int w = i; w < argc; w++) {
            if (w > i) {
                putchar(' ');
            }
            if (upper) {
                print_upper(argv[w]);
            } else {
                fputs(argv[w], stdout);
            }
        }
        putchar('\n');
    }
    return EXIT_SUCCESS;
}
```

Some runs:

```bash
./repeat hello
```

Output:

    hello
    hello

```bash
./repeat -n 3 -u hello world
```

Output:

    HELLO WORLD
    HELLO WORLD
    HELLO WORLD

```bash
./repeat --help
```

Output:

    usage: ./repeat [-n COUNT] [-u] WORD...
    Prints the words COUNT times (default 2).
      -n COUNT  how many times, 1 to 100
      -u        in upper case
      --help    show this help

```bash
./repeat -x hi; echo $?
```

Output:

    ./repeat: unknown option: -x
    usage: ./repeat [-n COUNT] [-u] WORD...
    1

```bash
./repeat -n abc hi
```

Output:

    ./repeat: -n: not a number from 1 to 100: abc

- **The loop reads options while the argument starts with `-`.**
  `argv[i][0]` is the first character of argument `i`. The first
  argument that is not an option ends the loop, and `i` is then the
  index of the first word.
- **`i` moves on by 1 or 2.** `-u` is one argument. `-n` takes the next
  one too, so it first checks that there is a next one
  (`i + 1 == argc` means `-n` was last), then converts and checks the
  range, then moves past both with `i += 2`.
- **The defaults are set before the loop**: `count = 2` and
  `upper = false` hold unless an option changes them.
- **`--help` is a request, not a mistake.** The help goes to `stdout`
  and the status is success, so `./repeat --help > help.txt` works. A
  mistake gets a message and the short usage line on `stderr`, and
  fails.
- **Every error message starts with the program's name**, as
  `cat: nothing.txt: No such file or directory` does. When several
  tools run in one command, it shows which one complained.

Two things this hand-made parser does not do. A word that starts with
`-`, such as `-5`, is taken for an option:

```bash
./repeat -n 2 -5 degrees
```

Output:

    ./repeat: unknown option: -5
    usage: ./repeat [-n COUNT] [-u] WORD...

Many tools accept `--` to mean "no more options after this", and
cannot be confused that way; `./repeat` does not. And options must come
before the words.

POSIX, the standard that Linux and other Unix-like systems follow, has
a function for this job: `getopt` in `<unistd.h>`. It handles `--`,
combined options such as `-un 3`, and error messages. It is not part
of standard C, so a program that uses it does not compile with every C
compiler, and this book parses by hand. You will meet `getopt` in
other people's code, and its loop looks like the one above.

::: try-this
Add an option `-s SEPARATOR` to `exercises/37/04-repeat.c` that puts
`SEPARATOR` between the words instead of a space, so that
`./repeat -s ", " -n 1 a b c` prints `a, b, c`. Add it to the help.
:::

## File names as arguments

With `argv`, the files of Chapter 36 can come from the command line.
This is `exercises/37/05-count-lines.c`:

```c
// Chapter 37 example: file names as arguments. count-lines counts the
// lines of each file named on the command line, or of stdin when no
// file is named. A file that cannot be opened is reported on stderr and
// skipped; the exit status says whether every file worked.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o count-lines exercises/37/05-count-lines.c
// Run:     ./count-lines exercises/36/poem.txt exercises/36/stock.txt

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns the number of lines in in. A last line without '\n' counts.
long long count_lines(FILE *in) {
    long long lines = 0;
    int previous = '\n';
    int c = fgetc(in);
    while (c != EOF) {
        if (c == '\n') {
            lines++;
        }
        previous = c;
        c = fgetc(in);
    }
    if (previous != '\n') {
        lines++;
    }
    return lines;
}

int main(int argc, char *argv[]) {
    if (argc == 1) {
        printf("%lld\n", count_lines(stdin));
        return EXIT_SUCCESS;
    }

    int status = EXIT_SUCCESS;
    long long total = 0;
    for (int i = 1; i < argc; i++) {
        FILE *in = fopen(argv[i], "r");
        if (in == NULL) {
            fprintf(stderr, "count-lines: %s: %s\n", argv[i], strerror(errno));
            status = EXIT_FAILURE;
            continue;
        }
        long long lines = count_lines(in);
        fclose(in);
        printf("%6lld %s\n", lines, argv[i]);
        total += lines;
    }
    if (argc > 2) {
        printf("%6lld total\n", total);
    }
    return status;
}
```

Some runs:

```bash
./count-lines exercises/36/poem.txt exercises/36/stock.txt
```

Output:

         9 exercises/36/poem.txt
         6 exercises/36/stock.txt
        15 total

```bash
./count-lines exercises/36/poem.txt nothing.txt; echo $?
```

Output:

         9 exercises/36/poem.txt
    count-lines: nothing.txt: No such file or directory
         9 total
    1

```bash
./count-lines < exercises/36/poem.txt
```

Output:

    9

```bash
printf 'one\ntwo\nthree' | ./count-lines
```

Output:

    3

- **No file names means `stdin`.** `count_lines` takes a `FILE *`, so
  it counts an opened file or `stdin` alike. The program works with
  `<` and in a pipe, as Chapter 36 recommended for tools.
- **A file that cannot be opened does not stop the others.** The
  message names the tool, the file and the reason, in the form other
  tools use, with `strerror(errno)` from Chapter 36. `status` remembers
  that something failed, and `main` returns it at the end.
- **Each file is closed as soon as it is counted.** With
  `./count-lines exercises/*/*.c`, hundreds of files are named; only
  one is open at a time.
- **A last line without `'\n'` counts.** `printf 'one\ntwo\nthree'`
  ends without one, and `previous` remembers whether the last
  character was a `'\n'`. For an empty file, `previous` keeps its
  first value, `'\n'`, and the count stays 0.

On Linux, `fopen` can open a folder for reading; the first `fgetc`
then fails. `./count-lines exercises` reports 0 lines and success.
Telling the end of a file from a failed read takes `ferror`, in
Chapter 38.

The second tool prints the first lines of files, like the `head`
command used in Chapter 36. This is `exercises/37/06-head.c`:

```c
// Chapter 37 example: a small version of the head tool. It prints the
// first lines of each file, or of stdin when no file is named. -n sets
// how many lines (10 when it is not given). With more than one file,
// each one gets a header line.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o head exercises/37/06-head.c
// Run:     ./head -n 3 exercises/36/poem.txt exercises/36/stock.txt

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

// Copies the first count lines of in to stdout.
void print_head(FILE *in, int count) {
    int lines = 0;
    while (lines < count) {
        int c = fgetc(in);
        if (c == EOF) {
            break;
        }
        putchar(c);
        if (c == '\n') {
            lines++;
        }
    }
}

int main(int argc, char *argv[]) {
    int count = 10;
    int first = 1;      // index of the first file name

    if (argc > 1 && strcmp(argv[1], "-n") == 0) {
        if (argc == 2 || !parse_int(argv[2], &count) || count < 0) {
            fprintf(stderr, "usage: %s [-n COUNT] [FILE...]\n", argv[0]);
            return EXIT_FAILURE;
        }
        first = 3;
    }

    if (first == argc) {
        print_head(stdin, count);
        return EXIT_SUCCESS;
    }

    int status = EXIT_SUCCESS;
    bool several = argc - first > 1;
    for (int i = first; i < argc; i++) {
        FILE *in = fopen(argv[i], "r");
        if (in == NULL) {
            fprintf(stderr, "head: %s: %s\n", argv[i], strerror(errno));
            status = EXIT_FAILURE;
            continue;
        }
        if (several) {
            if (i > first) {
                putchar('\n');
            }
            printf("==> %s <==\n", argv[i]);
        }
        print_head(in, count);
        fclose(in);
    }
    return status;
}
```

Some runs:

```bash
./head -n 3 exercises/36/poem.txt exercises/36/stock.txt
```

Output:

    ==> exercises/36/poem.txt <==
    Rain on the tin roof,
    a kettle starts to sing,
    the cat goes to the window

    ==> exercises/36/stock.txt <==
    rice|12|1.25
    cooking oil|4|2.80
    eggs (box of 10)|7|1.90

```bash
./head -n 2 < exercises/36/stock.txt
```

Output:

    rice|12|1.25
    cooking oil|4|2.80

```bash
./head -n x; echo $?
```

Output:

    usage: ./head [-n COUNT] [FILE...]
    1

- **`-n` is only looked for in `argv[1]`**, which keeps the parsing to
  one `if`. `first` is the index of the first file name: 1 without
  `-n`, 3 with it.
- **`print_head` copies characters**, not lines, and counts the
  `'\n'`s, so the length of a line does not matter and no buffer is
  needed.
- **The header line** appears only when more than one file is named,
  as in the real `head`. `several` is computed once, before the loop.
- **`-n 0`** is allowed and prints nothing, which the real `head` does
  too.

::: try-this
Run `./head -n 1 exercises/*/homework/solutions/01-*.c` to see the
first line of every first solution in the book so far. Then send the
output of one tool into the other with a pipe:
`./count-lines exercises/*/*.c | ./head -n 5`.
:::

## Back to Word Frequency

Project 5 ended with "taking the file name or the number 10 from the
command line (Chapter 37)". Everything for that is now in place:

- `main` becomes `int main(int argc, char *argv[])`, with an option
  `-n COUNT` in place of `TOP_COUNT`, checked with `parse_int`.
- An optional `FILE` argument is opened with `fopen`; without it, the
  program reads `stdin`, so `<` still works.
- `read_line` takes a `FILE *`, the change of the Chapter 36
  challenge.
- The word and its count are one struct, sorted with `qsort`, as in
  the challenge of Chapter 32.

The challenge of this chapter puts it together:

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

## Homework

Homework files are in `exercises/37/homework/`. Each starter compiles
and runs as it is. Run them from `~/c-work` with arguments, as the
`Run:` line in each file shows, and check the exit status with
`echo $?`.

::: homework
### Problem 1 — Sum

Open `exercises/37/homework/01-sum.c`. Add up the whole numbers given
as arguments. A usage line when there are none, and a message that
names a bad argument:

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

### Problem 2 — Count lines, words and bytes

Open `exercises/37/homework/02-wc.c`. Write a small `wc`: lines, words
and bytes for each file, a total for several files, and `stdin` when
there is no file:

```bash
./wc exercises/36/poem.txt exercises/36/stock.txt
```

Output:

          9      43     208 exercises/36/poem.txt
          6      10      91 exercises/36/stock.txt
         15      53     299 total

### Problem 3 — Find text in files

Open `exercises/37/homework/03-find-text.c`. Write
`find-text [-i] TEXT FILE...`, which prints each line that contains
`TEXT` as `NAME:NUMBER: LINE`. `-i` ignores upper and lower case:

```bash
./find-text -i RAIN exercises/36/poem.txt exercises/36/stock.txt
```

Output:

    exercises/36/poem.txt:1: Rain on the tin roof,

### Problem 4 — Fix the shout

Open `exercises/37/homework/04-fix-shout.c`. It compiles without a
warning, but has four mistakes: one crashes it, one is in a check that
never fires, and two are in where and how it reports wrong usage. Fix
it so that it prints:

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

### Challenge — Word frequency with arguments

Open `exercises/37/homework/05-word-freq.c`. The counting is finished;
change `main` to take `[-n COUNT] [FILE]`, with a usage line for wrong
arguments and a message for a file that cannot be opened. Free
everything on every path, and check with AddressSanitizer.
:::

Stuck or finished? Open the
[homework solutions page](37-command-line-arguments-solutions.html).
