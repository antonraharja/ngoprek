# 35. Designing a small module

Chapter 25 split a program into a header and a `.c` file, and called
the pair a module. Since then, the data has grown: structs that own
heap memory (Chapter 32), lists and queues (Chapter 34). Every program
so far defined its structs at the top of the one file that used them,
and `main` could reach into any member. This chapter puts such a data
structure behind a header, so that the rest of the program can use it
only through its functions.

It covers:

1. What a module promises, and designing the interface before the
   code.
2. Opaque types: a struct that other files can point to but not open.
3. Constructor and destructor pairs.
4. Reporting success with `bool` and handing results back through
   pointers.
5. `const` in the interface.
6. Documenting every function in the header.
7. Testing a module with a small test program, `assert` and
   AddressSanitizer.
8. A second module: a text buffer that grows.

The examples are in `exercises/35/`. Each example is a folder with
several files, as in Chapter 25.

## What a module promises

A module has two sides:

- The **interface**: the header. It says what the module offers: the
  types, the functions, their parameters, and what each function does.
  This is what other files see.
- The **implementation**: the `.c` file. It says how: the struct
  members, the loops, the `malloc` calls, the private helpers.

A program that uses the module depends only on the interface. As long
as the header stays the same, the `.c` file can change completely, for
example from an array to a linked list, and no other file has to
change. That is the reason to keep the two apart, and the reason to
decide the interface first. Before writing any code, answer these
questions for every function:

- **What does it do?** One sentence. If it needs "and", it may be two
  functions.
- **What does it need, and what does it change?** The parameters, and
  which of them are only read.
- **What does it give back?** A value, a pointer, or a `bool` for
  success.
- **What can go wrong?** Not enough memory, an empty structure, a name
  that is not there. And what happens then: does the function change
  anything?
- **Who owns the memory?** Who frees what the function returns, and
  how long a returned pointer stays valid.

The answers become the header. Then write a short program that uses
the header, as if the module existed. If that program is awkward to
write, the interface is wrong, and changing it now costs nothing.

## The interface of a stack

The first example is a **stack** of `int`s: a list where values are
added and taken off at the same end, the **top**, like a pile of plates.
The last value pushed is the first one popped. The operations:

- **push** puts a value on top,
- **pop** takes the top value off and hands it back,
- **peek** looks at the top value and leaves it there,
- **count** says how many values there are.

Here is the answer to the questions above, as a header,
`exercises/35/01-stack/stack.h`:

```c
// Chapter 35 example: the interface of the stack module. A stack hands
// values back in reverse order: the last value pushed is the first one
// popped. Callers see only what is in this file; struct stack is
// defined in stack.c.

#ifndef STACK_H
#define STACK_H

#include <stdbool.h>
#include <stddef.h>

struct stack;

// Returns a new, empty stack, or NULL when there is not enough memory.
// The caller must free it with stack_free.
struct stack *stack_new(void);

// Frees the stack and every value in it. Accepts NULL.
void stack_free(struct stack *s);

// Puts value on top of the stack. Returns false, and changes nothing,
// when there is not enough memory.
bool stack_push(struct stack *s, int value);

// Takes the top value off the stack and stores it in *value. Returns
// false, and changes nothing, when the stack is empty.
bool stack_pop(struct stack *s, int *value);

// Stores the top value in *value and leaves it on the stack. Returns
// false, and changes nothing, when the stack is empty.
bool stack_peek(const struct stack *s, int *value);

// Returns the number of values on the stack.
size_t stack_count(const struct stack *s);

#endif
```

Read it as a user of the module would. Without looking at any other
file, you can tell how to make a stack, how to free it, what each call
does, and what happens when the stack is empty or memory runs out.
The rest of this chapter goes through it line by line.

## Opaque types

One line in the header is new:

```c
struct stack;
```

This is a **declaration** of a struct type without its members, the
way a prototype is a declaration of a function without its body. It
says "there is a type called `struct stack`" and nothing more. Until
the members are known, the type is called **incomplete**. The members
are in `stack.c`:

```c
struct stack {
    int *values;        // owned by the stack; NULL until the first push
    size_t count;
    size_t capacity;
};
```

Only `stack.c` contains this definition, so only `stack.c` knows what a
stack is made of. Every other file knows only the name. A struct used
like this is called an **opaque type**: other files can hold a
pointer to it and pass that pointer to the functions, but they cannot
look inside.

A pointer to an incomplete type is allowed, because every struct
pointer has the same size; the compiler does not need the members to
store an address. Everything else needs the members, and GCC refuses.
Add this line to `main` in `exercises/35/01-stack/main.c`, right after
the `NULL` check:

```c
    printf("%zu\n", numbers->count);
```

and compile:

    exercises/35/01-stack/main.c: In function 'main':
    exercises/35/01-stack/main.c:20:28: error: invalid use of undefined type 'struct stack'
       20 |     printf("%zu\n", numbers->count);
          |                            ^~

"Undefined type" means the type has no members in this file. `main.c`
cannot read `count`, so it cannot change it either. A variable of the
type itself fails too, because the compiler does not know how many
bytes it needs. With `struct stack local;` at the start of `main`:

    exercises/35/01-stack/main.c: In function 'main':
    exercises/35/01-stack/main.c:15:18: error: storage size of 'local' isn't known
       15 |     struct stack local;
          |                  ^~~~~

and `sizeof(struct stack)` gives `invalid application of 'sizeof' to
incomplete type 'struct stack'`. So a caller cannot make a stack by
itself at all. It has to ask the module, with `stack_new`, and use the
pointer it gets back.

What does this buy? The rules of the stack are kept in one place.
`count` is always the number of values, `capacity` the size of the
block, and `count` never goes above `capacity`. Only the functions in
`stack.c` change them, so if a rule is broken, the bug is in
`stack.c`, a file of 80 lines, and not anywhere in the program. And
`stack.c` can change how it stores the values, say to the linked list
of Chapter 34, without one change in `main.c`.

The price is small but real: every stack is on the heap, every access
is a function call, and the caller cannot copy a stack with `=`.

You have used an opaque type already. Chapter 33 showed that `FILE`
from `<stdio.h>` is a typedef for a struct; programs only ever use a
`FILE *`. Chapter 36 opens files with `fopen`, which returns a
`FILE *`, and closes them with `fclose`: a constructor and a
destructor, as below.

::: note
Not every struct should be opaque. A small struct of plain values that
callers fill and read themselves, like `struct date` or `struct point`,
gains nothing from being hidden and is easier to use when it is not.
Hide a struct when it owns memory or has rules that its members must
keep, as the stack does. The Inventory project after this chapter does
both: the inventory is opaque, and the items in it are a visible struct
that callers can read.
:::

## Constructor and destructor

Since callers cannot make a stack, the module makes it for them. A
function that makes and sets up a value is called a **constructor**,
and the function that frees it the **destructor**. They come in pairs,
named with the module prefix and `_new` and `_free`, as in Chapter 32:

```c
struct stack *stack_new(void) {
    struct stack *s = malloc(sizeof *s);
    if (s == NULL) {
        return NULL;
    }
    s->values = NULL;
    s->count = 0;
    s->capacity = 0;
    return s;
}

void stack_free(struct stack *s) {
    if (s == NULL) {
        return;
    }
    free(s->values);
    free(s);
}
```

- **`stack_new` sets every member.** A stack that comes back from it
  is valid and empty. The values block is not made until the first
  push; `NULL` with a capacity of 0 is a valid state.
- **`stack_new` returns `NULL` on failure**, and its comment in the
  header says so, and that the caller must free the result with
  `stack_free`, not with `free`. A plain `free(numbers)` would leak the
  values block, and the caller cannot see that there is one.
- **`stack_free` accepts `NULL`**, like `free`. Cleanup code can then
  free everything it has without checking each pointer first.

## Success, failure and results

`stack_pop` has two things to say: whether there was a value, and
which value it was. A return value can only carry one of them. Chapter
26 had the answer, and the book has used it since: **return `bool` for
success, and hand the result back through a pointer.**

