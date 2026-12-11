# 28. Strings and pointers — Homework solutions

The `.c` solution files are in `exercises/28/homework/solutions/`.

## Problem 1 — Length with pointers

**Problem.** Find the length of a string and skip leading spaces, with
pointers only.

**How to think about it.** Keep the start in `text` and move a second
pointer, `end`, until it reaches the `'\0'`. Every step moved it one
`char`, so the number of steps is `end - text`: the length. For
`skip_spaces`, the parameter is already a copy of the caller's pointer,
so the function can move it past the spaces and return it.

**Worked solution.**

```c
// Homework 28, problem 1 -- solution.
//
// end starts at text and moves until it points at the '\0'. The number
// of steps it took is end - text. skip_spaces moves its own copy of the
// pointer and returns it; the caller's pointer does not change.

#include <stdio.h>

size_t text_length(const char *text) {
    const char *end = text;
    while (*end != '\0') {
        end++;
    }
    return end - text;
}

const char *skip_spaces(const char *text) {
    while (*text == ' ') {
        text++;
    }
    return text;
}

int main(void) {
    const char *samples[] = {"hello", "   two words", "    "};

    printf("[%s] length %zu\n", samples[0], text_length(samples[0]));
    for (size_t i = 1; i < 3; i++) {
        printf("[%s] length %zu, without leading spaces: [%s]\n",
               samples[i], text_length(samples[i]), skip_spaces(samples[i]));
    }
    return 0;
}
```

    [hello] length 5
    [   two words] length 12, without leading spaces: [two words]
    [    ] length 4, without leading spaces: []

`end - text` is a `ptrdiff_t`; returning it as a `size_t` is safe
because `end` never comes before `text`. `skip_spaces` returns a pointer
into the caller's string, not a copy: for `"    "` it points at the
`'\0'`, which prints as an empty string. Its return type is
`const char *` because the text it points into is `const`.

**Common mistakes.**

- Moving `text` itself in `text_length` and returning `end - text`
  afterwards. Both pointers then point at the `'\0'` and the result is
  always 0.
- `return end - text + 1;`. The `'\0'` is not part of the length.
- `while (text != ' ')`. That compares the pointer with a character;
  GCC warns `comparison between pointer and integer`. The character is
  `*text`.

## Problem 2 — File extension

**Problem.** Return the text after the last `.` of a file name, or an
empty string.

**How to think about it.** "Last" points to `strrchr`. Its result has
three cases: `NULL` (no dot), the start of the name (a hidden file such
as `.bashrc`), or a dot further on. In the first two there is no
extension. The empty string must still be a valid pointer, and one is
always at hand: the `'\0'` at the end of `filename`.

**Worked solution.**

```c
// Homework 28, problem 2 -- solution.
//
// strrchr finds the last '.'. Two cases have no extension: no '.' at
// all (NULL), and a '.' at position 0 (dot == filename). In both, the
// function returns filename + strlen(filename), the address of the '\0',
// which is an empty string.

#include <stdio.h>
#include <string.h>

const char *extension(const char *filename) {
    const char *dot = strrchr(filename, '.');
    if (dot == NULL || dot == filename) {
        return filename + strlen(filename);
    }
    return dot + 1;
}

int main(void) {
    const char *files[] = {"notes.txt", "archive.tar.gz", "README", ".bashrc", "photo."};
    size_t count = sizeof(files) / sizeof(files[0]);

    for (size_t i = 0; i < count; i++) {
        printf("%s -> [%s]\n", files[i], extension(files[i]));
    }
    return 0;
}
```

    notes.txt -> [txt]
    archive.tar.gz -> [gz]
    README -> []
    .bashrc -> []
    photo. -> []

`dot == filename` compares two addresses: the dot is the first
character. For `photo.`, `dot + 1` points at the `'\0'`, so the empty
extension needs no extra case. Returning `""` would also work, since a
literal lives as long as the program; returning the end of `filename`
keeps every result inside the caller's string.

**Common mistakes.**

