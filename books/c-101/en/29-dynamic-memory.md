# 29. Dynamic memory

Every array so far had its size written in the program: `int
scores[8]`, `char line[50]`. The size had to be chosen before the
program ran, large enough for the worst case and wasted in the usual
one. And a function could not hand back an array or a string it made,
because its local variables end when it returns (Chapters 24 and 26).

This chapter takes memory while the program runs, in exactly the size
needed, and keeps it for as long as the program wants:

1. Where variables live: the stack and the heap.
2. `malloc`, `calloc` and `free`.
3. Growing a block with `realloc`, and a list that grows as values come
   in.
4. Functions that return memory, and who must free it.
5. Copying strings, and reading a line of any length.
6. The mistakes that come with all this, by name.

The examples are in `exercises/29/`.

## The stack and the heap

A simple model is enough to use memory well. A running C program keeps
its data in two main places:

- **The stack** holds the local variables and parameters of the
  functions that are running. A call gets its space when it starts,
  and the space is taken back automatically when it returns. That is
  why a local's address is no good after the return (Chapter 26). The
  stack is small: 8 MB by default on Ubuntu, shared by all calls. Deep
  recursion runs out of it (Chapter 21), and so does a local array of
  millions of elements.
- **The heap** is a large pool of memory that the program asks for
  with a function call and gives back with another. A block from the
  heap has no name, only an address, and it stays until the program
  gives it back, however many functions return in between.

| | Stack | Heap |
|---|---|---|
| Taken by | declaring a local variable | `malloc`, `calloc`, `realloc` |
| Given back | automatically, when the function returns | with `free` |
| Size | fixed when the program is written | chosen at run time |
| Lives | until its function returns | until `free` |

String literals and global variables live in a third place, which
exists as long as the program does. This book does not need more
detail than that.

## `malloc` and `free`

`malloc(size)`, from `<stdlib.h>`, asks for a block of `size` bytes and
returns the address of its first byte, or `NULL` when there is not
enough memory. `free(pointer)` gives the block back. This is
`exercises/29/01-malloc.c`, which keeps as many readings as the user
asks for:

```c
// Chapter 29 example: an array whose size is known only when the
// program runs, taken from the heap with malloc and given back with free.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o malloc exercises/29/01-malloc.c
// Run:     ./malloc

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";
    int count = 0;

    printf("How many readings? ");
    if (fgets(line, sizeof line, stdin) == NULL) {
        printf("\n");
        return 1;
    }
    if (sscanf(line, "%d", &count) != 1 || count < 1) {
        puts("Need a whole number of at least 1.");
        return 1;
    }

    int *readings = malloc(count * sizeof *readings);
    if (readings == NULL) {
        puts("Not enough memory.");
        return 1;
    }

    int total = 0;
    for (int i = 0; i < count; i++) {
        printf("Reading %d: ", i + 1);
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            free(readings);
            return 1;
        }
        readings[i] = atoi(line);
        total += readings[i];
    }

    double average = (double) total / count;
    printf("Average: %.1f\nAbove average:", average);
    for (int i = 0; i < count; i++) {
        if (readings[i] > average) {
            printf(" %d", readings[i]);
        }
    }
    printf("\n");

    free(readings);
    return 0;
}
```

A run:

    How many readings? 5
    Reading 1: 18
    Reading 2: 22
    Reading 3: 19
    Reading 4: 25
    Reading 5: 21
    Average: 21.0
    Above average: 22 25

The lines that matter:

```c
int *readings = malloc(count * sizeof *readings);
```

- **The size is in bytes**: the number of elements times the size of
  one element. `sizeof *readings` is the size of what `readings` points
  to, an `int`. It means the same as `sizeof(int)`, but it stays right
  if the type of `readings` changes later. `sizeof` does not evaluate
  its operand, so `*readings` is never read; only its type is used. The
  parentheses that this book writes after `sizeof` are needed for a
  type name, not for an expression, so `sizeof *readings` is the usual
  way to write it.
- **The result is a `void *`**, an address with no type. In C it
  converts to `int *` without a cast.
- **The block is used like an array**: `readings[i]` is
  `*(readings + i)` (Chapter 27). It has no name and no `sizeof` of its
  own: `sizeof(readings)` is 8, the size of the pointer. The program
  keeps the count itself.