```c
bool stack_pop(struct stack *s, int *value) {
    if (s->count == 0) {
        return false;
    }
    s->count--;
    *value = s->values[s->count];
    return true;
}
```

The caller passes the address of its own variable:

```c
    int value = 0;
    while (stack_pop(numbers, &value)) {
        printf(" %d", value);
    }
```

A special value such as `-1` for "empty" would not work here: a stack
of `int`s can hold `-1`. Any `int` is a valid value, so failure must be
said some other way.

The header promises one more thing: on failure, the function **changes
nothing**. `stack_pop` on an empty stack does not touch `*value`, and
`stack_push` without memory leaves the stack as it was. A caller can
then simply carry on, or report the error, without having to repair
anything. Every function in this book that returns `false` keeps that
promise, and its comment says so.

## `const` in the interface

The parameters of the stack functions are of two kinds:

```c
bool stack_push(struct stack *s, int value);            // changes the stack
size_t stack_count(const struct stack *s);              // only reads it
```

`const struct stack *` is the promise of Chapter 32: this function does
not change the stack. In a header, that promise matters to the
callers. A function that only has a `const struct stack *` can still
call `stack_count` and `stack_peek`, but not `stack_push`.

Leave the `const` out where it belongs, and the problem shows up in the
caller's code, not in the module. Suppose `stack.h` declared
`size_t stack_count(struct stack *s);`, and a program had this helper,
which only reads:

```c
// Prints how many numbers the stack holds. It only reads the stack.
static void print_size(const struct stack *s) {
    printf("%zu numbers\n", stack_count(s));
}
```

GCC then warns in the caller:

    exercises/35/01-stack/main.c: In function 'print_size':
    exercises/35/01-stack/main.c:16:41: warning: passing argument 1 of 'stack_count' discards 'const' qualifier from pointer target type [-Wdiscarded-qualifiers]
       16 |     printf("%zu numbers\n", stack_count(s));
          |                                         ^
    In file included from exercises/35/01-stack/main.c:12:
    exercises/35/01-stack/stack.h:34:34: note: expected 'struct stack *' but argument is of type 'const struct stack *'
       34 | size_t stack_count(struct stack *s);
          |                    ~~~~~~~~~~~~~~^

The caller did everything right, and is told that a read-only stack
might be changed. Its only ways out are to drop its own `const` or to
ignore the warning. So decide for every pointer parameter while writing
the header: if the function only reads, write `const`. The same goes
for text: `const char *` for text the function only reads, as in every
chapter since 28.

## Documenting the header

The header is the only file most users of a module read, so every
function in it gets a short comment above its prototype. Look at
`stack.h` again; each comment answers the questions from the start of
the chapter that apply:

- **What it does**, in one sentence: "Puts value on top of the stack."
- **What it returns**, and what a `false` or a `NULL` means.
- **What happens on failure**: "Returns false, and changes nothing,
  when the stack is empty."
- **Who frees**: "The caller must free it with stack_free."
- **Edge cases a caller might wonder about**: "Accepts NULL."

The comment says *what*, not *how*. "Uses realloc to double the
capacity" belongs in `stack.c`, if anywhere: a caller does not need to
know it, and it stops being true when the implementation changes. The
top of the header says what the module is for, and where the struct is
defined.

## The implementation

This is `exercises/35/01-stack/stack.c`:

```c
// Chapter 35 example: the stack module. struct stack is defined here and
// nowhere else, so only this file can reach its members.

#include <stdbool.h>
#include <stdlib.h>

#include "stack.h"

struct stack {
    int *values;        // owned by the stack; NULL until the first push
    size_t count;
    size_t capacity;
};

struct stack *stack_new(void) {
    struct stack *s = malloc(sizeof *s);
    if (s == NULL) {
        return NULL;
    }
    s->values = NULL;
    s->count = 0;
    s->capacity = 0;
    return s;
}

void stack_free(struct stack *s) {
    if (s == NULL) {
        return;
    }
    free(s->values);
    free(s);
}

// Makes room for at least one more value: 4 at first, then twice as
// many. Returns false, and changes nothing, when there is not enough
// memory.
static bool grow(struct stack *s) {
    size_t new_capacity = 4;
    if (s->capacity > 0) {
        new_capacity = s->capacity * 2;
    }
    int *bigger = realloc(s->values, new_capacity * sizeof *bigger);
    if (bigger == NULL) {
        return false;
    }
    s->values = bigger;
    s->capacity = new_capacity;
    return true;
}

bool stack_push(struct stack *s, int value) {
    if (s->count == s->capacity) {
        if (!grow(s)) {
            return false;
        }
    }
    s->values[s->count] = value;
    s->count++;
    return true;
}

bool stack_pop(struct stack *s, int *value) {
    if (s->count == 0) {
        return false;
    }
    s->count--;
    *value = s->values[s->count];
    return true;
}

bool stack_peek(const struct stack *s, int *value) {
    if (s->count == 0) {
        return false;
    }
    *value = s->values[s->count - 1];
    return true;
}

size_t stack_count(const struct stack *s) {
    return s->count;
}
```

- **It includes its own header**, so that the compiler checks each
  definition against its prototype (Chapter 25).
- **The struct is defined at the top**, before the first function that
  uses its members.
- **`grow` is `static`.** It is a helper that only `stack_push` needs.
  It is not in the header, and `static` keeps it out of the linker's
  view, so another module can have its own `grow` (Chapter 25). It
  works like `list_append` in Chapter 32: start with 4, double, and
  `realloc` into `bigger` so that the old block is not lost on failure.
- **Every public name starts with `stack_`.** A program that uses five
  modules has five sets of functions, and the prefix tells the reader
  of `main.c` which module each call belongs to. Private helpers have
  short names, because they are only seen inside the file.
- **The functions trust the pointer.** `stack_push(NULL, 1)` would
  crash. The header does not say that `NULL` is accepted, except for
  `stack_free`, so passing it is the caller's mistake. Checking every
  pointer in every function is possible, but then each function needs
  a way to report it, and the code doubles. Chapter 38 comes back to
  which errors a function should check.

## Using the module

`exercises/35/01-stack/main.c` reads whole numbers and prints them in
reverse, which is what a stack does naturally:

```c
// Chapter 35 example: a program that uses the stack module. It reads
// whole numbers until the end of input and prints them in reverse
// order. main.c knows only stack.h: it holds a pointer to a stack and
// calls the functions, and never reaches inside.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o stack exercises/35/01-stack/main.c exercises/35/01-stack/stack.c
// Run:     ./stack
// End the input with Ctrl+D on a new line.

#include <stdio.h>
#include <string.h>

#include "stack.h"

int main(void) {
    struct stack *numbers = stack_new();
    if (numbers == NULL) {
        puts("Not enough memory.");
        return 1;
    }

    char line[50] = "";
    while (fgets(line, sizeof line, stdin) != NULL) {
        int n = 0;
        if (sscanf(line, "%d", &n) != 1) {
            line[strcspn(line, "\n")] = '\0';
            printf("Skipping '%s'.\n", line);
            continue;
        }
        if (!stack_push(numbers, n)) {
            puts("Not enough memory.");
            stack_free(numbers);
            return 1;
        }
    }

    int top = 0;
    if (stack_peek(numbers, &top)) {
        printf("%zu numbers, the last one was %d.\n", stack_count(numbers), top);
    }

    printf("In reverse:");
    int value = 0;
    while (stack_pop(numbers, &value)) {
        printf(" %d", value);
    }
    printf("\n");

    stack_free(numbers);
    return 0;
}
```

Compile both `.c` files, as in Chapter 25:

```bash
gcc -std=c17 -Wall -Wextra -pedantic -o stack exercises/35/01-stack/main.c exercises/35/01-stack/stack.c
printf '3\n1\n4\nfive\n1\n5\n' | ./stack
```

Output:

    Skipping 'five'.
    5 numbers, the last one was 5.
    In reverse: 5 1 4 1 3

`main.c` has a pointer, `numbers`, and calls five functions. It does
not know whether the values are in an array or a list, and it has no
way to make `count` disagree with the values.