- Using `strchr`. `archive.tar.gz` then gives `tar.gz`.
- Returning `NULL` for "no extension". `printf("%s", NULL)` is not
  allowed; glibc happens to print `(null)`, other libraries crash.
- Returning `dot` instead of `dot + 1`. Every extension starts with
  the `.`.

## Problem 3 — Count a word

**Problem.** Count the non-overlapping places where a word appears in a
text.

**How to think about it.** `strstr` finds the first match from a given
start. Keep that start in a pointer, `from`. After each match, the
next search starts after the match: `found + strlen(word)`. When
`strstr` returns `NULL`, there are no more.

**Worked solution.**

```c
// Homework 28, problem 3 -- solution.
//
// from is where the next search starts. After a match at found, the
// search continues at found + strlen(word), so matches do not overlap.
// strstr finds an empty word at once, without moving, so an empty word
// would loop forever: the function returns 0 before the loop.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

size_t count_occurrences(const char *text, const char *word) {
    size_t word_length = strlen(word);
    if (word_length == 0) {
        return 0;
    }

    size_t count = 0;
    const char *from = text;
    while (true) {
        const char *found = strstr(from, word);
        if (found == NULL) {
            break;
        }
        count++;
        from = found + word_length;
    }
    return count;
}

int main(void) {
    const char *text = "the cat and the hat sat on the mat";
    const char *words[] = {"the", "at", "dog", ""};

    for (size_t i = 0; i < 4; i++) {
        printf("\"%s\": %zu\n", words[i], count_occurrences(text, words[i]));
    }
    printf("\"aa\" in \"aaaaa\": %zu\n", count_occurrences("aaaaa", "aa"));
    return 0;
}
```

    "the": 3
    "at": 4
    "dog": 0
    "": 0
    "aa" in "aaaaa": 2

The `"at"` count includes the `at` inside `cat`, `hat`, `sat` and
`mat`: `strstr` finds text, not whole words. In `aaaaa`, the matches
are at positions 0 and 2; position 4 has only one `a` left.

**Common mistakes.**

- No check for an empty word. `strstr(from, "")` returns `from`, and
  `from + 0` is `from` again: the loop never ends.
- Continuing at `found + 1`. The matches can then overlap, and `aa` in
  `aaaaa` counts 4.
- Searching from `text` every round instead of `from`. The first match
  is found again and again.

## Problem 4 — Settings line

**Problem.** Split a line at `;` and each field at `=`, without
`strtok` and without changing the line.

**How to think about it.** The outer loop is the split of
`exercises/28/05-split.c` with `;`. Each field is a start and a length.
The field is not a string on its own: its end is marked only by the
length. So the search for `=` must stay inside it. `strchr` stops only
at a `'\0'`, and on the field `color` it would find the `=` of
`home=Bandung`. `memchr(start, '=', length)` from `<string.h>` looks at
exactly `length` characters and returns a pointer or `NULL`, like
`strchr`.

**Worked solution.**

```c
// Homework 28, problem 4 -- solution.
//
// The outer split is the one from exercises/28/05-split.c. A field is
// not a string on its own (it does not end with '\0'), so print_setting
// cannot use strchr on it: strchr would run past the field into the
// next ones. It looks for '=' with memchr, which searches only the
// given number of characters.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

void print_setting(const char *start, size_t length) {
    if (length == 0) {
        return;
    }
    const char *equals = memchr(start, '=', length);
    if (equals == NULL) {
        printf("no value: %.*s\n", (int) length, start);
        return;
    }
    size_t key_length = equals - start;
    size_t value_length = length - key_length - 1;
    printf("%.*s -> %.*s\n", (int) key_length, start, (int) value_length, equals + 1);
}

int main(void) {
    const char *line = "name=Budi;level=3;class=mage;;color;home=Bandung";
    const char *start = line;

    while (true) {
        const char *semicolon = strchr(start, ';');
        if (semicolon == NULL) {
            print_setting(start, strlen(start));
            break;
        }
        print_setting(start, semicolon - start);
        start = semicolon + 1;
    }
    return 0;
}
```

    name -> Budi
    level -> 3
    class -> mage
    no value: color
    home -> Bandung

