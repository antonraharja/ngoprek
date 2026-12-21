# 36. Files — Homework solutions

The `.c` solution files are in `exercises/36/homework/solutions/`.

## Problem 1 — A shopping list file

**Problem.** Write a list to a file, one numbered item per line.

**How to think about it.** Every file job has the same three steps:
open and check, read or write, close. For writing, the close is
checked too, because the last buffered lines are written there. The
numbers start at 1 while the index starts at 0, so each line prints
`i + 1`, a `size_t`, with `%zu`.

**Worked solution.**

```c
// Homework 36, problem 1 -- solution.
//
// save_list follows the three steps of every file job: open and check
// for NULL, write, close and check. The numbers start at 1, so each
// line prints i + 1. perror names the file, so the message says which
// path failed and why.

#include <stdbool.h>
#include <stdio.h>

// Prints every line of path. Returns false when it cannot be opened.
bool print_file(const char *path) {
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        perror(path);
        return false;
    }
    char line[100] = "";
    while (fgets(line, sizeof line, in) != NULL) {
        fputs(line, stdout);
    }
    fclose(in);
    return true;
}

// Writes the items to path as a numbered list. Returns false when the
// file cannot be written.
bool save_list(const char *path, const char *const items[], size_t count) {
    FILE *out = fopen(path, "w");
    if (out == NULL) {
        perror(path);
        return false;
    }
    for (size_t i = 0; i < count; i++) {
        fprintf(out, "%zu. %s\n", i + 1, items[i]);
    }
    if (fclose(out) == EOF) {
        perror(path);
        return false;
    }
    return true;
}

int main(void) {
    const char *path = "shopping.txt";
    const char *items[4] = {"rice", "eggs", "cooking oil", "bananas"};

    if (!save_list(path, items, 4)) {
        fprintf(stderr, "Could not save the list.\n");
        return 1;
    }
    printf("Saved 4 items to %s.\n", path);

    if (!print_file(path)) {
        return 1;
    }
    return 0;
}
```

    Saved 4 items to shopping.txt.
    1. rice
    2. eggs
    3. cooking oil
    4. bananas

With `"no-such-folder/shopping.txt"`, `fopen` fails, and the two
messages go to `stderr`:

    no-such-folder/shopping.txt: No such file or directory
    Could not save the list.

`perror` in `save_list` says what went wrong; the message in `main`
says what that meant for the program.

**Common mistakes.**

- Writing with `fputs(items[i], out)` and no number or `'\n'`. `fputs`
  adds nothing, so the whole list ends up on one line.
- Using `"a"` instead of `"w"`. Each run then adds another four lines
  to the file.
- Forgetting `fclose`. Here the library closes the file when `main`
  returns, so the output looks right, but `print_file` runs before
  that: it opens the file while the lines may still be in the buffer.

## Problem 2 — The longest line

**Problem.** Find the number and the text of the longest line in a
file.

**How to think about it.** This is the "best so far" loop of Chapter
20 over the lines of a file. The function needs to remember three
things: the number of the best line, its length and its text. The text
must be copied, because `line` is overwritten by the next `fgets`. The
length is measured after the strip, so a `'\n'` or `'\r'` is not
counted. `>` and not `>=` keeps the first of several equally long
lines.

**Worked solution.**

```c
// Homework 36, problem 2 -- solution.
//
// The loop of Chapter 18 on a file, with a "longest so far" as in
// Chapter 20. The comparison is >, not >=, so the first of several
// equally long lines stays. The line is copied with snprintf, because
// line is overwritten by the next fgets.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

// Finds the longest line of path. Stores its number (from 1) in number
// and a copy of it in longest. Returns false when path cannot be opened.
bool longest_line(const char *path, int *number, char *longest, size_t size) {
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        perror(path);
        return false;
    }

    char line[100] = "";
    int current = 0;
    size_t best_length = 0;
    *number = 0;
    longest[0] = '\0';
    while (fgets(line, sizeof line, in) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        current++;
        size_t length = strlen(line);
        if (*number == 0 || length > best_length) {
            *number = current;
            best_length = length;
            snprintf(longest, size, "%s", line);
        }
    }

    fclose(in);
    return true;
}

int main(void) {
    const char *paths[2] = {"exercises/36/poem.txt", "missing.txt"};

    for (size_t i = 0; i < 2; i++) {
        int number = 0;
        char longest[100] = "";
        if (longest_line(paths[i], &number, longest, sizeof longest)) {
            printf("Line %d is the longest (%zu characters): %s\n",
                   number, strlen(longest), longest);
        }
    }
    return 0;
}
```

    Line 5 is the longest (28 characters): small rivers down the glass.
    missing.txt: No such file or directory

