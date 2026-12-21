# 30. Finding memory bugs — Homework solutions

The `.c` solution files are in `exercises/30/homework/solutions/`. The
reports below come from real runs; the shadow bytes part is left out of
each, and addresses and process IDs are different in every run.

## Problem 1 — Read the report

**Problem.** Find out from the report what the bug is, before changing
anything, then fix it.

**How to think about it.** The run prints the readings, then the
report:

    Readings: 18 22 19 25 21
    =================================================================
    ==187432==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x7b5e61fe0054 at pc 0x5f79a5de833a bp 0x7ffe21054c20 sp 0x7ffe21054c10
    READ of size 4 at 0x7b5e61fe0054 thread T0
        #0 0x5f79a5de8339 in average_of exercises/30/homework/01-average.c:22
        #1 0x5f79a5de8715 in main exercises/30/homework/01-average.c:43
        #2 0x7f2e62c2a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #3 0x7f2e62c2a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #4 0x5f79a5de8204 in _start (/home/budi/c-work/average+0x1204) (BuildId: 0b7997a5bcd8e1e816550f5b37a297debcddcfcc)

    0x7b5e61fe0054 is located 0 bytes after 20-byte region [0x7b5e61fe0040,0x7b5e61fe0054)
    allocated by thread T0 here:
        #0 0x7f2e6312b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x5f79a5de857a in main exercises/30/homework/01-average.c:31
        #2 0x7f2e62c2a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #3 0x7f2e62c2a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #4 0x5f79a5de8204 in _start (/home/budi/c-work/average+0x1204) (BuildId: 0b7997a5bcd8e1e816550f5b37a297debcddcfcc)

    SUMMARY: AddressSanitizer: heap-buffer-overflow exercises/30/homework/01-average.c:22 in average_of
    ...
    ==187432==ABORTING

The answers, line by line:

- Kind: `heap-buffer-overflow`. A `READ of size 4`: one `int`.
- Where: `average_of`, line 22, `total += values[i];`, called from
  `main` at line 43.
- The block: allocated in `main` at line 31, 20 bytes, so five `int`s.
  The read is `0 bytes after` it: the sixth `int`, `values[5]`.

A read of the element right after the end, inside a loop, is the loop
condition. `i <= count` runs once more than there are elements.

**Worked solution.**

```c
// Homework 30, problem 1 -- solution.
//
// The report says: heap-buffer-overflow, READ of size 4 (one int), in
// average_of at line 22, 0 bytes after a 20-byte region (5 ints)
// allocated in main. So the loop reads the int right after the last
// one: it runs while i <= count, one round too many. The fix is i < count.

#include <stdio.h>
#include <stdlib.h>

double average_of(const int *values, size_t count) {
    long long total = 0;
    for (size_t i = 0; i < count; i++) {
        total += values[i];
    }
    return (double) total / count;
}

int main(void) {
    const int originals[5] = {18, 22, 19, 25, 21};
    size_t count = 5;

    int *readings = malloc(count * sizeof *readings);
    if (readings == NULL) {
        puts("Not enough memory.");
        return 1;
    }
    printf("Readings:");
    for (size_t i = 0; i < count; i++) {
        readings[i] = originals[i];
        printf(" %d", readings[i]);
    }
    printf("\n");

    printf("Average: %.1f\n", average_of(readings, count));
    free(readings);
    return 0;
}
```

    Readings: 18 22 19 25 21
    Average: 21.0

Without ASan, the starter printed the same two lines: the int after
the block happened to be 0. That is why the report matters more than
the output.

**Common mistakes.**

- Changing `malloc(count * sizeof *readings)` to `count + 1`. The
  report goes away, but the average then includes whatever is in the
  extra element. Fix the reader, not the block.
- Stopping at `#0` without looking at `allocated by`. The size of the
  block, 20 bytes, is what shows the read is exactly one element past.

## Problem 2 — Plug the leaks

**Problem.** Make LeakSanitizer silent by adding the missing `free`
calls.

