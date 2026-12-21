# 30. Finding memory bugs

Chapters 22 to 29 kept running into the same problem: a C program can
read past the end of an array, use a block after `free`, or forget to
free it, and still print the right output. Nothing stops it, and the
mistake shows up later, somewhere else, or on another machine.

This chapter is about finding those mistakes on purpose, before they
find you:

1. Compiler warnings first: what GCC already catches.
2. AddressSanitizer, a checker built into GCC that watches every memory
   access while the program runs.
3. Reading its reports, top to bottom.
4. One real report for each mistake from Chapter 29, and for the
   off-by-one loop of Chapter 22.
5. What it does not find: uninitialised variables.
6. Habits that keep these bugs out in the first place.

The examples are in `exercises/30/`. Every one of them has a bug on
purpose.

## Compiler warnings first

The cheapest check is the one you already run. `-Wall -Wextra` have
caught memory mistakes several times in this book:

| Warning | Mistake | Chapter |
|---|---|---|
| `'p' is used uninitialized` | a pointer or variable read before it has a value | 26 |
| `function returns address of local variable` | `return &lowest;` | 26, 29 |
| `pointer 'scores' used after 'free'` | a use after `free` in the same function | 29 |
| `'free' called on unallocated object` | `free` on a local array | this chapter |

Chapter 22 added `-O2`. To make the program faster, GCC analyses it
more closely, and some warnings only come out of that analysis:
`iteration 5 invokes undefined behavior` for the off-by-one loop, and
`array subscript 5 is above array bounds`. So compile once with `-O2`
now and then, even when you do not need the speed. A warning is a bug
report that costs nothing; read each one, and fix it before looking for
anything else.

What the compiler cannot see is anything that depends on values at run
time: an index typed by the user, a size that came out of a
calculation, a pointer freed inside another function. For those, the
check has to happen while the program runs.

## AddressSanitizer

**AddressSanitizer**, ASan for short, is part of GCC. It was installed
with `build-essential` in Chapter 6. Turning it on takes two more
options in the compile line:

    gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o off-by-one exercises/22/04-off-by-one.c

- **`-fsanitize=address`** makes GCC add a check before every memory
  access in your code, and links in a library that replaces `malloc`
  and `free` with versions that track every block. It puts a few
  unused bytes, a **red zone**, around every array and every block.
  Touching a red zone, or a block that was freed, stops the program
  with a report.
- **`-g`** stores **debug information** in the program: which machine
  instruction came from which file, line and function. Without it, the
  report can only name functions, not lines. It does not change what
  the program does.

The first program to check is the off-by-one loop of Chapter 22,
`exercises/22/04-off-by-one.c`, unchanged. Its loop runs while
`i <= count`, so the last round reads `scores[5]` of a five-element
array. Compiled normally, it printed `Total: 410` and looked fine.
With AddressSanitizer:

```bash
gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o off-by-one exercises/22/04-off-by-one.c
./off-by-one
```

Output:

    =================================================================
    ==195205==ERROR: AddressSanitizer: stack-buffer-overflow on address 0x74e2347f0034 at pc 0x5fa1b27ae481 bp 0x7fff0c0338b0 sp 0x7fff0c0338a0
    READ of size 4 at 0x74e2347f0034 thread T0
        #0 0x5fa1b27ae480 in main exercises/22/04-off-by-one.c:17
        #1 0x78e23682a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #2 0x78e23682a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #3 0x5fa1b27ae184 in _start (/home/budi/c-work/off-by-one+0x1184) (BuildId: ca8dd3f33f128d807085020f93f5ca14ccc8a2ef)

    Address 0x74e2347f0034 is located in stack of thread T0 at offset 52 in frame
        #0 0x5fa1b27ae258 in main exercises/22/04-off-by-one.c:11

      This frame has 1 object(s):
        [32, 52) 'scores' (line 12) <== Memory access at offset 52 overflows this variable
    HINT: this may be a false positive if your program uses some custom stack unwind mechanism, swapcontext or vfork
          (longjmp and C++ exceptions *are* supported)
    SUMMARY: AddressSanitizer: stack-buffer-overflow exercises/22/04-off-by-one.c:17 in main
    Shadow bytes around the buggy address:
      0x74e2347efd80: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
      ...
    ==195205==ABORTING

The report is trimmed here: the "Shadow bytes" part is a table of about
thirty lines, shown here only by its first line and `...`. The program
stopped at the bad read, so `Total:` was never printed, and the exit
status is 1. In the terminal the report is in colour.

