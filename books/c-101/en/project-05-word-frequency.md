# Part 6 mini-project: Word Frequency

A small tool that reads a text and tells which words it uses most. It
needs every Part 6 idea: pointers that walk through text, strings that
are copied to the heap, lists that grow with `realloc`, a clear owner
for every block, and a check with AddressSanitizer at the end.

## What to build

A program that:

1. Reads text from standard input, line by line, until the end of
   input. Lines can be of any length.
2. Splits each line into **words**: a word is a run of letters. Digits,
   spaces and punctuation separate words. Each word is turned to lower
   case, so `The` and `the` count as the same word.
3. Counts how often each **different** word appears.
4. Sorts the words: the highest count first, and words with the same
   count in alphabetical order.
5. Prints how many words it read and how many were different, then the
   10 most frequent words with their counts.
6. Frees every block before it ends, so a run under AddressSanitizer
   ends with no report.

The text comes from a file through **input redirection**: `<` in the
shell sends a file to the program's standard input, as if it were
typed. The program itself does not open any file (that is Chapter 36).
With the sample text in the project folder:

```bash
./word-frequency < projects/05-word-frequency/sample.txt
```

Output:

    182 words, 105 different
     1. the          29
     2. and          9
     3. in           5
     4. river        5
     5. a            4
     6. is           4
     7. market       4
     8. of           4
     9. at           3
    10. bananas      3

`in` and `river` both appear 5 times, so they come in alphabetical
order. Typed input works too: run `./word-frequency`, type some lines,
and end with Ctrl+D.

```bash
printf 'Hello hello HELLO world' | ./word-frequency
```

Output:

    4 words, 2 different
     1. hello        3
     2. world        1

With no words at all, the program prints `0 words, 0 different` and
nothing else.

## File layout

Everything is in `projects/05-word-frequency/`:

    finished.c
    sample.txt
    starter.c

`sample.txt` is a short text to test with. In your `~/c-work` folder,
compile and run the starter with:

    gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o word-frequency projects/05-word-frequency/starter.c
    ./word-frequency < projects/05-word-frequency/sample.txt

The compile line has `-g -fsanitize=address` from the start (Chapter
30), so every test run is also a memory check. The starter compiles and
runs as it is: it counts the words but keeps none, so it prints only
`182 words, 0 different`.

These parts are finished:

- `read_line`, from `exercises/29/07-read-line.c`.
- `next_word`, which finds the next run of letters in a line.
- `free_entries`, which frees the words and both arrays.
- The reading loops and the printing in `main`.

The work is in five places, each marked `TODO`:

- `lower_copy`: a heap copy of a word, in lower case.
- `find_word`: the index of a word in the list, or -1.
- `comes_before` and `sort_entries`: the order.
- In `main`: copy each word, count it or add it to the list, and grow
  the list when it is full; then sort.

To run the finished version, use the same commands with `finished` in
place of `starter`.

## How the counts are stored

There are no structs yet (Chapter 31), so a word and its count cannot
be one value. They are two **parallel arrays** (Chapter 23), now on the
heap, with one count and one capacity for both:

```c
char **words = NULL;    // the different words, each a heap copy
int *counts = NULL;     // counts[i] is how often words[i] appears
size_t count = 0;       // used in both arrays
size_t capacity = 0;    // room in both arrays
```

`words[i]` and `counts[i]` belong together. Every change keeps them in
step: a new word goes into `words[count]` with `counts[count] = 1`, and
both arrays grow at the same time to the same capacity.

**Ownership.** `words` owns every string in it. `lower_copy` returns a
new block for each word read. If the word is already in the list, that
copy is not needed: it is freed right away, and the count of the
existing word goes up. If the word is new, the pointer is stored in
`words`, and from then on the list owns it. At the end,
`free_entries` frees each string, then the two arrays.

## Hints

- **`next_word`** returns a pointer to the first letter of the next word
  and stores its length through a `size_t *`; it returns `NULL` when the
  line has no more letters. The loop in `main` asks for the next word
  starting at `start + length`, right after the one just handled. The
  word is not a string of its own: it is `length` characters inside
  `line`, with no `'\0'` after it. `lower_copy` makes it one.
