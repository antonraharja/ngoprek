# 28. Strings and pointers

A string in C is a `char` array that ends with `'\0'` (Chapter 13).
Chapter 27 showed that an array passed to a function turns into a
pointer to its first element. Put the two together and most of C's
string handling becomes a matter of pointers: the `const char *` in
`printf`'s prototype (Chapter 25), the search functions `strchr` and
`strstr` promised in Chapter 14, and lists of names that cost no
copying.

This chapter covers:

1. The difference between `char text[]` and `char *text`.
2. Why string literals must not be changed, and how `const char *`
   protects them.
3. Walking through a string with a pointer.
4. `strchr`, `strrchr` and `strstr`, and positions from pointer
   subtraction.
5. Splitting text into fields, and why this book does not use `strtok`.
6. Lists of strings as arrays of pointers, and sorting them with
   `qsort`.
7. Building a string piece by piece with `snprintf` at an offset.

The examples are in `exercises/28/`.

## `char[]` or `char *`

These two lines look alike, but they make different things:

```c
char word[] = "lamp";
const char *label = "lamp";
```

- **`word`** is an array of 5 `char`s, `'l' 'a' 'm' 'p' '\0'`. The
  literal is only the initial value: the characters are **copied** into
  the array, and the array belongs to the function, like any local
  variable.
- **`label`** is one pointer. The literal `"lamp"` is stored once, in a
  part of the program's memory that lives as long as the program, and
  `label` holds the address of its first character. Nothing is copied.

This is `exercises/28/01-array-or-pointer.c`:

```c
// Chapter 28 example: a char array holds its own copy of the text; a
// char pointer only holds the address of text stored somewhere else.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o array-or-pointer exercises/28/01-array-or-pointer.c
// Run:     ./array-or-pointer

#include <stdio.h>

int main(void) {
    char word[] = "lamp";               // an array of 5 chars, a copy
    const char *label = "lamp";         // a pointer to the literal

    printf("sizeof(word):  %zu\n", sizeof(word));
    printf("sizeof(label): %zu\n", sizeof(label));

    word[0] = 'd';                      // the copy can be changed
    printf("word:  %s\n", word);

    label = "lantern";                  // the pointer can point elsewhere
    printf("label: %s\n", label);
    printf("label[1]: %c\n", label[1]);
    return 0;
}
```

Output:

    sizeof(word):  5
    sizeof(label): 8
    word:  damp
    label: lantern
    label[1]: a

- **`sizeof(word)`** is the size of the array: 4 letters and the `'\0'`.
- **`sizeof(label)`** is the size of a pointer, 8 bytes on 64-bit
  Ubuntu, whatever text it points to. This is the `sizeof` pitfall of
  Chapter 27 again: only an array knows its own size.
- **`word[0] = 'd'`** changes the array, which is the program's own
  copy.
- **`label = "lantern"`** makes the pointer point to another literal.
  An array cannot do that: `word = "lantern";` is an error, as Chapter
  13 showed.
- **`label[1]`** works because `a[i]` is `*(a + i)` for any pointer
  (Chapter 27), not only for arrays.

Use an array when the program needs to change the text or fill it in,
for example with `fgets`. Use a `const char *` when the text is fixed,
such as a message or a name in a table.

## String literals are read-only

The compiler stores literals in memory that the program may only read.
Writing into a literal is not allowed, but C does not stop you at
compile time unless you say `const`. This is
`exercises/28/02-change-literal.c`:

```c
// Chapter 28 example: changing a string literal through a char pointer.
// It compiles without a warning, and the program crashes when it runs.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o change-literal exercises/28/02-change-literal.c
// Run:     ./change-literal

#include <stdio.h>

int main(void) {
    char *name = "keiko";               // should be const char *

    printf("Before: %s\n", name);
    name[0] = 'K';                      // writes into read-only memory
    printf("After:  %s\n", name);
    return 0;
}
```

It compiles without a warning, and the run ends like this:

```bash
./change-literal
```

Output:

    Before: keiko
    Segmentation fault (core dumped)

A **segmentation fault** is the operating system stopping a program
that touched memory it may not use in that way, here writing to a
read-only page. The second `printf` is never reached.