**How to think about it.** The report:

    #red #green #blue
    3 tags

    =================================================================
    ==187454==ERROR: LeakSanitizer: detected memory leaks

    Direct leak of 18 byte(s) in 3 object(s) allocated from:
        #0 0x709bf2d2b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x62f22279f42e in make_tag exercises/30/homework/02-tags.c:35
        #2 0x62f22279f729 in main exercises/30/homework/02-tags.c:70
        #3 0x709bf282a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x709bf282a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x62f22279f2a4 in _start (/home/budi/c-work/tags+0x12a4) (BuildId: 9182e2977d0ccb15c39d5f42647b33dfdaa5049b)

    Direct leak of 15 byte(s) in 3 object(s) allocated from:
        #0 0x709bf2d2b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x62f22279f38c in copy_part exercises/30/homework/02-tags.c:22
        #2 0x62f22279f62d in main exercises/30/homework/02-tags.c:57
        #3 0x709bf282a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x709bf282a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x62f22279f2a4 in _start (/home/budi/c-work/tags+0x12a4) (BuildId: 9182e2977d0ccb15c39d5f42647b33dfdaa5049b)

    SUMMARY: AddressSanitizer: 33 byte(s) leaked in 6 allocation(s).

Two groups, three blocks each. The first comes from `make_tag`, called
in the printing loop at line 70: `#red`, `#green`, `#blue` with their
`'\0'`, 5 + 7 + 6 = 18 bytes. The second from `copy_part` at line 57:
the words, 4 + 6 + 5 = 15 bytes. The words are direct leaks, not
indirect: the array `words` that holds them is a local array, not a
leaked block, but it ends with `main`.

For each group, ask who owns the blocks and when they are no longer
needed. A tag is needed until it is printed; the words until the end
of `main`.

**Worked solution.**

```c
// Homework 30, problem 2 -- solution.
//
// LeakSanitizer listed two groups of direct leaks: 3 blocks from
// make_tag (one per tag printed) and 3 blocks from copy_part (the
// words). Each tag is freed right after it is printed, and every word
// is freed at the end, by main, which owns them. The early returns on
// "Not enough memory." free what was taken so far, too.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns a new string with the first length characters of start, or
// NULL. The caller must free it.
char *copy_part(const char *start, size_t length) {
    char *copy = malloc(length + 1);
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, start, length);
    copy[length] = '\0';
    return copy;
}

// Returns a new string "#" followed by word, or NULL. The caller must
// free it.
char *make_tag(const char *word) {
    size_t size = strlen(word) + 2;     // '#', the word, '\0'
    char *tag = malloc(size);
    if (tag == NULL) {
        return NULL;
    }
    snprintf(tag, size, "#%s", word);
    return tag;
}

void free_words(char *words[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        free(words[i]);
    }
}

int main(void) {
    const char *line = "red,green,blue";
    char *words[10] = {NULL};
    size_t count = 0;

    const char *start = line;
    while (count < 10) {
        const char *comma = strchr(start, ',');
        size_t length = 0;
        if (comma != NULL) {
            length = comma - start;
        } else {
            length = strlen(start);
        }
        words[count] = copy_part(start, length);
        if (words[count] == NULL) {
            puts("Not enough memory.");
            free_words(words, count);
            return 1;
        }
        count++;
        if (comma == NULL) {
            break;
        }
        start = comma + 1;
    }

    for (size_t i = 0; i < count; i++) {
        char *tag = make_tag(words[i]);
        if (tag == NULL) {
            puts("Not enough memory.");
            free_words(words, count);
            return 1;
        }
        if (i > 0) {
            printf(" ");
        }
        printf("%s", tag);
        free(tag);
    }
    printf("\n%zu tags\n", count);

    free_words(words, count);
    return 0;
}
```

    #red #green #blue
    3 tags

and no report. The "Not enough memory." paths never run in a test, so
LeakSanitizer cannot check them; they are fixed by reading the code.
When `copy_part` fails, `count` words have been stored so far, and
`free_words(words, count)` frees exactly those.

**Common mistakes.**

- `free(tag);` before `printf("%s", tag);`. That is a use after free,
  and ASan reports it at once.