The numbers that start with `0x` are addresses, and `195205` is the
**process ID**, the number the system gave this run. Both change every
time the program runs, so your report will not match this one digit for
digit. Everything else will.

::: note
The paths in the reports in this chapter are shown as they appear on
the reader's machine of Chapter 6, user `budi`, working in `~/c-work`.
:::

## Reading a report

A report looks long, but it is read in a fixed order, and most of it can
be skipped. From the top:

1. **The error line.** `ERROR: AddressSanitizer: stack-buffer-overflow`
   is the kind of mistake. The rest of that line is addresses and can be
   ignored.
2. **What the program did.** `READ of size 4` is a read of 4 bytes, one
   `int`. A `WRITE` would be an assignment. The size helps to find the
   statement: 4 is an `int`, 1 a `char`, 8 a pointer or a `double`.
3. **The stack trace**, the lines numbered `#0`, `#1`, ...: the chain of
   calls that led to the access, the innermost first. Each line names a
   function and, thanks to `-g`, a file and line. Read down until the
   first line in **your** file. Here that is `#0`, `main` at
   `exercises/22/04-off-by-one.c:17`, which is `total += scores[i];`.
   The lines below it (`__libc_start_call_main`, `_start`) are the C
   library starting `main`; they are the same in every report.
4. **Where the memory is.** For a local array: which function's
   variables it is in, and a list of them with their places. `[32, 52)
   'scores'` means `scores` takes the bytes from 32 up to, but not
   including, 52: 20 bytes, five `int`s. The access was at 52, the first
   byte after it. For a heap block, this part says how large the block
   is and where it was allocated.
5. **`SUMMARY:`** repeats the kind and the place in one line. When a
   report scrolls past, this is the line to look for.

The rest, the `HINT` and the shadow bytes, is for unusual programs and
for the people who work on AddressSanitizer itself. This book never
needs it.

So this report says: in `main`, at line 17, the program read 4 bytes
right after the end of `scores`. That is the bug from Chapter 22,
found at run time, with no guessing.

::: try-this
Without `-g`, compile `exercises/22/04-off-by-one.c` with
`-fsanitize=address` and run it. What do the `#0` line and the
`SUMMARY` line show instead of `exercises/22/04-off-by-one.c:17`?
:::

## Heap buffer overflow

The same mistake with a block from `malloc` is a
**heap-buffer-overflow**. The most common cause is the one Chapter 29
warned about: forgetting the `+ 1` for the `'\0'`. This is
`exercises/30/01-heap-overflow.c`:

```c
// Chapter 30 example: this program has a bug on purpose. copy_string
// forgets the + 1 for the '\0', so memcpy writes one byte past the end
// of the block. The program still prints the right text. Compile it with
// AddressSanitizer to see the bug.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o heap-overflow exercises/30/01-heap-overflow.c
// Run:     ./heap-overflow

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns a new copy of text, or NULL. The caller must free it.
char *copy_string(const char *text) {
    size_t length = strlen(text);
    char *copy = malloc(length);            // BUG: no room for the '\0'
    if (copy != NULL) {
        memcpy(copy, text, length + 1);
    }
    return copy;
}

int main(void) {
    char *city = copy_string("Bandung");
    if (city == NULL) {
        puts("Not enough memory.");
        return 1;
    }

    printf("City: %s\n", city);
    free(city);
    return 0;
}
```

Compiled the usual way, without `-g -fsanitize=address`, it prints
`City: Bandung` and exits normally. With AddressSanitizer (the shadow
bytes are left out from here on):

    =================================================================
    ==186245==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x708c297e0017 at pc 0x746c2a928d2d bp 0x7fff34756260 sp 0x7fff34755a08
    WRITE of size 8 at 0x708c297e0017 thread T0
        #0 0x746c2a928d2c in memcpy ../../../../src/libsanitizer/sanitizer_common/sanitizer_common_interceptors_memintrinsics.inc:117
        #1 0x57a6ec5672ba in copy_string exercises/30/01-heap-overflow.c:17
        #2 0x57a6ec5672db in main exercises/30/01-heap-overflow.c:23
        #3 0x746c2a42a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x746c2a42a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x57a6ec5671a4 in _start (/home/budi/c-work/heap-overflow+0x11a4) (BuildId: fc6e474984432519b94fd092ae6a08aa897bef4b)

    0x708c297e0017 is located 0 bytes after 7-byte region [0x708c297e0010,0x708c297e0017)
    allocated by thread T0 here:
        #0 0x746c2a92b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x57a6ec567294 in copy_string exercises/30/01-heap-overflow.c:15
        #2 0x57a6ec5672db in main exercises/30/01-heap-overflow.c:23
        #3 0x746c2a42a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x746c2a42a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x57a6ec5671a4 in _start (/home/budi/c-work/heap-overflow+0x11a4) (BuildId: fc6e474984432519b94fd092ae6a08aa897bef4b)

    SUMMARY: AddressSanitizer: heap-buffer-overflow exercises/30/01-heap-overflow.c:17 in copy_string
    ...
    ==186245==ABORTING