```c
if (readings == NULL) {
```

- **Always check for `NULL`.** `malloc` returns `NULL` when it cannot
  give the memory, and using that `NULL` as an array crashes. On a
  desktop this is rare, but it happens with a huge size, for example
  from a wrong calculation, and a check costs one line.

```c
free(readings);
```

- **Every block is freed once**, when the program no longer needs it.
  Every way out of the program after the `malloc` frees it, including
  the `return 1;` at the end of input in the reading loop. When a
  program ends, the operating system takes back all its memory anyway,
  but a program that runs for long, or a function called many times,
  must give back what it takes. Freeing everything is the habit that
  keeps both kinds correct.

The memory that `malloc` returns is **not initialised**: it holds
whatever was there before, like an uninitialised local variable
(Chapter 11). This program writes every element before it reads it.

::: try-this
Run `exercises/29/01-malloc.c` and answer `0`, then `-3`, then `abc`
to the first question. Then type `3` and end the input with Ctrl+D
after the first reading. Which `return` does each run take?
:::

## `calloc`: memory set to zero

`calloc(count, size)` asks for `count` elements of `size` bytes each,
and sets every byte to zero. For counters and totals, which must start
at 0, that saves a loop. This is `exercises/29/02-calloc.c`:

```c
// Chapter 29 example: calloc gives memory that is already set to zero,
// here one counter per letter of the alphabet.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o calloc exercises/29/02-calloc.c
// Run:     ./calloc

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    const char *text = "She sells sea shells by the sea shore";
    size_t *counts = calloc(26, sizeof *counts);
    if (counts == NULL) {
        puts("Not enough memory.");
        return 1;
    }

    for (const char *p = text; *p != '\0'; p++) {
        bool is_letter = isalpha(*p);
        if (is_letter) {
            counts[tolower(*p) - 'a']++;
        }
    }

    for (size_t i = 0; i < 26; i++) {
        if (counts[i] > 0) {
            printf("%c: %zu\n", (char) ('a' + i), counts[i]);
        }
    }

    free(counts);
    return 0;
}
```

Output:

    a: 2
    b: 1
    e: 7
    h: 4
    l: 4
    o: 1
    r: 1
    s: 8
    t: 1
    y: 1

- **`calloc(26, sizeof *counts)`** takes the count and the element size
  separately and multiplies them itself; if the product is too large
  for a `size_t`, it returns `NULL` instead of a block that is too
  small.
- **`tolower(*p) - 'a'`** turns a letter into 0 to 25: the codes of `a`
  to `z` follow each other (Chapter 13).
- **`counts[...]++`** is a standalone statement, so `++` is allowed by
  this book's rule.

Here the size is always 26, so `size_t counts[26] = {0};` on the stack
would do the same. `calloc` is for the cases where the number comes
from the input.

## Growing a block with `realloc`

Often the program does not know the count even when it starts reading:
it reads numbers until the input ends. The answer is to start with a
small block and make it larger when it is full. `realloc(pointer,
new_size)` does that: it returns the address of a block of `new_size`
bytes that starts with the old contents. It may grow the block where it
is, or take a new block, copy the contents and free the old one, so the
address can change. This is `exercises/29/03-grow.c`:

```c
// Chapter 29 example: a list that grows as numbers come in. When it is
// full, realloc doubles its capacity. The result goes into a temporary
// pointer first, so the old block is not lost if realloc fails.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o grow exercises/29/03-grow.c
// Run:     ./grow
// End the input with Ctrl+D on a new line.

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    size_t capacity = 4;
    size_t count = 0;
    int *numbers = malloc(capacity * sizeof *numbers);
    if (numbers == NULL) {
        puts("Not enough memory.");
        return 1;
    }

    char line[50] = "";
    int value = 0;
    printf("Type numbers, one per line. End with Ctrl+D.\n");
    while (fgets(line, sizeof line, stdin) != NULL) {
        if (sscanf(line, "%d", &value) != 1) {
            puts("Skipped.");
            continue;
        }
        if (count == capacity) {
            size_t new_capacity = capacity * 2;
            int *bigger = realloc(numbers, new_capacity * sizeof *numbers);
            if (bigger == NULL) {
                puts("Not enough memory; keeping what was read.");
                break;
            }
            numbers = bigger;
            capacity = new_capacity;
            printf("(capacity now %zu)\n", capacity);
        }
        numbers[count] = value;
        count++;
    }

    printf("%zu numbers:", count);
    for (size_t i = 0; i < count; i++) {
        printf(" %d", numbers[i]);
    }
    printf("\n");

    free(numbers);
    return 0;
}
```