- Freeing the words inside the printing loop. They are not needed after
  it here, but a later change that uses them again would read freed
  memory. Free a list where its owner is done with it.
- A `free(words);` at the end. `words` is a local array, not a block
  from `malloc`: GCC warns `'free' called on unallocated object`.

## Problem 3 — A pointer into a block that moved

**Problem.** Find out why a pointer to the largest number goes bad, and
replace it with an index.

**How to think about it.** The run stops at the fifth number:

    =================================================================
    ==187463==ERROR: AddressSanitizer: heap-use-after-free on address 0x7b3567de0018 at pc 0x6502e04b1694 bp 0x7ffc91024ea0 sp 0x7ffc91024e90
    READ of size 4 at 0x7b3567de0018 thread T0
        #0 0x6502e04b1693 in main exercises/30/homework/03-stale-pointer.c:47
        #1 0x7f1568a2a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #2 0x7f1568a2a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #3 0x6502e04b1264 in _start (/home/budi/c-work/stale-pointer+0x1264) (BuildId: be3100a7564eb1df22225ddf2eb0b84ef2ef4c68)

    0x7b3567de0018 is located 8 bytes inside of 16-byte region [0x7b3567de0010,0x7b3567de0020)
    freed by thread T0 here:
        #0 0x7f1568f2a6cf in realloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:81
        #1 0x6502e04b156d in main exercises/30/homework/03-stale-pointer.c:37
        #2 0x7f1568a2a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #3 0x7f1568a2a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #4 0x6502e04b1264 in _start (/home/budi/c-work/stale-pointer+0x1264) (BuildId: be3100a7564eb1df22225ddf2eb0b84ef2ef4c68)

    previously allocated by thread T0 here:
        #0 0x7f1568f2a6cf in realloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:81
        #1 0x6502e04b156d in main exercises/30/homework/03-stale-pointer.c:37
        #2 0x7f1568a2a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #3 0x7f1568a2a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #4 0x6502e04b1264 in _start (/home/budi/c-work/stale-pointer+0x1264) (BuildId: be3100a7564eb1df22225ddf2eb0b84ef2ef4c68)

    SUMMARY: AddressSanitizer: heap-use-after-free exercises/30/homework/03-stale-pointer.c:47 in main
    ...
    ==187463==ABORTING

The block was **freed by `realloc`**, at line 37. The list had
capacity 4; the fifth number made it grow to 8, `realloc` copied the
numbers to a new block and freed the old one. `largest` still pointed
to 42 in the old block: `8 bytes inside of 16-byte region` is element
2 of 4. The next comparison, `value > *largest` at line 47, read it.

Without ASan, glibc's `realloc` can sometimes grow a block where it is,
and the freed memory still holds the old numbers for a while, so the
program usually printed the right answer. ASan's `realloc` always moves
the block, which is why it finds this every time.

An index does not care where the block is: `numbers[largest]` always
reads the current block.

**Worked solution.**

```c
// Homework 30, problem 3 -- solution.
//
// The "freed by" section points to realloc: when the list grew from 4
// to 8, realloc moved the numbers to a new block and freed the old one,
// and largest still pointed into the old block. An index stays right
// wherever the block is, so the program keeps the position of the
// largest number instead, and reads numbers[largest] when it needs it.

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";
    int *numbers = NULL;
    size_t count = 0;
    size_t capacity = 0;
    size_t largest = 0;
    int value = 0;

    while (fgets(line, sizeof line, stdin) != NULL) {
        if (sscanf(line, "%d", &value) != 1) {
            puts("Skipped.");
            continue;
        }
        if (count == capacity) {
            size_t new_capacity = 4;
            if (capacity > 0) {
                new_capacity = capacity * 2;
            }
            int *bigger = realloc(numbers, new_capacity * sizeof *numbers);
            if (bigger == NULL) {
                puts("Not enough memory.");
                free(numbers);
                return 1;
            }
            numbers = bigger;
            capacity = new_capacity;
        }
        numbers[count] = value;
        if (count == 0 || value > numbers[largest]) {
            largest = count;
        }
        count++;
    }

    if (count == 0) {
        puts("No numbers.");
        return 0;
    }
    printf("%zu numbers, capacity %zu\n", count, capacity);
    printf("Largest: %d (number %zu)\n", numbers[largest], largest + 1);
    free(numbers);
    return 0;
}
```

    7
    3
    42
    5
    8
    1
    9
    6
    2
    9 numbers, capacity 16
    Largest: 42 (number 3)