::: try-this
Add `void stack_clear(struct stack *s)` to the module: it removes every
value and keeps the memory for later. Write the comment and the
prototype in `stack.h` first, then the function in `stack.c`. Call it
in `main.c` after printing the numbers, and print `stack_count` again.
Which members does it change, and which does it leave alone?
:::

## Testing the module

A module can be tested on its own, without the program it was written
for: a second program with its own `main` calls the functions and
checks the results. This **test program** is compiled with the
module's `.c` file in place of `main.c`. For the checks it uses
`assert`, from `<assert.h>`:

```c
assert(stack_count(s) == 3);
```

`assert` takes a condition. If it is true, nothing happens. If it is
false, the program prints the file, the line, the function and the
condition, and stops at once. This is
`exercises/35/01-stack/test_stack.c`:

```c
// Chapter 35 example: tests for the stack module. Each test uses the
// stack only through stack.h, and assert stops the program at the first
// check that fails. Build it with stack.c instead of main.c.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-stack exercises/35/01-stack/test_stack.c exercises/35/01-stack/stack.c
// Run:     ./test-stack

#include <assert.h>
#include <stdio.h>

#include "stack.h"

static void test_new_stack_is_empty(void) {
    struct stack *s = stack_new();
    assert(s != NULL);
    assert(stack_count(s) == 0);

    int value = 99;
    assert(!stack_pop(s, &value));
    assert(!stack_peek(s, &value));
    assert(value == 99);            // a failed pop leaves value alone
    stack_free(s);
}

static void test_last_in_first_out(void) {
    struct stack *s = stack_new();
    assert(s != NULL);
    assert(stack_push(s, 10));
    assert(stack_push(s, 20));
    assert(stack_push(s, 30));
    assert(stack_count(s) == 3);

    int value = 0;
    assert(stack_peek(s, &value));
    assert(value == 30);
    assert(stack_count(s) == 3);    // peek does not take it off

    assert(stack_pop(s, &value));
    assert(value == 30);
    assert(stack_pop(s, &value));
    assert(value == 20);
    assert(stack_pop(s, &value));
    assert(value == 10);
    assert(!stack_pop(s, &value));
    assert(stack_count(s) == 0);
    stack_free(s);
}

static void test_many_values(void) {
    struct stack *s = stack_new();
    assert(s != NULL);
    for (int i = 0; i < 1000; i++) {
        assert(stack_push(s, i));
    }
    assert(stack_count(s) == 1000);

    int value = 0;
    for (int i = 999; i >= 0; i--) {
        assert(stack_pop(s, &value));
        assert(value == i);
    }
    assert(stack_count(s) == 0);
    stack_free(s);
}

static void test_free_null(void) {
    stack_free(NULL);
}

int main(void) {
    test_new_stack_is_empty();
    test_last_in_first_out();
    test_many_values();
    test_free_null();
    puts("All stack tests passed.");
    return 0;
}
```

- **One function per behaviour**, named after what it checks. When a
  test fails, its name says what broke.
- **Each test makes its own stack** and frees it, so the tests do not
  depend on each other.
- **The edge cases have their own tests**: an empty stack, popping one
  value too many, a failed pop that must leave `value` alone, enough
  values to make `grow` run several times, and `stack_free(NULL)`.
- **The test uses only the header.** It tests what the module
  promises, not how it is built, so it stays valid when `stack.c`
  changes.

Compile it with `-g -fsanitize=address` (Chapter 30), so that every
test run is also a memory check:

```bash
gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-stack exercises/35/01-stack/test_stack.c exercises/35/01-stack/stack.c
./test-stack
```

Output:

    All stack tests passed.

No assert failed, and AddressSanitizer found no bad access and no
leak. To see a failing test, break `stack_pop` in `stack.c`: replace
its two middle lines with `*value = s->values[s->count - 1];`, so that
it reads the top value but never takes it off. Compile and run the
tests again:

```bash
./test-stack
```