Read it in the same order:

- **Kind**: `heap-buffer-overflow`, past the end of a block from the
  heap.
- **Access**: `WRITE of size 8`. `memcpy` was asked to copy 8 bytes, the
  7 letters of `Bandung` and the `'\0'`.
- **Stack trace**: `#0` is `memcpy`, in a file of the sanitizer library,
  not yours. ASan replaces `memcpy` with a checked version, so the error
  is found inside it. Read down: `#1` is the first line in your code,
  `copy_string` at line 17, the `memcpy` call. `#2` shows who called
  `copy_string`: `main`, line 23.
- **The block**: `0 bytes after 7-byte region`. The block is 7 bytes,
  and the write went to the byte right after it. **`allocated by thread
  T0 here`** is a second stack trace: where the block came from.
  `copy_string`, line 15, `malloc(length)`. Seven bytes for an 8-byte
  string: the `+ 1` is missing.

"0 bytes after" a block means the first byte past the end: almost
always an off-by-one or a missing `'\0'`. A larger number, such as
`36 bytes after 4-byte region`, usually means a size in elements where
bytes were needed, such as `malloc(count)` without `* sizeof *p`.

The fix is `malloc(length + 1)`. ASan stopped the program inside
`copy_string`, so `City:` was never printed: **the program stops at the
first error**. When a report is fixed, run again; there may be another
one behind it.

::: try-this
Chapter 13 said that `word[10] = 'x';` writes outside a 10-character
array without a word from GCC. Add that line to
`exercises/13/04-change-letters.c` after the first `printf`, then
compile and run it with `-g -fsanitize=address`. What is the kind of
error, is it a READ or a WRITE, and of what size?
:::

## Use after free

`exercises/30/02-use-after-free.c` keeps a list of copied names and
finds the longest. Then it frees the names one statement too early:

```c
// Chapter 30 example: this program has a bug on purpose. main frees the
// names, then prints the longest one, which was one of the freed blocks.
// GCC does not warn, because the free happens inside another function.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o use-after-free exercises/30/02-use-after-free.c
// Run:     ./use-after-free

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns a new copy of text, or NULL. The caller must free it.
char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;
    char *copy = malloc(size);
    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
}

void free_names(char *names[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        free(names[i]);
    }
}

// Returns the longest name. It points into the list; it is not a copy.
const char *longest_name(char *names[], size_t count) {
    const char *longest = names[0];
    for (size_t i = 1; i < count; i++) {
        if (strlen(names[i]) > strlen(longest)) {
            longest = names[i];
        }
    }
    return longest;
}

int main(void) {
    const char *originals[3] = {"Ana", "Keiko", "Budi"};
    char *names[3] = {NULL};

    for (size_t i = 0; i < 3; i++) {
        names[i] = copy_string(originals[i]);
        if (names[i] == NULL) {
            puts("Not enough memory.");
            free_names(names, i);
            return 1;
        }
    }

    const char *longest = longest_name(names, 3);
    free_names(names, 3);
    printf("Longest: %s\n", longest);    // BUG: longest was freed above
    return 0;
}
```