A run:

    Type numbers, one per line. End with Ctrl+D.
    5
    8
    13
    abc
    Skipped.
    2
    7
    (capacity now 8)
    1
    9
    4
    8 numbers: 5 8 13 2 7 1 9 4

The list is three variables: `numbers` (the block), `count` (how many
are used) and `capacity` (how many fit). They are the capacity and
count of Chapter 23, with one difference: when `count` reaches
`capacity`, the list grows instead of refusing.

**The result of `realloc` goes into a temporary pointer.** If
`realloc` cannot get the memory, it returns `NULL` and leaves the old
block as it was. Written as

```c
numbers = realloc(numbers, new_capacity * sizeof *numbers);   // wrong
```

a failure would overwrite `numbers` with `NULL`. The old block would
still exist, but nothing would hold its address any more: the numbers
already read are lost, and the block can never be freed. With `bigger`,
the program can keep what it has. After a successful `realloc`, only
the new address may be used; the old one may point to a block that was
freed.

**The capacity doubles**: 4, 8, 16, 32. Growing by one element at a
time would call `realloc` for every number, and each call may copy the
whole list. With doubling, the elements copied over the whole run add
up to less than the final capacity, and after the first growth at least
half the block is in use.

::: try-this
Change the start capacity in `exercises/29/03-grow.c` to 1 and type 10
numbers. How many times does the capacity line appear? Then change
`capacity * 2` to `capacity + 1` and count again.
:::

## The list as functions

To use the list in more than one place, its code goes into functions.
Structs, which bundle the three variables into one, come in Chapter 31.
Until then the three stay separate, and a function that changes them
needs their addresses, like the pointer to a count in Chapter 26. This
is `exercises/29/04-list-functions.c`:

```c
// Chapter 29 example: the growable list as functions. The list is three
// variables in main; the functions receive their addresses so they can
// change them, including the pointer to the data itself (int **).
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o list-functions exercises/29/04-list-functions.c
// Run:     ./list-functions

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// Adds value at the end, growing the block when it is full. Returns
// false, and changes nothing, when there is not enough memory.
bool list_append(int **data, size_t *count, size_t *capacity, int value) {
    if (*count == *capacity) {
        size_t new_capacity = 4;
        if (*capacity > 0) {
            new_capacity = *capacity * 2;
        }
        int *bigger = realloc(*data, new_capacity * sizeof **data);
        if (bigger == NULL) {
            return false;
        }
        *data = bigger;
        *capacity = new_capacity;
    }
    (*data)[*count] = value;
    (*count)++;
    return true;
}

void list_print(const int *data, size_t count, size_t capacity) {
    printf("[");
    for (size_t i = 0; i < count; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("%d", data[i]);
    }
    printf("] (%zu used, capacity %zu)\n", count, capacity);
}

int main(void) {
    int *squares = NULL;                // empty list: no block yet
    size_t count = 0;
    size_t capacity = 0;

    list_print(squares, count, capacity);
    for (int n = 1; n <= 9; n++) {
        if (!list_append(&squares, &count, &capacity, n * n)) {
            puts("Not enough memory.");
            break;
        }
        if (n == 1 || n == 5 || n == 9) {
            list_print(squares, count, capacity);
        }
    }

    free(squares);
    return 0;
}
```

Output:

    [] (0 used, capacity 0)
    [1] (1 used, capacity 4)
    [1, 4, 9, 16, 25] (5 used, capacity 8)
    [1, 4, 9, 16, 25, 36, 49, 64, 81] (9 used, capacity 16)

- **`int **data`** is a pointer to a pointer. `list_append` may move the
  block, and then the caller's `squares` must change. To change the
  caller's `int` variable `count`, the function needs an `int *`; to
  change the caller's `int *` variable `squares`, it needs an `int **`.
  The call passes `&squares`, the address of the pointer variable.