`*number == 0` is true only for the first line, so the first line is
always taken as the best so far, even when it is empty. For an empty
file, the loop never runs, and the result is line 0 with an empty text.

**Common mistakes.**

- Storing a pointer to `line` instead of copying it. After the loop,
  `line` holds the last line read, and that is what gets printed.
- Measuring before the strip. Every length is then one more, and with
  Windows line endings two more.
- Returning without `fclose` when a check inside the loop fails. Every
  path out of a function that opened a file must close it.

## Problem 3 — A score list that remembers

**Problem.** Load a `struct int_list` from a file, and save it back.

**How to think about it.** `list_load` has three kinds of outcome. The
file opens: read every line. The file does not exist: that is the
first run, and the list stays empty. Anything else (no permission, a
folder with that name): a real error. `errno` tells the second from
the third: `ENOENT` means "no such file or directory". It must be read
right after `fopen` fails, before any other call. Inside the loop,
each line must be a number; a line that is not is an error with a line
number, and the file is closed before the function returns.
`list_save` replaces the whole file with `"w"`: the list in memory
already holds the old scores and the new one.

**Worked solution.**

```c
// Homework 36, problem 3 -- solution.
//
// list_load tells a missing file apart from other errors with errno:
// ENOENT means "no such file or directory", which for this program only
// means that no score was saved yet. errno is read right after fopen,
// before any other call can change it. Every line must hold a number;
// sscanf checks it, and the line number goes into the message. The
// file is closed on every path out of the loop. list_save writes with
// "w", so the old file is replaced by the whole list.

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct int_list {
    int *data;
    size_t count;
    size_t capacity;
};

// Makes the list empty. Call once before the first list_append.
void list_init(struct int_list *list) {
    list->data = NULL;
    list->count = 0;
    list->capacity = 0;
}

// Adds value at the end, growing the block when it is full. Returns
// false, and changes nothing, when there is not enough memory.
bool list_append(struct int_list *list, int value) {
    if (list->count == list->capacity) {
        size_t new_capacity = 4;
        if (list->capacity > 0) {
            new_capacity = list->capacity * 2;
        }
        int *bigger = realloc(list->data, new_capacity * sizeof *bigger);
        if (bigger == NULL) {
            return false;
        }
        list->data = bigger;
        list->capacity = new_capacity;
    }
    list->data[list->count] = value;
    list->count++;
    return true;
}

void list_print(const struct int_list *list) {
    printf("[");
    for (size_t i = 0; i < list->count; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("%d", list->data[i]);
    }
    printf("] (%zu used, capacity %zu)\n", list->count, list->capacity);
}

// Frees the block and makes the list empty again.
void list_free(struct int_list *list) {
    free(list->data);
    list_init(list);
}

// Appends the numbers in path to list. A missing file adds nothing.
// Returns false on any other problem.
bool list_load(struct int_list *list, const char *path) {
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        if (errno == ENOENT) {
            return true;        // nothing saved yet
        }
        perror(path);
        return false;
    }

    char line[50] = "";
    int number = 0;
    while (fgets(line, sizeof line, in) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        number++;
        int value = 0;
        if (sscanf(line, "%d", &value) != 1) {
            fprintf(stderr, "%s:%d: not a number: %s\n", path, number, line);
            fclose(in);
            return false;
        }
        if (!list_append(list, value)) {
            fprintf(stderr, "Not enough memory.\n");
            fclose(in);
            return false;
        }
    }

    fclose(in);
    return true;
}

// Writes the numbers in list to path, one per line. Returns false when
// the file cannot be written.
bool list_save(const struct int_list *list, const char *path) {
    FILE *out = fopen(path, "w");
    if (out == NULL) {
        perror(path);
        return false;
    }
    for (size_t i = 0; i < list->count; i++) {
        fprintf(out, "%d\n", list->data[i]);
    }
    if (fclose(out) == EOF) {
        perror(path);
        return false;
    }
    return true;
}

int main(void) {
    const char *path = "score-list.txt";
    struct int_list scores;
    list_init(&scores);

    if (!list_load(&scores, path)) {
        list_free(&scores);
        return 1;
    }

    char line[50] = "";
    int score = 0;
    printf("New score: ");
    if (fgets(line, sizeof line, stdin) == NULL || sscanf(line, "%d", &score) != 1) {
        fprintf(stderr, "\nNo score given; nothing saved.\n");
        list_free(&scores);
        return 1;
    }
    if (!list_append(&scores, score)) {
        fprintf(stderr, "Not enough memory.\n");
        list_free(&scores);
        return 1;
    }
    if (!list_save(&scores, path)) {
        list_free(&scores);
        return 1;
    }

    long long total = 0;
    for (size_t i = 0; i < scores.count; i++) {
        total += scores.data[i];
    }
    printf("Scores: ");
    list_print(&scores);
    printf("Average: %.1f\n", (double) total / (double) scores.count);

    list_free(&scores);
    return 0;
}
```