Without ASan, one run printed `Longest: ` followed by a few bytes of
garbage. The freed block had already been reused by the C library for
its own bookkeeping. Another run, or another program, could print
`Keiko` and hide the bug completely. With ASan:

    =================================================================
    ==186249==ERROR: AddressSanitizer: heap-use-after-free on address 0x77d02f7e0030 at pc 0x7bb0308d0cae bp 0x7fffb772b330 sp 0x7fffb772aaa8
    READ of size 2 at 0x77d02f7e0030 thread T0
        #0 0x7bb0308d0cad in printf_common ../../../../src/libsanitizer/sanitizer_common/sanitizer_common_interceptors_format.inc:567
        #1 0x7bb0308f18d3 in vprintf ../../../../src/libsanitizer/sanitizer_common/sanitizer_common_interceptors.inc:1731
        #2 0x7bb0308f3aa4 in printf ../../../../src/libsanitizer/sanitizer_common/sanitizer_common_interceptors.inc:1791
        #3 0x6475f0ece7b6 in main exercises/30/02-use-after-free.c:53
        #4 0x7bb03042a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #5 0x7bb03042a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #6 0x6475f0ece244 in _start (/home/budi/c-work/use-after-free+0x1244) (BuildId: 186c42b5d2b5ecd073f2319f4f43b0b8d3d644f6)

    0x77d02f7e0030 is located 0 bytes inside of 6-byte region [0x77d02f7e0030,0x77d02f7e0036)
    freed by thread T0 here:
        #0 0x7bb03092a3ff in free ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:51
        #1 0x6475f0ece3bc in free_names exercises/30/02-use-after-free.c:23
        #2 0x6475f0ece798 in main exercises/30/02-use-after-free.c:52
        #3 0x7bb03042a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x7bb03042a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x6475f0ece244 in _start (/home/budi/c-work/use-after-free+0x1244) (BuildId: 186c42b5d2b5ecd073f2319f4f43b0b8d3d644f6)

    previously allocated by thread T0 here:
        #0 0x7bb03092b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x6475f0ece338 in copy_string exercises/30/02-use-after-free.c:14
        #2 0x6475f0ece6e1 in main exercises/30/02-use-after-free.c:43
        #3 0x7bb03042a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x7bb03042a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x6475f0ece244 in _start (/home/budi/c-work/use-after-free+0x1244) (BuildId: 186c42b5d2b5ecd073f2319f4f43b0b8d3d644f6)

    SUMMARY: AddressSanitizer: heap-use-after-free exercises/30/02-use-after-free.c:53 in main
    ...
    ==186249==ABORTING

This report has **three** stack traces, and together they tell the
whole story of the block:

- **The access**: `printf` read the block (`#0` to `#2` are inside
  `printf`), called from `main` at line 53, the `printf("Longest: ...")`.
- **`freed by thread T0 here`**: `free` was called in `free_names` at
  line 23, which `main` called at line 52.
- **`previously allocated by thread T0 here`**: the block was made by
  `malloc` in `copy_string` at line 14, called from `main` at line 43.
  The region is 6 bytes: `Keiko` and its `'\0'`.

`READ of size 2` is what `printf` was about to read from the freed
bytes. For a use after free the size says little; the kind and the
three places say everything. The fix is to move `free_names(names, 3);`
after the `printf`: the last use of a block must come before its
`free`.

GCC warned about a use after free in Chapter 29, where the `free` and
the use were in the same function. Here the `free` is inside
`free_names`, so GCC does not see it. ASan does not care where the
`free` was.

## Double free

A block must be freed exactly once. `exercises/30/03-double-free.c`
has two pointers to the same name and frees through both:

```c
// Chapter 30 example: this program has a bug on purpose. winner is a
// second pointer to one of the names, and the program frees through
// both: the list frees every name, then winner frees one of them again.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o double-free exercises/30/03-double-free.c
// Run:     ./double-free

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns a new copy of text, or NULL. The caller must free it.
char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;
    char *copy = malloc(size);
    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
}

void free_names(char *names[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        free(names[i]);
    }
}

int main(void) {
    const char *originals[3] = {"Ana", "Keiko", "Budi"};
    int scores[3] = {82, 91, 67};
    char *names[3] = {NULL};

    for (size_t i = 0; i < 3; i++) {
        names[i] = copy_string(originals[i]);
        if (names[i] == NULL) {
            puts("Not enough memory.");
            free_names(names, i);
            return 1;
        }
    }

    size_t best = 0;
    for (size_t i = 1; i < 3; i++) {
        if (scores[i] > scores[best]) {
            best = i;
        }
    }
    char *winner = names[best];
    printf("Winner: %s\n", winner);

    free_names(names, 3);
    free(winner);                       // BUG: names[best] is already freed
    return 0;
}
```

Without ASan, glibc notices this one:

    Winner: Keiko
    free(): double free detected in tcache 2
    Aborted (core dumped)