- **Inside**, `*data` is the caller's pointer, so `*data = bigger;`
  stores the new address in `squares`. `(*data)[*count]` is the
  element at the end. The parentheses are needed: `[]` binds more
  tightly than `*`, so `*data[*count]` would mean `*(data[*count])`.
  The same goes for `(*count)++;`; `*count++` would move the pointer
  `count` instead of adding 1 to the count.
- **An empty list is `NULL` with count and capacity 0.**
  `realloc(NULL, size)` works like `malloc(size)`, so the first append
  needs no special case. The first capacity is 4; after that it
  doubles.
- **`list_print` only reads**, so it takes the block as
  `const int *data` and the count and capacity by value. With an empty
  list it receives `NULL`, which is fine because the loop never reads
  through it.
- **`main` frees the block once, at the end.** `free(NULL)` does
  nothing, so this is correct even when nothing was ever added.

## Returning memory from a function

Chapter 26 showed what goes wrong when a function returns the address
of a local variable. The same function with a local array:

```c
int *make_range(int first) {
    int values[5];
    for (int i = 0; i < 5; i++) {
        values[i] = first + i;
    }
    return values;
}
```

    local.c: In function 'make_range':
    local.c:8:12: warning: function returns address of local variable [-Wreturn-local-addr]
        8 |     return values;
          |            ^~~~~~

`values` is on the stack and ends with the call. A block from the heap
does not: it stays until `free`, so its address is still good after the
return. This is `exercises/29/05-return-heap.c`:

```c
// Chapter 29 example: functions that return memory from the heap. The
// block stays alive after the function returns; the caller owns it and
// must free it.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o return-heap exercises/29/05-return-heap.c
// Run:     ./return-heap

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns a new array of count numbers starting at first, or NULL.
// The caller must free it.
int *make_range(int first, size_t count) {
    int *values = malloc(count * sizeof *values);
    if (values == NULL) {
        return NULL;
    }
    for (size_t i = 0; i < count; i++) {
        values[i] = first + (int) i;
    }
    return values;
}

// Returns a new string with text written times times, or NULL.
// The caller must free it.
char *repeat(const char *text, size_t times) {
    size_t length = strlen(text);
    char *result = malloc(length * times + 1);     // + 1 for the '\0'
    if (result == NULL) {
        return NULL;
    }
    for (size_t i = 0; i < times; i++) {
        memcpy(result + i * length, text, length);
    }
    result[length * times] = '\0';
    return result;
}

int main(void) {
    int *range = make_range(10, 5);
    char *line = repeat("=-", 12);
    if (range == NULL || line == NULL) {
        puts("Not enough memory.");
        free(range);
        free(line);
        return 1;
    }

    puts(line);
    for (size_t i = 0; i < 5; i++) {
        printf("%d ", range[i]);
    }
    printf("\n");
    puts(line);

    free(range);
    free(line);
    return 0;
}
```

Output:

    =-=-=-=-=-=-=-=-=-=-=-=-
    10 11 12 13 14 
    =-=-=-=-=-=-=-=-=-=-=-=-

- **`make_range`** takes the block, fills it and returns its address.
  The function's local `values` (the pointer) ends with the call, but
  the block it pointed to does not.
- **`repeat`** builds a string: `length * times` characters plus one
  byte for the `'\0'`. `memcpy(destination, source, n)` from
  `<string.h>` copies exactly `n` bytes; here it copies the text
  without its `'\0'`, which is written once at the end.
- **Both return `NULL` when `malloc` fails**, and the caller checks.
  When one call succeeded and the other failed, the error path frees
  both: `free` on the `NULL` one does nothing.
- **The comment above each function says that the caller must free the
  result.** Nothing in the type `int *` says it; a pointer to a block
  from `malloc`, to a local array and to a literal all look the same.

This is the fourth way out of the problem of Chapter 26: return memory
that outlives the function, and make the caller responsible for it.

## Copying a string