The type of a string literal is `char[]` for historical reasons, older
than `const`, so `char *name = "keiko";` is accepted. Write
`const char *` instead, and the compiler catches the mistake:

```c
const char *name = "keiko";
```

    exercises/28/02-change-literal.c: In function 'main':
    exercises/28/02-change-literal.c:12:13: error: assignment of read-only location '*name'
       12 |     name[0] = 'K';                      // writes into read-only memory
          |             ^

This is the error Chapter 26 showed for `const int *`. **A pointer to a
string literal is always `const char *` in this book.** To get text you
can change, copy it into an array: `char name[] = "keiko";`.

::: note
GCC has an option that makes the type of a literal `const char[]`, so
that `char *name = "keiko";` gives a warning:
`-Wwrite-strings`. It is not part of `-Wall` or `-Wextra`. Writing
`const` yourself is enough.
:::

## `const char *` parameters

Since Chapter 22, functions that read a string were written with a
parameter like `const char text[]`. Chapter 27 showed that an array
parameter is really a pointer, so these two mean exactly the same:

```c
size_t count_char(const char text[], char wanted);
size_t count_char(const char *text, char wanted);
```

From now on this book writes **`const char *`**, the form used in the C
library and in its documentation. Chapter 25 found it in `printf`'s
prototype. The rules from before stay:

- **`const char *text`**: the function reads the string. Callers can
  pass an array, a literal or another `const char *`.
- **`char *out, size_t size`**: the function writes into the caller's
  array and needs its size, which it cannot find out from the pointer.

A string needs no count parameter, because the `'\0'` marks its end.

## Walking a string with a pointer

The loops of Chapter 22 used an index, `text[i]`, until `text[i]` was
`'\0'`. With a pointer, the loop moves the pointer itself, one `char`
at a time, and reads `*p`. This is `exercises/28/03-walk.c`:

```c
// Chapter 28 example: walking through a string with a pointer instead
// of an index. The loop stops at the '\0' at the end.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o walk exercises/28/03-walk.c
// Run:     ./walk

#include <ctype.h>
#include <stdio.h>

size_t count_char(const char *text, char wanted) {
    size_t count = 0;
    for (const char *p = text; *p != '\0'; p++) {
        if (*p == wanted) {
            count++;
        }
    }
    return count;
}

void make_upper(char *text) {
    for (char *p = text; *p != '\0'; p++) {
        *p = toupper(*p);
    }
}

void print_spaced(const char *text) {
    while (*text != '\0') {
        printf("%c ", *text);
        text++;                         // moves the local copy only
    }
    printf("\n");
}

int main(void) {
    char name[20] = "banana bread";

    printf("'a' appears %zu times\n", count_char(name, 'a'));
    print_spaced(name);
    make_upper(name);
    printf("%s\n", name);
    return 0;
}
```

Output:

    'a' appears 4 times
    b a n a n a   b r e a d 
    BANANA BREAD

- **`for (const char *p = text; *p != '\0'; p++)`**: `p` starts at the
  first character and moves to the next one each round. `*p` is the
  character it points to. The loop needs no index and no length.
- **`make_upper`** writes through the pointer, `*p = toupper(*p);`, so
  its parameter is `char *` without `const`.
- **`print_spaced`** moves its parameter itself, `text++`. A parameter
  is a copy (Chapter 21), so this moves only the function's own pointer;
  `name` in `main` still points to the start.

Index and pointer loops compile to much the same code. Use the one that
reads more clearly; pointer loops are common in C code you will read,
and they become the natural choice when a function returns a position
in a string, as the search functions do.

::: try-this
Write `size_t count_vowels(const char *text)` in
`exercises/28/03-walk.c` with a pointer loop, and call it from `main`.
Then try to change `*p` inside `count_char`. What does GCC say?
:::

## Searching: `strchr`, `strrchr`, `strstr`

Chapter 14 left these for now, because their result is a pointer. All
three are in `<string.h>`:

| Function | Finds | Returns |
|---|---|---|
| `strchr(text, c)` | the first `c` in `text` | a pointer to it, or `NULL` |
| `strrchr(text, c)` | the last `c` in `text` | a pointer to it, or `NULL` |
| `strstr(text, part)` | the first place where `part` starts | a pointer to it, or `NULL` |