That message says what happened, but not where. With ASan:

    Winner: Keiko
    =================================================================
    ==186254==ERROR: AddressSanitizer: attempting double-free on 0x7a6c593e0030 in thread T0:
        #0 0x7e4c5a52a3ff in free ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:51
        #1 0x613f9c8e68fd in main exercises/30/03-double-free.c:51
        #2 0x7e4c5a02a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #3 0x7e4c5a02a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #4 0x613f9c8e6284 in _start (/home/budi/c-work/double-free+0x1284) (BuildId: 77754dce12ef8a4102d3593646906168a11304be)

    0x7a6c593e0030 is located 0 bytes inside of 6-byte region [0x7a6c593e0030,0x7a6c593e0036)
    freed by thread T0 here:
        #0 0x7e4c5a52a3ff in free ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:51
        #1 0x613f9c8e63fc in free_names exercises/30/03-double-free.c:23
        #2 0x613f9c8e68ee in main exercises/30/03-double-free.c:50
        #3 0x7e4c5a02a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x7e4c5a02a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x613f9c8e6284 in _start (/home/budi/c-work/double-free+0x1284) (BuildId: 77754dce12ef8a4102d3593646906168a11304be)

    previously allocated by thread T0 here:
        #0 0x7e4c5a52b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x613f9c8e6378 in copy_string exercises/30/03-double-free.c:14
        #2 0x613f9c8e66fc in main exercises/30/03-double-free.c:33
        #3 0x7e4c5a02a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x7e4c5a02a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x613f9c8e6284 in _start (/home/budi/c-work/double-free+0x1284) (BuildId: 77754dce12ef8a4102d3593646906168a11304be)

    SUMMARY: AddressSanitizer: attempting double-free exercises/30/03-double-free.c:51 in main
    ==186254==ABORTING

The first stack trace is the second `free`, line 51. `freed by` is the
first one, inside `free_names`. Two places free the same block, so the
question is the one from Chapter 29: **who owns it?** The list owns
every name; `winner` only borrows one to print it. The fix is to delete
`free(winner);`. To make the borrowing visible in the type, `winner`
can be a `const char *`: then `free(winner)` gets a warning about a
discarded `const`.

`Winner: Keiko` comes first here because the program printed it before
the bad `free`. Output that comes before the report is the program
working normally up to the bug.

## Memory leaks

A leak does no damage at the moment it happens, so there is no access
to stop the program at. Instead, ASan includes **LeakSanitizer**,
which runs when the program ends: it looks for blocks that were never
freed and that no pointer in the program points to any more. On Linux
it is on by default with `-fsanitize=address`.

`exercises/30/04-leak.c` has two leaks:

```c
// Chapter 30 example: this program has two leaks on purpose. Each
// shouted copy is printed and never freed, and at the end neither the
// names nor the array that holds them are freed. The output is right;
// LeakSanitizer reports the leaks when the program ends.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o leak exercises/30/04-leak.c
// Run:     ./leak

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns a new copy of text, or NULL. The caller must free it.
char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;
    char *copy = malloc(size);
    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
}

// Returns a new upper-case copy of text, or NULL. The caller must free it.
char *shout(const char *text) {
    char *loud = copy_string(text);
    if (loud == NULL) {
        return NULL;
    }
    for (char *p = loud; *p != '\0'; p++) {
        *p = (char) toupper(*p);
    }
    return loud;
}

int main(void) {
    const char *originals[3] = {"Ana", "Keiko", "Budi"};
    char **names = malloc(3 * sizeof *names);
    if (names == NULL) {
        puts("Not enough memory.");
        return 1;
    }

    for (size_t i = 0; i < 3; i++) {
        names[i] = copy_string(originals[i]);
        if (names[i] == NULL) {
            puts("Not enough memory.");
            return 1;
        }
    }

    for (size_t i = 0; i < 3; i++) {
        char *loud = shout(names[i]);
        if (loud == NULL) {
            puts("Not enough memory.");
            return 1;
        }
        printf("%s! ", loud);           // BUG: loud is never freed
    }
    printf("\n");

    return 0;                           // BUG: names and the array leak
}
```

The whole run, with the program's own output first:

    ANA! KEIKO! BUDI! 

    =================================================================
    ==186256==ERROR: LeakSanitizer: detected memory leaks

    Direct leak of 24 byte(s) in 1 object(s) allocated from:
        #0 0x7eadec92b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x60306686958d in main exercises/30/04-leak.c:37
        #2 0x7eadec42a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #3 0x7eadec42a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #4 0x603066869264 in _start (/home/budi/c-work/leak+0x1264) (BuildId: 1caf04a11a509f634454b7e43a94c389ed6bdd49)

    Direct leak of 15 byte(s) in 3 object(s) allocated from:
        #0 0x7eadec92b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x603066869358 in copy_string exercises/30/04-leak.c:16
        #2 0x60306686939c in shout exercises/30/04-leak.c:25
        #3 0x60306686970c in main exercises/30/04-leak.c:52
        #4 0x7eadec42a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #5 0x7eadec42a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #6 0x603066869264 in _start (/home/budi/c-work/leak+0x1264) (BuildId: 1caf04a11a509f634454b7e43a94c389ed6bdd49)

    Indirect leak of 15 byte(s) in 3 object(s) allocated from:
        #0 0x7eadec92b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x603066869358 in copy_string exercises/30/04-leak.c:16
        #2 0x603066869625 in main exercises/30/04-leak.c:44
        #3 0x7eadec42a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x7eadec42a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x603066869264 in _start (/home/budi/c-work/leak+0x1264) (BuildId: 1caf04a11a509f634454b7e43a94c389ed6bdd49)

    SUMMARY: AddressSanitizer: 54 byte(s) leaked in 7 allocation(s).