Output:

    test-stack: exercises/35/01-stack/test_stack.c:40: test_last_in_first_out: Assertion `value == 20' failed.
    Aborted

The first pop gave 30, correctly. The second gave 30 again, and the
check on line 40 stopped the program. `Aborted` comes from the shell:
a failed `assert` ends the program with a signal, so the exit status is
not 0, and some shells add `(core dumped)`. Put the two lines back.

::: warn
`assert` can be switched off: compiled with `-DNDEBUG`, every `assert`
in the program disappears, condition and all. Many projects do that for
the finished program. So never put work that the program needs inside
an `assert` in program code. `assert(stack_push(s, 10));` is fine in a
test program, which is never built that way; in `main.c`, write
`if (!stack_push(s, 10))` and handle the failure.
:::

`assert` is the smallest possible test tool. Chapter 39 covers testing
properly: a test that reports every failure instead of stopping at the
first, testing the error paths, and what to test at all. For now, a
test program per module with one function per behaviour, run under
AddressSanitizer after every change, already catches most mistakes.

::: try-this
Write a test for the `stack_clear` function from the previous Try
this: push three values, clear, check that the count is 0 and that a
pop fails, then push again and pop. Run it under AddressSanitizer.
:::

## A second module: a text buffer

Text that grows piece by piece, such as a line built from many parts,
needs the same care every time: a block on the heap, a length, a
capacity, `realloc`, and a `'\0'` at the end. That is a good candidate
for a module. This is `exercises/35/02-textbuf/textbuf.h`:

```c
// Chapter 35 example: the interface of the textbuf module, a piece of
// text that grows as you append to it. struct textbuf is defined in
// textbuf.c.

#ifndef TEXTBUF_H
#define TEXTBUF_H

#include <stdbool.h>
#include <stddef.h>

struct textbuf;

// Returns a new, empty text buffer, or NULL when there is not enough
// memory. The caller must free it with textbuf_free.
struct textbuf *textbuf_new(void);

// Frees the buffer and its text. Accepts NULL.
void textbuf_free(struct textbuf *b);

// Adds a copy of text at the end. Returns false, and changes nothing,
// when there is not enough memory.
bool textbuf_append(struct textbuf *b, const char *text);

// Adds one character at the end. Returns false, and changes nothing,
// when there is not enough memory.
bool textbuf_append_char(struct textbuf *b, char c);

// Returns the text so far, "" when it is empty; never NULL. The text
// belongs to the buffer: do not free it, and do not use the pointer
// after the next call that changes or frees the buffer.
const char *textbuf_text(const struct textbuf *b);

// Returns the length of the text, without the '\0'.
size_t textbuf_length(const struct textbuf *b);

// Makes the text empty again. Keeps the memory for the next appends.
void textbuf_clear(struct textbuf *b);

#endif
```

The interface decisions:

- **`textbuf_text` returns a pointer into the buffer, not a copy.** A
  copy would be safer, but the caller would have to free every one, and
  most callers only want to print the text. So the comment states the
  rules instead: the text belongs to the buffer, and the pointer is
  only good until the next change. An append may `realloc` the block
  and move it, which leaves an old pointer dangling, the same problem as
  pointers into a growable array in Chapter 30.
- **The text is never `NULL`.** An empty buffer gives `""`, so a caller
  can always pass the result to `printf` or `strlen`. That is why
  `textbuf_new` makes a small block at once.
- **Two append functions**, one for a string and one for a single
  character. Both return `false` without changing anything when memory
  runs out.
- **`textbuf_clear` keeps the memory.** A buffer that is reused for
  each line does not have to grow again every time.

The implementation, `exercises/35/02-textbuf/textbuf.c`:

```c
// Chapter 35 example: the textbuf module. The text is kept in a heap
// block that always ends with '\0', so textbuf_text can hand it out as
// a string at any time.

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "textbuf.h"

struct textbuf {
    char *text;         // owned by the buffer; always ends with '\0'
    size_t length;      // characters before the '\0'
    size_t capacity;    // size of the block, '\0' included
};

struct textbuf *textbuf_new(void) {
    struct textbuf *b = malloc(sizeof *b);
    if (b == NULL) {
        return NULL;
    }
    b->capacity = 16;
    b->text = malloc(b->capacity);
    if (b->text == NULL) {
        free(b);
        return NULL;
    }
    b->text[0] = '\0';
    b->length = 0;
    return b;
}