A pointer to the match is more useful than a yes or no: from it the
program can print the text after the match, keep searching after it, or
compute where it is. This is `exercises/28/04-search.c`:

```c
// Chapter 28 example: strchr, strrchr and strstr return a pointer to
// the match, or NULL. Pointer subtraction turns a match into a position.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o search exercises/28/04-search.c
// Run:     ./search

#include <stddef.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    const char *email = "budi.santoso@mail.example.com";

    const char *at = strchr(email, '@');
    if (at != NULL) {
        ptrdiff_t position = at - email;
        printf("'@' at position %td\n", position);
        printf("Domain: %s\n", at + 1);
        printf("User:   %.*s\n", (int) position, email);
    }

    const char *last_dot = strrchr(email, '.');
    if (last_dot != NULL) {
        printf("Last '.' at position %td, ending: %s\n", last_dot - email, last_dot);
    }

    const char *found = strstr(email, "example");
    if (found != NULL) {
        printf("\"example\" starts at position %td\n", found - email);
    }

    if (strchr(email, '#') == NULL) {
        printf("No '#' in the address\n");
    }
    return 0;
}
```

Output:

    '@' at position 12
    Domain: mail.example.com
    User:   budi.santoso
    Last '.' at position 25, ending: .com
    "example" starts at position 18
    No '#' in the address

- **Check for `NULL` first.** When there is no match, the result is
  `NULL`, and `at + 1` or `printf("%s", at)` would use a pointer to
  nothing (Chapter 26).
- **`at + 1`** points one character after the `@`, so `%s` prints the
  rest of the string from there: the domain. No copy is made; it is
  the same text, read from a later start.
- **`at - email`** subtracts two pointers into the same string, which
  gives the number of elements between them: the position of the `@`,
  as an index. The type of a pointer difference is **`ptrdiff_t`**,
  from `<stddef.h>`, a signed integer type; `printf` prints it with
  **`%td`**. Subtracting pointers into two different arrays is not
  allowed and gives a meaningless number.
- **`%.*s`** prints at most a given number of characters of a string.
  The `.` of `%.2f` (Chapter 9) works on `%s` too, where it limits the
  number of characters, and `*` means "take
  the number from the next argument", which must be an `int`. So
  `printf("%.*s", 12, email)` prints the first 12 characters: the part
  before the `@`, without copying it anywhere.

The result of `strchr` on a `const char *` comes back as `char *`, for
the same historical reason as the type of literals. Store it in a
`const char *`, as above, so that `const` is not lost.

::: try-this
In `exercises/28/04-search.c`, print the part of the domain before its
first `.` with `strchr(at, '.')` and `%.*s`. Then change `email` to a
text without `@` and run it again.
:::

## Splitting text into fields

A line such as `Budi,12,,Bandung` holds fields separated by commas. To
take it apart, find each comma with `strchr`, and use the part from the
current start up to the comma. The next field starts right after the
comma. This is `exercises/28/05-split.c`:

```c
// Chapter 28 example: split a line at every comma with strchr, without
// changing the line. Each field is a start pointer and a length.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o split exercises/28/05-split.c
// Run:     ./split

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

void print_fields(const char *line) {
    const char *start = line;
    int number = 1;

    while (true) {
        const char *comma = strchr(start, ',');
        size_t length = 0;
        if (comma != NULL) {
            length = comma - start;
        } else {
            length = strlen(start);     // the last field
        }

        printf("%d: [%.*s]\n", number, (int) length, start);
        number++;

        if (comma == NULL) {
            break;
        }
        start = comma + 1;              // the next field starts after it
    }
}

int main(void) {
    const char *line = "Budi,12,,Bandung";

    print_fields(line);
    printf("Line afterwards: %s\n", line);
    return 0;
}
```

Output:

    1: [Budi]
    2: [12]
    3: []
    4: [Bandung]
    Line afterwards: Budi,12,,Bandung

A field is described by two values: a pointer to where it starts, and
its length. `comma - start` is the length, because `comma` is always
at or after `start`. The last field has no comma after it, so its
length is the rest of the string. Nothing is copied and the line is
not changed, which is why it can be a `const char *` to a literal.

The empty field between the two commas comes out as `[]`, so the
program knows the third field is missing. In data such as a table
(Chapter 36 reads files of this kind), that matters: the fourth field
is still the fourth.