The key runs from `start` to `equals`, and the value from `equals + 1`
to the end of the field. Its length is what is left after the key and
the `=`: `length - key_length - 1`. Both are printed with `%.*s`, which
needs an `int`, hence the casts. The empty field between `;;` has
length 0 and returns at once.

**Common mistakes.**

- `strchr(start, '=')` in `print_setting`. `color` prints as a key with
  the value `Bandung`, and the key part runs on to the next field.
- Copying the line into an array and using `strtok`. The output is the
  same here, but the problem asks for an unchanged line, and a later
  empty field would not be seen.
- Forgetting the field after the last `;`. `home -> Bandung` is
  missing.

## Challenge — Sort the words

**Problem.** Split a line into words in place, keep pointers to the
words, and sort the pointers.

**How to think about it.** Walk the line with a pointer and remember
whether the previous character belonged to a word, as `count_words`
in the Chapter 25 homework did. At a space, write `'\0'`: that ends the word before
it. At the first non-space after a space, a word starts: store its
address. Each stored pointer then points to a proper string inside
`line`. Sort them as in `exercises/28/08-sort-strings.c`.

**Worked solution.**

```c
// Homework 28, challenge -- solution.
//
// in_word says whether the previous character belonged to a word. A
// word starts at a character that is not a space after a space (or at
// the start); its address goes into words. Every space becomes '\0',
// which ends the word before it. The pointers point into line, so line
// must stay alive while words is used. qsort moves only the pointers.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int compare_words(const void *a, const void *b) {
    char *const *left = a;
    char *const *right = b;
    return strcmp(*left, *right);
}

int main(void) {
    char line[100] = "";
    char *words[20] = {NULL};
    const size_t CAPACITY = sizeof(words) / sizeof(words[0]);
    size_t count = 0;

    printf("Line: ");
    if (fgets(line, sizeof line, stdin) == NULL) {
        printf("\n");
        return 1;
    }
    line[strcspn(line, "\n")] = '\0';

    bool in_word = false;
    for (char *p = line; *p != '\0'; p++) {
        if (*p == ' ') {
            *p = '\0';
            in_word = false;
        } else if (!in_word) {
            if (count == CAPACITY) {
                puts("Too many words.");
                break;
            }
            words[count] = p;
            count++;
            in_word = true;
        }
    }

    qsort(words, count, sizeof(words[0]), compare_words);

    printf("%zu words:", count);
    for (size_t i = 0; i < count; i++) {
        printf(" %s", words[i]);
    }
    printf("\n");
    return 0;
}
```

    Line: the quick brown fox jumps over the lazy dog
    9 words: brown dog fox jumps lazy over quick the the

The elements are `char *` here, not `const char *`, because they point
into `line`, which the program changed. The compare function receives
pointers to them, `char *const *`. Only the pointers move; `line` keeps
the words in their old places, each ending in its own `'\0'`.

This is what `strtok` does inside, with the difference that the state
lives in local variables you can see.

**Common mistakes.**

- Storing a pointer at every non-space character. Every letter starts a
  "word": `uick`, `ick`, `ck` and so on.
- `strcmp(a, b)` in the compare function. It compares the pointers'
  bytes, and the words come out in a meaningless order.
- Checking the capacity after storing. The 21st pointer is written to
  `words[20]`, which does not exist.
- Splitting before removing the `'\n'`. The last word then ends with a
  newline and sorts in the wrong place.

## Done?

You can now tell an array of `char` from a pointer to text, protect
literals with `const`, search with `strchr`, `strrchr` and `strstr`,
split text without `strtok`, keep and sort lists of strings, and build
text at an offset. The next chapter, **Dynamic memory**, gets memory
while the program runs, for data whose size is not known in advance:
a list that grows, a copy of each name, a line of any length.