void textbuf_free(struct textbuf *b) {
    if (b == NULL) {
        return;
    }
    free(b->text);
    free(b);
}

// Makes sure the block has room for extra more characters and the
// '\0', doubling the capacity until it fits. Returns false, and changes
// nothing, when there is not enough memory.
static bool make_room(struct textbuf *b, size_t extra) {
    size_t needed = b->length + extra + 1;
    if (needed <= b->capacity) {
        return true;
    }
    size_t new_capacity = b->capacity;
    while (new_capacity < needed) {
        new_capacity *= 2;
    }
    char *bigger = realloc(b->text, new_capacity);
    if (bigger == NULL) {
        return false;
    }
    b->text = bigger;
    b->capacity = new_capacity;
    return true;
}

bool textbuf_append(struct textbuf *b, const char *text) {
    size_t extra = strlen(text);
    if (!make_room(b, extra)) {
        return false;
    }
    memcpy(b->text + b->length, text, extra + 1);
    b->length += extra;
    return true;
}

bool textbuf_append_char(struct textbuf *b, char c) {
    if (!make_room(b, 1)) {
        return false;
    }
    b->text[b->length] = c;
    b->length++;
    b->text[b->length] = '\0';
    return true;
}

const char *textbuf_text(const struct textbuf *b) {
    return b->text;
}

size_t textbuf_length(const struct textbuf *b) {
    return b->length;
}

void textbuf_clear(struct textbuf *b) {
    b->length = 0;
    b->text[0] = '\0';
}
```

- **`textbuf_new` makes two blocks**, and if the second `malloc`
  fails, it frees the first before returning `NULL`. A constructor
  must not leak on failure.
- **`make_room`** is the one place where the buffer grows. It doubles
  the capacity until the text, the new characters and the `'\0'` fit,
  so one long append grows the block once, not once per doubling.
- **`memcpy` copies `extra + 1` bytes**: the new text and its `'\0'`.
  The text ends with `'\0'` after every function, which is the rule
  that lets `textbuf_text` hand it out as it is.

`exercises/35/02-textbuf/main.c` joins the lines it reads with `, `
and underlines the result:

```c
// Chapter 35 example: a program that uses the textbuf module. It reads
// lines until the end of input and joins the non-empty ones into one
// line with ", " between them, then underlines it with '=' characters.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o textbuf exercises/35/02-textbuf/main.c exercises/35/02-textbuf/textbuf.c
// Run:     ./textbuf
// End the input with Ctrl+D on a new line.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "textbuf.h"