A leak report is a list of groups. Blocks that leaked from the same
place are counted together, and each group has one stack trace: where
those blocks were allocated. It cannot say where they should have been
freed; that is for you to decide, with the ownership rules of
Chapter 29.

- **`Direct leak of 24 byte(s) in 1 object(s)`**, from `main` line 37:
  the array `names`, 3 pointers of 8 bytes. No pointer anywhere points
  to it any more, so it is a **direct** leak.
- **`Direct leak of 15 byte(s) in 3 object(s)`**, from `copy_string`,
  called by `shout`, called by `main` at line 52: the three shouted
  copies, `ANA`, `KEIKO` and `BUDI`, 4 + 6 + 5 bytes. One per round of
  the loop; each round overwrote `loud` and lost the previous block.
- **`Indirect leak of 15 byte(s) in 3 object(s)`**, from `copy_string`
  called by `main` at line 44: the three names. Something still points
  to them, the leaked array `names`, but nothing points to that. An
  **indirect** leak is a block that is reachable only from other leaked
  blocks. Fix the direct leaks first: freeing the array correctly
  (each name, then the array) fixes these as well.

The two fixes: `free(loud);` after the `printf` in the loop, and before
`return 0;` a loop that frees `names[i]`, then `free(names);`.

Note that a leak report changes the **exit status** to 1, even though
`main` returned 0. Chapter 38 shows where the exit status is used.

::: try-this
Fix only the second leak in `exercises/30/04-leak.c`: free each name,
then the array, at the end of `main`. Run it again. Which groups are
left? Then free `names` but not the names in it: what kind of leak are
the names now, and why?
:::

## Returning the address of a local

Chapter 26 showed `return &lowest;`, which GCC catches with a warning
and turns into `NULL`. Through one more pointer, GCC no longer sees
it. This is `exercises/30/05-return-local.c`:

```c
// Chapter 30 example: this program has a bug on purpose. lowest_of
// returns the address of its local variable lowest, through a second
// pointer, so GCC does not warn. Without AddressSanitizer the program
// prints the right number, because nothing has reused that memory yet.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o return-local exercises/30/05-return-local.c
// Run:     ./return-local

#include <stdio.h>

int *lowest_of(const int values[], size_t count) {
    int lowest = values[0];
    for (size_t i = 1; i < count; i++) {
        if (values[i] < lowest) {
            lowest = values[i];
        }
    }
    int *result = &lowest;
    return result;                      // BUG: lowest ends with the call
}

int main(void) {
    int temps[5] = {31, 28, 33, 27, 30};
    int *lowest = lowest_of(temps, 5);
    printf("Lowest: %d\n", *lowest);
    return 0;
}
```

It compiles without a warning, and the normal build prints
`Lowest: 27`, the right answer, from memory that no longer belongs to
anything. With ASan:

    =================================================================
    ==186260==ERROR: AddressSanitizer: stack-use-after-return on address 0x6c90926f0020 at pc 0x594c8d5926ff bp 0x7ffe3b5e4c10 sp 0x7ffe3b5e4c00
    READ of size 4 at 0x6c90926f0020 thread T0
        #0 0x594c8d5926fe in main exercises/30/05-return-local.c:24
        #1 0x70909482a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #2 0x70909482a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #3 0x594c8d5921a4 in _start (/home/budi/c-work/return-local+0x11a4) (BuildId: c20fbe2fa2a01753bf83804ae59861d404f39340)

    Address 0x6c90926f0020 is located in stack of thread T0 at offset 32 in frame
        #0 0x594c8d592278 in lowest_of exercises/30/05-return-local.c:10

      This frame has 1 object(s):
        [32, 36) 'lowest' (line 11) <== Memory access at offset 32 is inside this variable
    HINT: this may be a false positive if your program uses some custom stack unwind mechanism, swapcontext or vfork
          (longjmp and C++ exceptions *are* supported)
    SUMMARY: AddressSanitizer: stack-use-after-return exercises/30/05-return-local.c:24 in main
    ...
    ==186260==ABORTING