Three runs, then a file with a word in it:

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

```bash
./scores
```

Output:

    New score: 71
    Scores: [80, 92, 71] (3 used, capacity 4)
    Average: 81.0

```bash
cat score-list.txt
```

Output:

    80
    92
    71

```bash
echo abc > score-list.txt
./scores
```

Output:

    score-list.txt:1: not a number: abc

`echo abc > score-list.txt` replaces the file with one line, `abc`. The
program stops before it asks for a score, so the bad file is not
overwritten with a list that lost the old scores.

**Common mistakes.**

- Treating every `fopen` failure as "no file yet". If `score-list.txt`
  cannot be read for another reason, the program starts with an empty
  list and `list_save` then replaces the old scores.
- Calling `perror` or `printf` before testing `errno == ENOENT`. Those
  calls may change `errno`.
- Opening with `"a"` in `list_save`. The file then holds the old scores
  twice, because the list already contains them.
- Returning `false` from inside the loop without `fclose(in)`.

## Problem 4 — Grades with bad lines

**Problem.** Read `name|score` records, skip and report the bad ones.

**How to think about it.** Each line is one `sscanf` call and a few
checks. The rules for a good line: a name of at least one character
that is not `|`, a `|`, a whole number from 0 to 100, and nothing
after it. `%19[^|]` and `%d` cover the first three; the range is an
`if` after `sscanf`. "Nothing after it" needs a trick: `" %c"` at the
end of the format skips spaces and then reads one more character. On a
good line there is none, so `sscanf` returns 2; when anything follows
the number, it returns 3.

**Worked solution.**

```c
// Homework 36, problem 4 -- solution.
//
// Each line is read with fgets and checked by one sscanf call. The
// format "%19[^|]|%d %c" asks for a name of up to 19 characters that
// are not '|', a '|', a number, and then, after any spaces, one more
// character. A good line stops after the number, so sscanf returns 2.
// "Sari|95 points" returns 3, because 'p' was read; "Mei|" returns 1,
// because no number follows; "|77" returns 0, because %[ needs at least
// one character. The range is checked after sscanf succeeded. Bad
// lines go to stderr, so the results on stdout stay clean.

#include <stdio.h>
#include <string.h>

int main(void) {
    const char *path = "exercises/36/homework/grades.txt";
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        perror(path);
        return 1;
    }

    char line[100] = "";
    int number = 0;
    int count = 0;
    long long total = 0;
    while (fgets(line, sizeof line, in) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        number++;

        char name[20] = "";
        int score = 0;
        char extra = '\0';
        if (sscanf(line, "%19[^|]|%d %c", name, &score, &extra) != 2
                || score < 0 || score > 100) {
            fprintf(stderr, "%s:%d: skipped: %s\n", path, number, line);
            continue;
        }
        printf("%-8s %3d\n", name, score);
        count++;
        total += score;
    }
    fclose(in);

    if (count > 0) {
        printf("%d grades, average %.1f\n", count, (double) total / count);
    } else {
        printf("No grades.\n");
    }
    return 0;
}
```

In the terminal:

    Ana       82
    Budi      75
    exercises/36/homework/grades.txt:3: skipped: Keiko 91
    exercises/36/homework/grades.txt:4: skipped: Mei|
    Rina      68
    exercises/36/homework/grades.txt:6: skipped: |77
    exercises/36/homework/grades.txt:7: skipped: Dewi|abc
    Tono      88
    exercises/36/homework/grades.txt:9: skipped: Sari|95 points
    exercises/36/homework/grades.txt:10: skipped: Joko|105
    Lina      90
    5 grades, average 80.6

And with `stderr` thrown away:

```bash
./grades 2> /dev/null
```

Output:

    Ana       82
    Budi      75
    Rina      68
    Tono      88
    Lina      90
    5 grades, average 80.6

What `sscanf` returns for each bad line:

| Line | Returns | Why |
|---|---|---|
| `Keiko 91` | 1 | `%[^\|]` reads the whole line; no `\|` follows |
| `Mei\|` | 1 | nothing for `%d` |
| `\|77` | 0 | `%[` needs at least one character |
| `Dewi\|abc` | 1 | `%d` fails on `a` |
| `Sari\|95 points` | 3 | `%c` read the `p` |
| `Joko\|105` | 2 | `sscanf` is happy; the range check fails |

**Common mistakes.**

- `%s|%d` instead of `%19[^|]|%d`. `%s` stops at a space, not at `|`,
  so `Ana|82` is read as one word and the `|` in the format never
  matches.