To keep a field as a string of its own, copy it into an array:
`snprintf(field, sizeof(field), "%.*s", (int) length, start);` writes
at most `length` characters and adds the `'\0'`.

## `strtok`, for recognition

`<string.h>` has a function made for splitting: `strtok`. You will meet
it in other people's code, so here is how it works and why this book
does not use it. This is `exercises/28/06-strtok.c`:

```c
// Chapter 28 example: strtok, for recognition. It writes '\0' into the
// line, skips empty fields, and keeps its position in a hidden variable.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o strtok exercises/28/06-strtok.c
// Run:     ./strtok

#include <stdio.h>
#include <string.h>

int main(void) {
    char line[50] = "Budi,12,,Bandung";     // an array: strtok changes it

    char *field = strtok(line, ",");        // first call: the line
    while (field != NULL) {
        printf("[%s]\n", field);
        field = strtok(NULL, ",");          // later calls: NULL
    }

    printf("Line afterwards: %s\n", line);
    return 0;
}
```

Output:

    [Budi]
    [12]
    [Bandung]
    Line afterwards: Budi

Three problems show in this short run:

- **It changes its input.** `strtok` writes a `'\0'` over each
  separator it finds. Afterwards `line` ends after `Budi`. It cannot
  be used on a literal or a `const char *` at all: that is the crash
  from earlier in this chapter.
- **It skips empty fields.** Two commas in a row count as one, so the
  missing third field disappears and `Bandung` looks like field 3.
- **It keeps hidden state.** The first call gets the line; later calls
  pass `NULL` and `strtok` continues from a position it saved in a
  hidden `static` variable (Chapter 24). Only one split
  can be in progress at a time: splitting each field again with
  `strtok` inside the loop would overwrite the saved position of the
  outer split.

The `strchr` loop has none of these problems, so this book splits text
that way.

## Lists of strings: pointers or rows

Chapter 23 kept lists of strings in two-dimensional `char` arrays such
as `char names[3][20]`. For a list of fixed texts there is a lighter
way: an **array of pointers**, each pointing to a literal. This is
`exercises/28/07-name-lists.c`:

```c
// Chapter 28 example: two ways to keep a list of strings. An array of
// const char pointers to literals, and a 2D char array with copies.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o name-lists exercises/28/07-name-lists.c
// Run:     ./name-lists

#include <stdio.h>

void print_list(const char *items[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        printf("  %zu. %s\n", i + 1, items[i]);
    }
}

int main(void) {
    const char *moves[] = {"rock", "paper", "scissors", "lizard", "Spock"};
    size_t move_count = sizeof(moves) / sizeof(moves[0]);
    char names[3][20] = {"Ana", "Budi", "Keiko"};

    printf("sizeof(moves): %zu (%zu pointers)\n", sizeof(moves), move_count);
    printf("sizeof(names): %zu (3 rows of 20)\n", sizeof(names));
    print_list(moves, move_count);

    // Swapping two pointers moves no text.
    const char *temp = moves[0];
    moves[0] = moves[4];
    moves[4] = temp;
    printf("After the swap:\n");
    print_list(moves, move_count);

    // Each row of names is its own copy, so it can be changed.
    names[1][0] = 'R';
    printf("names[1]: %s\n", names[1]);
    return 0;
}
```

Output:

    sizeof(moves): 40 (5 pointers)
    sizeof(names): 60 (3 rows of 20)
      1. rock
      2. paper
      3. scissors
      4. lizard
      5. Spock
    After the swap:
      1. Spock
      2. paper
      3. scissors
      4. lizard
      5. rock
    names[1]: Rudi

| | `const char *moves[5]` | `char names[3][20]` |
|---|---|---|
| Holds | 5 addresses of literals | 3 rows of 20 `char`s with copies |
| Each string's length | anything | at most 19 |
| Text can be changed | no | yes |
| Swapping two entries | swap two pointers | copy two strings |
| Good for | fixed lists: menus, names of moves | text read at run time |

- **`const char *moves[]`** leaves the size out; the initialiser has 5
  entries, so the array has 5 elements, each a pointer of 8 bytes.
  Every string can have its own length; no row has to fit the longest.