- **`lower_copy`** is `copy_string` from Chapter 29 with two changes:
  the length is given, and each character goes through `tolower`.
  Remember the `+ 1` and the `'\0'`.
- **`find_word`** is the linear search of Chapter 23 with `strcmp`, on
  a list of pointers. The parameter `char *const words[]` says the
  function does not change the pointers in the list.
- **Growing two arrays.** Grow both when `count == capacity`: start with
  16, then double. Each `realloc` goes into its own temporary
  pointer. If the first succeeds, store it at once: the old block may
  be gone. If either fails, free the new word, the line and the
  entries, and return 1. This is done in `main` because a function
  that grows `words` would need its address, a `char ***`; Chapter 31
  makes that unnecessary.
- **The order.** `qsort` sorts one array, and its compare function
  only sees two elements of that array. Sorting `words` with `qsort`
  would move the words but leave their counts where they were, and the
  pairs would be broken. So this project sorts with the selection sort
  of Chapter 23, in `sort_entries`, and every swap moves a word **and**
  its count. `comes_before(words, counts, a, b)` decides the order: if
  the counts differ, the higher count comes first; otherwise
  `strcmp(words[a], words[b]) < 0`. When Chapter 31 puts a word and its
  count in one struct, `qsort` can sort them together.
- **Top 10.** Print `TOP_COUNT` entries, or fewer when there are fewer
  different words. `%-12s` pads a word to 12 characters, so the counts
  line up.
- **The loops in `main` free `line` once per line**, after its last
  word has been handled. `start` points into `line`, so `line` must not
  be freed before the inner loop ends.

## Checking with AddressSanitizer

The finished program, compiled with the line above, prints the same
output as the start of this page, and nothing else: no report. That is
the goal.

A typical mistake is to forget `free(word);` when the word is already
in the list. The output does not change. LeakSanitizer reports it at
the end:

    =================================================================
    ==194489==ERROR: LeakSanitizer: detected memory leaks

    Direct leak of 363 byte(s) in 77 object(s) allocated from:
        #0 0x7fdb4392b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x61d986f707d9 in lower_copy projects/05-word-frequency/finished.c:77
        #2 0x61d986f7100d in main projects/05-word-frequency/finished.c:155
        #3 0x7fdb4342a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x7fdb4342a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x61d986f70324 in _start (/home/budi/c-work/word-frequency+0x1324) (BuildId: 66b020334bc52ebd4ba64d255693e9cc63224a46)

    SUMMARY: AddressSanitizer: 363 byte(s) leaked in 77 allocation(s).

77 is 182 words minus 105 different ones: one leaked copy for every
word that was already in the list. (Line numbers in your own program
will differ.)

Test the unusual inputs too, all under ASan:

- an empty input: `./word-frequency < /dev/null` (`/dev/null` is a file
  that is always empty);
- a line with no letters: `printf '123 ... !!\n' | ./word-frequency`;
- more than 16 different words, so the arrays grow at least once (the
  sample text does this);
- one very long line, so `read_line` grows.

When the program is finished, build it without ASan for normal use:

    gcc -std=c17 -Wall -Wextra -pedantic -O2 -o word-frequency projects/05-word-frequency/finished.c

## What you cannot use yet

- Structs (Chapter 31). One struct per word would hold the word and its
  count together, and `qsort` could sort an array of them.
- Opening files by name (Chapter 36), and taking the file name or the
  number 10 from the command line (Chapter 37). For now, the text comes
  through `<`, and the number is `TOP_COUNT`.

## A stretch (optional)

- Keep apostrophes inside a word, so `night's` is one word and not
  `night` and `s`. An apostrophe counts as part of a word only when a
  letter comes before and after it.
- Skip short common words (`the`, `and`, `a`, `of`, ...) with a list of
  stop words and `find_word`.
- Print a bar of `*`, one per occurrence, after each count.
- Try a large text, such as a book saved as plain text. The program
  gets slower as the number of different words grows: `find_word` looks
  through the whole list for every word. Count how long it takes with
  `time ./word-frequency < book.txt`.

None of these is required to finish the project.

## Done?

When the program prints the right top 10 for the sample text and for
your own texts, handles empty input, and runs under AddressSanitizer
with no report, the project is complete, and so is Part 6. Move on to
[Chapter 31 — Structs](31-structs.html), which starts Part 7.