- `%19[^|]` without the width. A name longer than 19 characters then
  writes past the end of `name`.
- Printing the bad lines with `printf`. With `2> /dev/null` or `>` the
  report then mixes with the results.
- Dividing by `count` when it is 0. With every line bad, that is a
  division by zero; with `double` it prints `nan` or `inf`, with `int`
  it stops the program.

## Challenge — Number the lines

**Problem.** Copy a file with a number before each line, with lines of
any length.

**How to think about it.** `read_line` from Chapter 29 reads with
`getchar()`, which is `fgetc(stdin)`. Give it a `FILE *in` parameter
and call `fgetc(in)`, and it reads any stream. To strip a `'\r'`,
check the last character after the loop: if the line ended in `"\r\n"`,
the `'\n'` stopped the loop and the `'\r'` is the last one stored.

`main` has two files. Open the input first; if the output then fails,
the input is already open and must be closed before `return 1`. Each
line from `read_line` is a heap block, so it is freed after it is
written.

**Worked solution.**

```c
// Homework 36, challenge -- solution.
//
// read_line takes the stream as a parameter, so the same function reads
// stdin or any opened file: getchar() becomes fgetc(in). After the loop
// a '\r' left at the end (a Windows line ending) is removed. main opens
// the input first; if the output then fails, the input is closed before
// return 1. Each line is freed right after it is written. fclose of the
// output is checked, because that is where the last buffered lines are
// written.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// Returns the next line from in without its "\n" or "\r\n", in a new
// block the caller must free. Returns NULL at the end of input (when no
// character was read) and when memory runs out.
char *read_line(FILE *in) {
    size_t capacity = 16;
    size_t length = 0;
    char *text = malloc(capacity);
    if (text == NULL) {
        return NULL;
    }

    int c = fgetc(in);
    if (c == EOF) {
        free(text);
        return NULL;
    }
    while (c != '\n' && c != EOF) {
        if (length + 1 == capacity) {   // keep room for the '\0'
            char *bigger = realloc(text, capacity * 2);
            if (bigger == NULL) {
                free(text);
                return NULL;
            }
            text = bigger;
            capacity *= 2;
        }
        text[length] = (char) c;
        length++;
        c = fgetc(in);
    }
    if (length > 0 && text[length - 1] == '\r') {
        length--;
    }
    text[length] = '\0';
    return text;
}

int main(void) {
    const char *in_path = "exercises/36/poem.txt";
    const char *out_path = "poem-numbered.txt";

    FILE *in = fopen(in_path, "r");
    if (in == NULL) {
        perror(in_path);
        return 1;
    }
    FILE *out = fopen(out_path, "w");
    if (out == NULL) {
        perror(out_path);
        fclose(in);
        return 1;
    }

    int number = 0;
    while (true) {
        char *line = read_line(in);
        if (line == NULL) {
            break;
        }
        number++;
        fprintf(out, "%3d  %s\n", number, line);
        free(line);
    }

    fclose(in);
    if (fclose(out) == EOF) {
        perror(out_path);
        return 1;
    }
    printf("Wrote %d lines to %s.\n", number, out_path);
    return 0;
}
```

Output:

    Wrote 9 lines to poem-numbered.txt.

```bash
cat poem-numbered.txt
```

Output:

      1  Rain on the tin roof,
      2  a kettle starts to sing,
      3  the cat goes to the window
      4  to watch the water bring
      5  small rivers down the glass.
      6  
      7  By noon the street is dry,
      8  and only the puddles keep
      9  a small piece of the sky.

Compiled with `-g -fsanitize=address`, the run ends with no report,
also with `out_path` in a folder that does not exist.

- **`length > 0 &&`** comes first, so an empty line never reads
  `text[-1]`.
- **`read_line` cannot tell end of file from a memory failure**: both
  return `NULL`. Here the loop then ends, and the program reports fewer
  lines. Chapter 38 is about telling such cases apart.

**Common mistakes.**

- Returning after a failed output `fopen` without `fclose(in)`.
  AddressSanitizer does not report this: an open file is not memory it
  tracks. Only reading the code finds it.
- Leaving one `getchar()` in `read_line`. The program then waits for
  the keyboard for the first character.
- Forgetting `free(line)` in the loop. LeakSanitizer reports one leak
  per line.

## Done?

You can now open files for reading, writing and appending, check every
`fopen` and report failures with `perror` on `stderr`, read a file line
by line or whole, strip Windows line endings, save and load records
with `fprintf` and `fgets` plus `sscanf`, and you know why a file must
be closed. The next chapter,
[Command-line arguments](37-command-line-arguments.html), lets the user
name those files when starting the program.