The input lines are shown as typed, before Ctrl+D. `count == 0` takes
the place of `largest == NULL`: the first number is always the largest
so far. The position is printed as `largest + 1`, which replaces the
pointer subtraction `largest - numbers + 1` and its `%td`.

**Common mistakes.**

- Updating `largest` after every `realloc` with
  `largest = numbers + offset;`. It works, but every pointer into the
  block needs that care, and one forgotten update brings the bug back.
- Keeping the largest **value** in an `int`. That gives the value but
  not the position, which the output needs.

## Problem 4 — A bug ASan does not see

**Problem.** The total is wrong with no report. Find the bug with the
compiler.

**How to think about it.** Under ASan the run printed the three word
lines correctly, then `Total: -1688338360`. The per-word counts are
right, so `count_vowels` works and the problem is in how the total is
added up. ASan is silent because nothing is read outside a variable.
With `-O2`:

```bash
gcc -std=c17 -Wall -Wextra -pedantic -O2 -o quiet-bug exercises/30/homework/04-quiet-bug.c
```

Output:

    exercises/30/homework/04-quiet-bug.c: In function 'main':
    exercises/30/homework/04-quiet-bug.c:35:15: warning: 'total' is used uninitialized [-Wuninitialized]
       35 |         total += vowels;
          |         ~~~~~~^~~~~~~~~
    exercises/30/homework/04-quiet-bug.c:30:9: note: 'total' was declared here
       30 |     int total;
          |         ^~~~~

**Worked solution.**

```c
// Homework 30, problem 4 -- solution.
//
// total was never given a first value, so the sum started from whatever
// was in its memory. Reading an uninitialised variable is not a memory
// access outside a block, so AddressSanitizer does not report it. GCC
// sees it only with -O2: 'total' is used uninitialized. The fix is to
// start the sum at 0.

#include <stdio.h>
#include <string.h>

int count_vowels(const char *word) {
    int count = 0;
    for (const char *p = word; *p != '\0'; p++) {
        if (strchr("aeiou", *p) != NULL) {
            count++;
        }
    }
    return count;
}

int main(void) {
    const char *words[3] = {"banana", "sky", "queue"};
    int total = 0;

    for (size_t i = 0; i < 3; i++) {
        int vowels = count_vowels(words[i]);
        printf("%s: %d\n", words[i], vowels);
        total += vowels;
    }
    printf("Total: %d\n", total);
    return 0;
}
```

    banana: 3
    sky: 0
    queue: 4
    Total: 7

The starter compiled without ASan printed `Total: 7` on this machine:
the memory of `total` happened to hold 0. With ASan, the variables of
`main` are placed differently, and the garbage showed. A bug that
depends on what was in memory before can hide in one build and appear
in another.

**Common mistakes.**

- Trusting the build that prints 7. The value 0 was luck.
- Looking for the bug in `count_vowels`. Its output lines are right;
  only the line that uses `total` is wrong.

## Challenge — Make it run clean

**Problem.** Fix four memory bugs, one report at a time.

**How to think about it.** ASan stops at the first error, so each run
shows one bug. The four runs with the test input, shortened to the
lines that matter:

**Run 1:**

    ==189118==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x744d3afe0030 at pc 0x65085fc2d631 bp 0x7fffb0d0a5b0 sp 0x7fffb0d0a5a0
    WRITE of size 8 at 0x744d3afe0030 thread T0
        #0 0x65085fc2d630 in main exercises/30/homework/05-sorted-lines.c:94
    ...
    0x744d3afe0034 is located 0 bytes after 4-byte region [0x744d3afe0030,0x744d3afe0034)
    allocated by thread T0 here:
        #0 0x782d3c12a6cf in realloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:81
        #1 0x65085fc2d5c5 in main exercises/30/homework/05-sorted-lines.c:85