A common job is to keep a copy of a string whose original will change,
such as the line buffer that `fgets` reuses. Many C libraries have
`strdup` for it. It is not part of C17 (it is in C23 and in POSIX), so
with this book's options GCC does not know it:

    copy.c: In function 'main':
    copy.c:6:18: error: implicit declaration of function 'strdup'; did you mean 'strcmp'? [-Wimplicit-function-declaration]
        6 |     char *copy = strdup("Keiko");
          |                  ^~~~~~
          |                  strcmp
    copy.c:6:18: error: initialization of 'char *' from 'int' makes pointer from integer without a cast [-Wint-conversion]

The function is two lines with `malloc` and `memcpy`, so this book
writes its own. This is `exercises/29/06-copy-string.c`:

```c
// Chapter 29 example: copy_string, a heap copy of a string. Each name
// read into the one line buffer is copied, so the list keeps its own
// text when the buffer is reused.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o copy-string exercises/29/06-copy-string.c
// Run:     ./copy-string

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns a new copy of text, or NULL. The caller must free it.
char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;     // the characters and the '\0'
    char *copy = malloc(size);
    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
}

int main(void) {
    char line[50] = "";
    char *names[3] = {NULL};
    size_t count = 0;

    while (count < 3) {
        printf("Name %zu: ", count + 1);
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            break;
        }
        line[strcspn(line, "\n")] = '\0';

        names[count] = copy_string(line);
        if (names[count] == NULL) {
            puts("Not enough memory.");
            break;
        }
        count++;
    }

    for (size_t i = 0; i < count; i++) {
        printf("%zu. %s\n", i + 1, names[i]);
    }

    for (size_t i = 0; i < count; i++) {
        free(names[i]);                 // main owns every copy
    }
    return 0;
}
```

A run:

    Name 1: Keiko
    Name 2: Budi
    Name 3: Ana
    1. Keiko
    2. Budi
    3. Ana

- **`strlen(text) + 1`**: the copy needs room for the `'\0'`, and
  `memcpy` copies it along with the characters.
- **`names[count] = copy_string(line);`** stores the address of a new
  block, so each name has memory of its own. This is the array of
  pointers of Chapter 28, now with text that was read at run time, and
  with names of any length up to the line size.
- **Each copy is freed** in a loop at the end, one `free` per
  `copy_string`.

::: try-this
In `exercises/29/06-copy-string.c`, replace `copy_string(line)` with
`line`, and remove the `free` loop. Type three names. What does the
list show, and why?
:::

## Ownership: who frees

Every block must be freed exactly once, so for every pointer to a heap
block the program must know which part of the code is responsible for
it. That part is the block's **owner**. The rules this book follows:

- **A function that returns a new block hands it to the caller.** The
  caller owns it and must free it, and the function's comment says so:
  `make_range`, `repeat`, `copy_string`.
- **A function that receives a pointer only uses it**, unless its name
  and comment say otherwise. `list_print` and `strlen` never free their
  argument.
- **Whoever stores a pointer in a list owns what it points to** until
  it is freed or handed on. `main` in `06-copy-string.c` owns every
  copy in `names`.
- **A function that takes and changes the owner's pointer**, as
  `list_append` does through `int **`, keeps the ownership with the
  caller; it only replaces one block with another.

When it is unclear who owns a block, two parts of the code free it, or
none does.

## Reading a line of any length

`fgets` with a 50-byte array cuts longer lines, and Chapter 18 threw the
rest away. With `realloc`, the buffer can grow until the whole line
fits. This is `exercises/29/07-read-line.c`, which reads one character
at a time with `getchar`:

```c
// Chapter 29 example: read a line of any length. The buffer starts
// small and doubles with realloc whenever it is full.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-line exercises/29/07-read-line.c
// Run:     ./read-line
// End the input with Ctrl+D on a new line.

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

int main(void) {
    int number = 0;

    while (true) {
        char *line = read_line();
        if (line == NULL) {
            break;
        }
        number++;
        printf("%d: %zu characters, starts \"%.10s\"\n", number, strlen(line), line);
        free(line);
    }
    printf("%d lines\n", number);
    return 0;
}
```

A run with input from `printf`, where `%0300d` prints the number 0
padded with zeros to 300 characters, and the last line has no `\n`:

```bash
(echo short; printf '%0300d\n' 0; echo; printf 'no newline at end') | ./read-line
```

Output:

    1: 5 characters, starts "short"
    2: 300 characters, starts "0000000000"
    3: 0 characters, starts ""
    4: 17 characters, starts "no newline"
    4 lines