**`stack-use-after-return`**: `main`, line 24, read 4 bytes that were
the variable `lowest` of `lowest_of` (declared on line 11), after
`lowest_of` had returned.

This check costs more than the others, so ASan has a run-time option
for it. In the GCC of this book's Ubuntu it is on by default. Run
options go in the environment variable `ASAN_OPTIONS`, and
`help=1` lists them all with their current values:

```bash
ASAN_OPTIONS=help=1 ./return-local
```

Output:

    ...
    	detect_stack_use_after_return
    		- Enables stack-use-after-return checking at run-time. (Current Value: true)
    ...

If yours says `false` (older GCC versions had it off), turn it on for
one run:

    ASAN_OPTIONS=detect_stack_use_after_return=1 ./return-local

With the check turned off (`detect_stack_use_after_return=0`), this
program prints `Lowest: 27` under ASan too, with no report.

## What AddressSanitizer does not find

ASan checks where memory is read and written. It does **not** check
whether a value was ever given. `exercises/30/06-uninitialised.c`:

```c
// Chapter 30 example: this program has a bug on purpose. total is never
// set to 0, so the sum starts from whatever was in that memory.
// AddressSanitizer does not report it; -O2 makes GCC warn about it.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o uninitialised exercises/30/06-uninitialised.c
// Run:     ./uninitialised

#include <stdio.h>

int sum(const int *values, size_t count) {
    int total;                          // BUG: should be int total = 0;
    for (size_t i = 0; i < count; i++) {
        total += values[i];
    }
    return total;
}

int main(void) {
    int scores[4] = {70, 85, 90, 95};
    printf("Total: %d\n", sum(scores, 4));
    return 0;
}
```

It compiles without a warning, with or without ASan. A normal run
printed `Total: 480`; with ASan, `Total: 33104`. Both are wrong (the
answer is 340), and neither run has a report: `total` is a real
variable inside `sum`'s memory, so every access to it is allowed. With
`-O2`, GCC finds it:

```bash
gcc -std=c17 -Wall -Wextra -pedantic -O2 -o uninitialised exercises/30/06-uninitialised.c
```

Output:

    exercises/30/06-uninitialised.c: In function 'sum':
    exercises/30/06-uninitialised.c:12:15: warning: 'total' may be used uninitialized [-Wmaybe-uninitialized]
       12 |         total += values[i];
          |         ~~~~~~^~~~~~~~~~~~
    exercises/30/06-uninitialised.c:10:9: note: 'total' was declared here
       10 |     int total;                          // BUG: should be int total = 0;
          |         ^~~~~
    exercises/30/06-uninitialised.c: In function 'main':
    exercises/30/06-uninitialised.c:10:9: warning: 'total' is used uninitialized [-Wuninitialized]

The second warning comes from `main` because `-O2` copied `sum` into
`main`, where it is called. The same holds for memory from `malloc`,
which is not initialised either (Chapter 29): reading it before writing
it gives no ASan report.

Two defences, and the second is the one that always works:

- **Compile with `-O2` now and then** and read the warnings. GCC does
  not find every case.
- **Give every variable a value where it is declared**: `int total = 0;`,
  `char *line = NULL;`, `char buffer[50] = "";`. This book has done it
  since Chapter 11, for exactly this reason. Use `calloc` when a block
  must start at zero.

ASan also only finds bugs **on the paths the program takes**. If the
off-by-one is in a branch that runs only for an empty line, a test
without an empty line runs clean. Test with the unusual inputs too:
nothing, one item, an empty line, a very long line, exactly the size
where a buffer grows.

## Two builds

ASan makes a program slower, often around twice as slow, and it uses
much more memory, for the red zones and for keeping freed blocks
unused for a while so that uses after free can be caught. So keep two
compile lines:

    gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o word-count word-count.c
    gcc -std=c17 -Wall -Wextra -pedantic -O2 -o word-count word-count.c

The first is for writing and testing: run every test with it. The
second is the normal build, for using the program, and it gives the
`-O2` warnings as a bonus. A program that is correct behaves the same
with both. From here on, the examples in this book keep the plain
compile line, and you can add `-g -fsanitize=address` whenever you test.