A write of 8 bytes, a pointer, at line 94, `lines[count] = line;`, into
a block of 4 bytes. The block was made at line 85 for a capacity of 4,
so it should be 4 pointers, 32 bytes. `sizeof **lines` is the size of a
`char`, 1: the `realloc` must use `sizeof *lines`, the size of one
element. (The address on the first line is 4 bytes before the one on
the "located" line, because the 8-byte write starts inside the block
and ends outside it.)

**Run 2:**

    ==192957==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x7ad412de0080 at pc 0x59fa9b087482 bp 0x7ffd21b23370 sp 0x7ffd21b23360
    WRITE of size 1 at 0x7ad412de0080 thread T0
        #0 0x59fa9b087481 in read_line exercises/30/homework/05-sorted-lines.c:57
        #1 0x59fa9b087534 in main exercises/30/homework/05-sorted-lines.c:73
    ...
    0x7ad412de0080 is located 0 bytes after 16-byte region [0x7ad412de0070,0x7ad412de0080)
    allocated by thread T0 here:
        #0 0x7eb413f2b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x59fa9b087350 in read_line exercises/30/homework/05-sorted-lines.c:33

One `char` written right after a 16-byte buffer, at line 57,
`text[length] = '\0';`. This happens for `watermelon juice`, 16
characters: the check `length == capacity` lets all 16 places fill
with letters, and the `'\0'` has nowhere to go. Chapter 29's
`read_line` grows when `length + 1 == capacity`, keeping one place for
the `'\0'`. Lines shorter than 16 characters never reach this, which is
why the test input has one of exactly that length.

**Run 3:**

    ==193557==ERROR: AddressSanitizer: heap-use-after-free on address 0x744f40de0050 at pc 0x782f41ee9c35 bp 0x7ffe1d5ffbb0 sp 0x7ffe1d5ff358
    READ of size 1 at 0x744f40de0050 thread T0
        #0 0x782f41ee9c34 in strcmp ../../../../src/libsanitizer/sanitizer_common/sanitizer_common_interceptors.inc:506
        #1 0x577bf7dcc50d in compare_pointers exercises/30/homework/05-sorted-lines.c:64
        #2 0x782f41e7ae82 in qsort_r ../../../../src/libsanitizer/sanitizer_common/sanitizer_common_interceptors.inc:10048
        #3 0x577bf7dcc66d in main exercises/30/homework/05-sorted-lines.c:98
    ...
    freed by thread T0 here:
        #0 0x782f41f2a3ff in free ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:51
        #1 0x577bf7dcc592 in main exercises/30/homework/05-sorted-lines.c:78

    previously allocated by thread T0 here:
        #0 0x782f41f2b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x577bf7dcc350 in read_line exercises/30/homework/05-sorted-lines.c:33