- **The buffer starts at 16 bytes** and doubles when only one place is
  left, which is kept for the `'\0'`. The 300-character line makes it
  grow to 32, 64, 128, 256 and 512.
- **End of input** is `NULL` only when no character was read at all.
  An empty line returns an empty string, and a last line without `\n`
  is still returned.
- **`read_line` returns a new block on every call**, and the caller
  frees each one when it is done with it. The loop in `main` frees
  `line` before reading the next one.
- **`c` is an `int`**, because `getchar` returns `EOF`, which is not a
  `char` value (Chapter 18). It is stored as `(char) c` only after the
  check.

The same can be done with `fgets` in pieces: read into a fixed array,
append it to the growing buffer, and repeat until the piece ends with
`'\n'`. One character at a time is shorter to write, and for input
typed or piped into a program it is fast enough.

## Mistakes with heap memory

The compiler checks almost none of this. These mistakes have names,
because every C programmer meets them:

- **Leak**: a block that is never freed, usually because the last
  pointer to it was overwritten or went out of scope. A `malloc` in a
  loop without a matching `free` leaks once per round.
- **Use after free**: reading or writing a block after `free`. The
  pointer still holds the old address, but the memory may already be
  given to another `malloc`. One habit helps: set a pointer to `NULL`
  right after freeing it, if it stays in use, so a later use crashes at
  once instead of reading stale data.
- **Double free**: freeing the same block twice. glibc often notices and
  stops the program with `free(): double free detected in tcache 2`
  and `Aborted (core dumped)`, but not always.
- **Buffer overrun**: writing past the end of a block, most often by
  forgetting the `+ 1` for the `'\0'` or the `* sizeof *p`. The bytes
  after the block may belong to the heap's own bookkeeping, and the
  program fails later, in a `malloc` or `free` far from the mistake.
- **Freeing what did not come from `malloc`**: a local array, a
  literal, or a pointer into the middle of a block.

Each of these can make a program print the right output in a test and
fail later. GCC warns about a few simple cases at compile time, such
as a pointer used right after `free` in the same function. Chapter 30
shows a tool that finds the rest while the program runs:
AddressSanitizer.

## Homework

Homework files are in `exercises/29/homework/`. Each starter compiles
and runs as it is, except Problem 4, which is the "fix the error" kind.

::: homework
### Problem 1 — Reversed copy

Open `exercises/29/homework/01-reversed-copy.c`. Write
`int *reversed_copy(const int *values, size_t count)`, which returns a
new heap array with the numbers in reverse order, or `NULL`. `main`
prints it and frees it:

    Original: 3 1 4 1 5 9 2 6
    Reversed: 6 2 9 5 1 4 1 3

### Problem 2 — Join with the exact size

Open `exercises/29/homework/02-join.c`. Write
`char *join(const char *words[], size_t count, const char *separator)`,
which adds up the lengths first, takes one block of exactly the right
size, and fills it. Join all three moves, then one, then none:

    [rock, paper, scissors] (21 characters)
    [rock] (4 characters)
    [] (0 characters)

### Problem 3 — Numbers above the average

Open `exercises/29/homework/03-number-list.c`. Read whole numbers until
the end of input into a list that starts with capacity 2 and doubles.
Skip lines that are not numbers. Print the count, the capacity, the
average and the numbers above it. For the input `12`, `7`, `x`, `30`,
`18`, `3`:

    Skipped.
    5 numbers, capacity 8
    Average: 14.0
    Above average: 30 18

### Problem 4 — Fix the memory mistakes

Open `exercises/29/homework/04-fix-memory.c`. It has four mistakes:
an unchecked `malloc`, a leak, a use after free, and a `realloc` that
loses the old block on failure. GCC warns about one of them. Fix all
four so the program prints:

    Hello, Keiko!
    Hello, Budi!
    Scores: 70 85 90 95

### Challenge — Lines in reverse

Open `exercises/29/homework/05-reverse-lines.c`. Read every line, of any
length, with `read_line`, into a growable array of `char *`. At the end
of input, print the lines in reverse order with their original
numbers, then free everything:

    3: three
    2: two
    1: one
:::

Stuck or finished? Open the
[homework solutions page](29-dynamic-memory-solutions.html).