int main(void) {
    struct textbuf *joined = textbuf_new();
    struct textbuf *line_of_marks = textbuf_new();
    if (joined == NULL || line_of_marks == NULL) {
        puts("Not enough memory.");
        textbuf_free(joined);
        textbuf_free(line_of_marks);
        return 1;
    }

    bool ok = true;
    int parts = 0;
    char line[50] = "";
    while (ok && fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        if (line[0] == '\0') {
            continue;
        }
        if (parts > 0) {
            ok = textbuf_append(joined, ", ");
        }
        if (ok) {
            ok = textbuf_append(joined, line);
        }
        parts++;
    }

    for (size_t i = 0; ok && i < textbuf_length(joined); i++) {
        ok = textbuf_append_char(line_of_marks, '=');
    }

    if (!ok) {
        puts("Not enough memory.");
    } else {
        printf("%d parts, %zu characters:\n", parts, textbuf_length(joined));
        printf("%s\n%s\n", textbuf_text(joined), textbuf_text(line_of_marks));
    }

    textbuf_free(joined);
    textbuf_free(line_of_marks);
    if (!ok) {
        return 1;
    }
    return 0;
}
```

```bash
gcc -std=c17 -Wall -Wextra -pedantic -o textbuf exercises/35/02-textbuf/main.c exercises/35/02-textbuf/textbuf.c
printf 'nasi goreng\nmie ayam\n\nsoto\ngado-gado\nes teh manis\n' | ./textbuf
```

Output:

    5 parts, 52 characters:
    nasi goreng, mie ayam, soto, gado-gado, es teh manis
    ====================================================

The joined text is longer than the 16 bytes that `textbuf_new` starts
with, so the buffer grew twice; `main.c` cannot tell. Every memory
failure is handled, and the two buffers are freed on every path.
Without the module, `main` would contain two `realloc` loops and two
sets of length and capacity variables.

::: try-this
Write `test_textbuf.c` in `exercises/35/02-textbuf/` in the style of
`test_stack.c`. Test a new buffer (length 0, text `""`), appending
strings and characters, an append that is longer than the capacity,
and `textbuf_clear` followed by an append. Compile it with
`textbuf.c` and `-g -fsanitize=address`.
:::

## Checklist for designing a module

- Write the header first: the type, the functions, and a comment on
  each that says what it does, what it returns, what happens on
  failure and who frees.
- Make the struct opaque when it owns memory or has rules to keep:
  `struct name;` in the header, the members in the `.c` file. Keep
  small plain structs visible.
- A constructor `name_new` that returns `NULL` on failure, and a
  destructor `name_free` that accepts `NULL`.
- Functions that can fail return `bool`, hand results back through
  pointers, and change nothing on failure.
- `const` on every pointer parameter the function only reads.
- Every public name starts with the module name; every helper is
  `static`.
- A test program that uses only the header, one function per
  behaviour, run under AddressSanitizer.

## Homework

Homework folders are in `exercises/35/homework/`. Each problem is a
folder with several files; the file to change says so in its first
lines, and the `// Compile:` line lists every `.c` file to give GCC.
Problems 1 to 3 compile and run as they are; the Challenge does not
build until you write its two files. Test every solution with
`-g -fsanitize=address`.

::: homework
### Problem 1 — Brackets

Folder: `exercises/35/homework/01-brackets/`. `stack.h` and `stack.c`
are the stack module of this chapter. In `main.c`, use it to check
whether the brackets `( ) [ ] { }` in each input line are balanced:
push every opening bracket, and pop and compare at every closing one.

```bash
printf '(a[1] + b) * c\n{[}]\nf(x))\nif (a[i] {\n' | ./brackets
```

Output:

    (a[1] + b) * c: balanced
    {[}]: '}' at column 3 does not match '['
    f(x)): ')' at column 5 has no opening bracket
    if (a[i] {: '{' is not closed

### Problem 2 — Hide the struct

Folder: `exercises/35/homework/02-hide-account/`. `main.c` reaches into
`struct account` and changes the balance itself. Make the struct
opaque: move it into `account.c`, add `account_owner`,
`account_balance`, `account_deposit` and `account_withdraw` to the
module, and change `main.c` to use only functions. The output must stay
the same:

    Ana deposits 500000: balance 500000
    Budi deposits 120000: balance 120000
    Ana withdraws 200000: balance 300000
    Budi cannot withdraw 150000 (balance 120000).
    Budi cannot deposit -5000.
    Total: 420000

### Problem 3 — Test the queue

Folder: `exercises/35/homework/03-queue-test/`. The queue module has
two bugs, and the two tests in `test_queue.c` pass anyway. Write the
three tests listed in the file, run them under AddressSanitizer, and
fix each bug they find in `queue.c`, until the program prints:

    All queue tests passed.

### Challenge — Tally

Folder: `exercises/35/homework/04-tally/`. `main.c` and `test_tally.c`
are finished; they use a module that counts how often each different
text was added. Work out its interface from them, write `tally.h` with
a comment on every function, and write `tally.c` with an opaque
`struct tally` that keeps a copy of every key. Then:

```bash
printf 'Ana\nBudi\nAna\nKeiko\n\nBudi\nAna\n' | ./votes
```

Output:

    Ana      3
    Budi     2
    Keiko    1
    6 votes for 3 names

and `test_tally.c` prints `All tally tests passed.` with no report.
:::

Stuck or finished? Open the
[homework solutions page](35-designing-a-module-solutions.html).