The stack trace goes through `strcmp`, `compare_pointers` and `qsort`
(ASan's `qsort` calls itself `qsort_r`) to `main` at line 98. The block
was freed at line 78, the `free(line);` for an empty line. After that
`free`, the program goes on and stores the freed line in the list: the
`continue` that should skip the rest of the loop is missing.

**Run 4:**

    apple
    fig
    pear
    watermelon juice
    4 different lines

    =================================================================
    ==193563==ERROR: LeakSanitizer: detected memory leaks

    Direct leak of 64 byte(s) in 4 object(s) allocated from:
        #0 0x7c7a6292b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x60a6308ed350 in read_line exercises/30/homework/05-sorted-lines.c:33
        #2 0x60a6308ed538 in main exercises/30/homework/05-sorted-lines.c:73
    ...
    Direct leak of 32 byte(s) in 1 object(s) allocated from:
        #0 0x7c7a6292a6cf in realloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:81
        #1 0x60a6308ed3b2 in read_line exercises/30/homework/05-sorted-lines.c:45
        #2 0x60a6308ed538 in main exercises/30/homework/05-sorted-lines.c:73
    ...
    SUMMARY: AddressSanitizer: 96 byte(s) leaked in 5 allocation(s).

The output is right now. The leaks are the five stored lines: four of
16 bytes from `malloc`, and `watermelon juice`, whose block `realloc`
grew to 32. They are direct leaks because `free(lines)` freed the
array that pointed to them. Each line must be freed before the array.

**Worked solution.**

```c
// Homework 30, challenge -- solution.
//
// Four fixes, in the order AddressSanitizer reports the bugs with the
// test input:
// 1. heap-buffer-overflow, WRITE of size 8 at lines[count] = line: the
//    array was sized with sizeof **lines (1 byte, a char) instead of
//    sizeof *lines (8 bytes, a char *).
// 2. heap-buffer-overflow, WRITE of size 1 in read_line, for the line
//    of 16 characters: the check length == capacity left no room for
//    the '\0'. It must be length + 1 == capacity.
// 3. heap-use-after-free in strcmp, called from qsort: the empty line
//    was freed and then stored anyway, because continue was missing.
// 4. LeakSanitizer: free(lines) freed only the array; every line leaked.
//    Each line is freed first, then the array.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns the next line from stdin without its '\n', in a new block the
// caller must free. Returns NULL at the end of input (when no character
// was read) and when memory runs out.
char *read_line(void) {
    size_t capacity = 16;
    size_t length = 0;
    char *text = malloc(capacity);
    if (text == NULL) {
        return NULL;
    }

    int c = getchar();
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
        c = getchar();
    }
    text[length] = '\0';
    return text;
}

int compare_pointers(const void *a, const void *b) {
    const char *const *left = a;
    const char *const *right = b;
    return strcmp(*left, *right);
}

int main(void) {
    char **lines = NULL;
    size_t count = 0;
    size_t capacity = 0;

    while (true) {
        char *line = read_line();
        if (line == NULL) {
            break;
        }
        if (line[0] == '\0') {
            free(line);                 // skip empty lines
            continue;
        }
        if (count == capacity) {
            size_t new_capacity = 4;
            if (capacity > 0) {
                new_capacity = capacity * 2;
            }
            char **bigger = realloc(lines, new_capacity * sizeof *lines);
            if (bigger == NULL) {
                puts("Not enough memory.");
                free(line);
                break;
            }
            lines = bigger;
            capacity = new_capacity;
        }
        lines[count] = line;
        count++;
    }

    qsort(lines, count, sizeof *lines, compare_pointers);

    size_t different = 0;
    for (size_t i = 0; i < count; i++) {
        if (i == 0 || strcmp(lines[i], lines[i - 1]) != 0) {
            puts(lines[i]);
            different++;
        }
    }
    printf("%zu different lines\n", different);

    for (size_t i = 0; i < count; i++) {
        free(lines[i]);
    }
    free(lines);
    return 0;
}
```

```bash
printf 'pear\napple\n\nwatermelon juice\npear\nfig\n' | ./sorted-lines
```

Output:

    apple
    fig
    pear
    watermelon juice
    4 different lines

and no report. The order of the reports is the order in which the
program reaches the bugs: the array is written on the first line, the
16-character line comes fourth, the sort comes after all reading, and
the leak check runs at the very end.

**Common mistakes.**

- Fixing several things at once on a guess, before reading the next
  report. One report, one fix, one run keeps each change tied to a bug.
- Fixing the use after free by removing `free(line);`. The report goes
  away, and the empty line is stored and printed as an empty first
  line. The `free` is right; the `continue` is missing.
- Testing only with short lines. Run 2 needs a line of exactly 16
  characters; without it, the `read_line` bug stays hidden.
- Freeing the array before the lines. The loop then reads `lines[i]`
  from a freed block: a use after free.

## Done?

You can now compile with `-g -fsanitize=address`, read a report from
the error line to the `SUMMARY`, tell an overflow from a use after free,
a double free and a leak, and you know which bug ASan cannot see and
how to keep it out. The
[Part 6 mini-project, Word Frequency](project-05-word-frequency.html),
puts all of Part 6 together, and checks the result with
AddressSanitizer.