A clean run under ASan prints nothing extra. Chapter 29's
`read_line`, with input that makes the buffer grow five times:

```bash
gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o read-line exercises/29/07-read-line.c
(echo short; printf '%0300d\n' 0; echo; printf 'no newline at end') | ./read-line
```

Output:

    1: 5 characters, starts "short"
    2: 300 characters, starts "0000000000"
    3: 0 characters, starts ""
    4: 17 characters, starts "no newline"
    4 lines

No report, no leaks, exit status 0.

## The names, in one table

| Report says | Mistake |
|---|---|
| `stack-buffer-overflow` | index past the end (or before the start) of a local array |
| `global-buffer-overflow` | the same, for a global or `static` array |
| `heap-buffer-overflow` | past the end of a block from `malloc`: a missing `+ 1` or `* sizeof *p` |
| `heap-use-after-free` | a block used after `free`, or after `realloc` moved it |
| `attempting double-free` | a block freed twice: two owners |
| `attempting free on address which was not malloc()-ed` | `free` on a local array, a literal, or the middle of a block |
| `stack-use-after-return` | a pointer to a local variable used after its function returned |
| `LeakSanitizer: detected memory leaks` | blocks never freed |

## Habits

ASan finds bugs after they are written. These habits stop most of them
from being written:

- **Initialise every variable where it is declared.** Numbers to `0`,
  pointers to `NULL` or to what they will point to, buffers to `""`.
  This is the only defence against the bug ASan cannot see.
- **Check every `malloc`, `calloc` and `realloc`.** And put the result
  of `realloc` in a temporary pointer.
- **Size blocks with `count * sizeof *p`, and strings with `+ 1`.**
- **One owner frees each block.** Write in a function's comment when
  the caller must free the result. A second pointer to a block only
  borrows it.
- **Set a pointer to `NULL` after `free`** when the variable stays in
  use. A later `free` of it does nothing, and a later use crashes at
  once instead of reading stale data.
- **Never keep a pointer into a block that can grow.** `realloc` may
  move it; keep an index instead.
- **Fix warnings first**, with `-Wall -Wextra`, and look at `-O2` now
  and then.
- **Test with ASan before you call a program done**, including the
  unusual inputs. Fix the first report, then run again.

## Homework

Homework files are in `exercises/30/homework/`. Each starter compiles
without warnings and runs, and has bugs on purpose: the task is to find
them with AddressSanitizer (Problem 4: with the compiler) and fix them.
Compile every one with `-g -fsanitize=address`, as in its Compile line.

::: homework
### Problem 1 — Read the report

Open `exercises/30/homework/01-average.c`. Run it with ASan, and before
changing anything, write down from the report: the kind of error, READ
or WRITE and its size, the file, line and function where it happened,
and the line where the block was allocated and its size. Then fix it:

    Readings: 18 22 19 25 21
    Average: 21.0

### Problem 2 — Plug the leaks

Open `exercises/30/homework/02-tags.c`. The output is right, and
LeakSanitizer reports two groups of leaks at the end. Add the missing
`free` calls, including on the "Not enough memory." paths, so that the
run ends with no report:

    #red #green #blue
    3 tags

### Problem 3 — A pointer into a block that moved

Open `exercises/30/homework/03-stale-pointer.c`. It keeps a pointer to
the largest number in a growing list. Run it with ASan and type 7, 3,
42, 5, 8, 1, 9, 6, 2, one per line. Which function does the `freed by`
section name? Fix the program by keeping the index of the largest
number instead of a pointer:

    9 numbers, capacity 16
    Largest: 42 (number 3)

### Problem 4 — A bug ASan does not see

Open `exercises/30/homework/04-quiet-bug.c`. Under ASan the total is
wrong and there is no report. Compile it with `-O2` (without
`-fsanitize=address`), read the warning, and fix the bug:

    banana: 3
    sky: 0
    queue: 4
    Total: 7

### Challenge — Make it run clean

Open `exercises/30/homework/05-sorted-lines.c`. It reads lines, skips
empty ones, sorts the rest and prints each different line once. It has
four memory bugs. Run it with the test input from its header comment,
fix the bug in the first report, run again, and repeat until the run
ends with no report. Write down the kind of each bug as you go:

```bash
printf 'pear\napple\n\nwatermelon juice\npear\nfig\n' | ./sorted-lines
```

Output:

    apple
    fig
    pear
    watermelon juice
    4 different lines
:::

Stuck or finished? Open the
[homework solutions page](30-memory-bugs-solutions.html).