- **Swapping** two entries swaps two addresses with a temporary
  pointer. The text stays where it is.
- **`print_list(const char *items[], size_t count)`** is an ordinary
  array parameter: an array of `const char *`. Compare
  `const char items[][9]` in Chapter 23, which fixed the length of every
  row.
- **`names`** holds its own copies, so `names[1][0] = 'R'` is allowed.
  The same change through `moves[1]` would write into a literal.

Text that the program reads, with `fgets` for example, needs memory of
its own; an array of pointers only works for it if each pointer has
something to point to. Chapter 29 gives each string its own memory
with `malloc`.

## Sorting strings with `qsort`

Chapter 27 sorted numbers with `qsort` and a compare function that
receives two `const void *` pointers to elements. For strings, the
compare function hands the two strings to `strcmp` (Chapter 14), whose
result already has the sign `qsort` needs. What the pointers point to
depends on how the list is stored. This is
`exercises/28/08-sort-strings.c`:

```c
// Chapter 28 example: sorting strings with qsort. The compare function
// receives pointers to two elements and passes the strings to strcmp.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o sort-strings exercises/28/08-sort-strings.c
// Run:     ./sort-strings

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// For an array of const char *: each element is a pointer, so qsort
// passes a pointer to a pointer.
int compare_pointers(const void *a, const void *b) {
    const char *const *left = a;
    const char *const *right = b;
    return strcmp(*left, *right);
}

// For a 2D char array: each element is a row, so qsort passes the
// address of the row, which is where the string starts.
int compare_rows(const void *a, const void *b) {
    return strcmp(a, b);
}

int main(void) {
    const char *cities[] = {"Medan", "Bandung", "Surabaya", "Ambon", "Denpasar"};
    size_t city_count = sizeof(cities) / sizeof(cities[0]);
    char names[4][20] = {"Keiko", "Ana", "Mei", "Budi"};
    size_t name_count = sizeof(names) / sizeof(names[0]);

    qsort(cities, city_count, sizeof(cities[0]), compare_pointers);
    qsort(names, name_count, sizeof(names[0]), compare_rows);

    for (size_t i = 0; i < city_count; i++) {
        printf("%s ", cities[i]);
    }
    printf("\n");
    for (size_t i = 0; i < name_count; i++) {
        printf("%s ", names[i]);
    }
    printf("\n");
    return 0;
}
```

Output:

    Ambon Bandung Denpasar Medan Surabaya 
    Ana Budi Keiko Mei 

- **An array of pointers.** Each element is a `const char *`. `qsort`
  passes the address of an element, so the compare function receives a
  pointer to a pointer: `const char *const *` reads "pointer to a
  `const` element, which is a pointer to `const char`". `*left` is then
  the string. Storing `a` in a typed pointer does the same as the cast
  `(const int *) a` in Chapter 27: a `const void *` converts without
  one. `qsort` swaps the pointers, not the text.
- **A 2D `char` array.** Each element is a row, and the address of a row
  is the address of its first `char`. The pointers `qsort` passes are
  the strings themselves, so `strcmp(a, b)` works directly. `qsort`
  copies whole rows of 20 bytes to swap them.

::: warn
Mixing the two compiles without a warning, because `const void *`
converts to any pointer type. `strcmp(a, b)` on an array of pointers
compares the bytes of the addresses as if they were text, and the
order comes out wrong. Check what one element is before writing the
compare function.
:::

`strcmp` compares character codes, so all capitals sort before all
lower-case letters (Chapter 14): `Zoe` comes before `ana`.

## Building text at an offset

Chapter 14 joined strings with `snprintf(dst, sizeof(dst), "%s%s", a,
b)`, which writes the whole result at once. To add pieces one by one
in a loop, the program needs to write at the end of what is already
there. With pointers that is `buf + len`: the address of the `'\0'`
after `len` characters. The room left from there is
`sizeof(buf) - len`:

```c
snprintf(buf + len, sizeof(buf) - len, " %s", word);
```

`snprintf` returns how many characters it **wanted** to write, not
counting the `'\0'`. If that is at least the room left, the piece did
not fit and was cut off. This is `exercises/28/09-append.c`:

```c
// Chapter 28 example: build a line piece by piece with snprintf at an
// offset. out + *len is where the next piece goes, size - *len is the
// room left.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o append exercises/28/09-append.c
// Run:     ./append

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

// Adds a space and word to out, which holds *len characters, and
// updates *len. Returns false, and leaves out as it was, when the
// word does not fit.
bool append_word(char *out, size_t size, size_t *len, const char *word) {
    int written = snprintf(out + *len, size - *len, " %s", word);
    if (written < 0 || (size_t) written >= size - *len) {
        out[*len] = '\0';               // cut off the partial word
        return false;
    }
    *len += written;
    return true;
}

int main(void) {
    const char *items[] = {"rope", "lamp", "map", "bread", "compass", "torch"};
    size_t count = sizeof(items) / sizeof(items[0]);
    char line[32] = "Bag:";
    size_t len = strlen(line);

    for (size_t i = 0; i < count; i++) {
        if (!append_word(line, sizeof(line), &len, items[i])) {
            printf("No room for %s\n", items[i]);
            break;
        }
    }
    printf("%s (%zu characters)\n", line, len);
    return 0;
}
```

Output:

    No room for compass
    Bag: rope lamp map bread (24 characters)

- **`len`** is kept by the caller and passed by address, so
  `append_word` can move it on: the "pointer to a count" pattern of
  Chapter 26.
- **`written < 0`** is `snprintf` reporting an error, which does not
  happen with `%s` but costs nothing to check. The cast in
  `(size_t) written` is safe after that test.
- **On failure** the cut-off piece is removed by writing `'\0'` back at
  `len`, so the line keeps only whole words. `" compass"` needs 8
  characters plus the `'\0'`, and only 32 - 24 = 8 places are left.
- **`len` is kept**, not found again with `strlen` each time. Both
  work; keeping it avoids reading the whole line again for every word.

Without a check, `len` would grow past `sizeof(buf)` after a cut, and
`sizeof(buf) - len` would wrap around to a huge `size_t`: the next
`snprintf` would write far past the end of the array.

## Homework

Homework files are in `exercises/28/homework/`. Each starter compiles
and runs as it is. Replace the `TODO` parts with your own code.

::: homework
### Problem 1 — Length with pointers

Open `exercises/28/homework/01-pointer-length.c`. Write
`size_t text_length(const char *text)`, which walks a pointer to the
`'\0'` and returns the length by pointer subtraction, and
`const char *skip_spaces(const char *text)`, which returns a pointer to
the first character that is not a space. Use neither `strlen` nor an
index:

    [hello] length 5
    [   two words] length 12, without leading spaces: [two words]
    [    ] length 4, without leading spaces: []

### Problem 2 — File extension

Open `exercises/28/homework/02-extension.c`. Write
`const char *extension(const char *filename)`, which returns the text
after the last `.`, or an empty string when there is none or when the
only `.` is the first character. Never return `NULL`:

    notes.txt -> [txt]
    archive.tar.gz -> [gz]
    README -> []
    .bashrc -> []
    photo. -> []

### Problem 3 — Count a word

Open `exercises/28/homework/03-count-word.c`. Write
`size_t count_occurrences(const char *text, const char *word)` with
`strstr`. Matches do not overlap, and an empty word counts 0:

    "the": 3
    "at": 4
    "dog": 0
    "": 0
    "aa" in "aaaaa": 2

### Problem 4 — Settings line

Open `exercises/28/homework/04-settings.c`. Split
`name=Budi;level=3;class=mage;;color;home=Bandung` at each `;` without
`strtok` and without changing it. Print each `key=value` field as
`key -> value`, skip empty fields, and print `no value: ` for a field
without `=`:

    name -> Budi
    level -> 3
    class -> mage
    no value: color
    home -> Bandung

### Challenge — Sort the words

Open `exercises/28/homework/05-sort-words.c`. Read a line, split it
into words in place by writing `'\0'` over the spaces, and keep a
pointer to the start of each word in `char *words[20]`. Several spaces
in a row give no empty words. Sort the pointers with `qsort`:

    Line: the quick brown fox jumps over the lazy dog
    9 words: brown dog fox jumps lazy over quick the the
:::

Stuck or finished? Open the
[homework solutions page](28-strings-and-pointers-solutions.html).
