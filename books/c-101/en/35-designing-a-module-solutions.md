# 35. Designing a small module — Homework solutions

The solution folders are in `exercises/35/homework/solutions/`. Every
run below was made with `-g -fsanitize=address` and ended without a
report unless one is shown; addresses and process IDs differ in every
run.

## Problem 1 — Brackets

**Problem.** Check the brackets of each line with the stack module,
using only its header.

**How to think about it.** A closing bracket must match the most
recent opening bracket that is still open. "Most recent" is exactly
what the top of a stack is. So:

1. An opening bracket: push it. A `char` fits in an `int`.
2. A closing bracket: pop. If the pop fails, nothing was open: report
   "has no opening bracket". If the popped value is not the opener that
   belongs to this closer, report "does not match".
3. At the end of the line, a value left on the stack was never closed.
   `stack_peek` gives the top, which is the last one opened.

Any other character is skipped. Each line gets a new stack, which is
freed before every `return`; one early `return` without `stack_free` is
a leak that AddressSanitizer reports at the end of the run.

The column is the index plus 1. The index is a `size_t`, so it is
printed with `%zu`.

**Worked solution.** `stack.h` and `stack.c` are unchanged.

```c
// Homework 35, problem 1 -- solution.
//
// Every opening bracket is pushed. A closing bracket must match the most
// recent opening bracket that is still open, which is the top of the
// stack: pop it and compare. An empty stack at a closing bracket means
// there was no opening one; a stack that is not empty at the end of the
// line means a bracket was never closed, and the top is the last one
// opened. main.c uses only the functions in stack.h.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o brackets exercises/35/homework/solutions/01-brackets/main.c exercises/35/homework/solutions/01-brackets/stack.c
// Run:     ./brackets
// End the input with Ctrl+D on a new line.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "stack.h"

// Returns the opening bracket that belongs to closer, or '\0' when
// closer is not a closing bracket.
static char opener_for(char closer) {
    switch (closer) {
    case ')':
        return '(';
    case ']':
        return '[';
    case '}':
        return '{';
    default:
        break;
    }
    return '\0';
}

// Checks the brackets of line and prints the result. Returns false only
// when there is not enough memory.
static bool check_line(const char *line) {
    struct stack *open = stack_new();
    if (open == NULL) {
        return false;
    }

    for (size_t i = 0; line[i] != '\0'; i++) {
        char c = line[i];
        if (c == '(' || c == '[' || c == '{') {
            if (!stack_push(open, c)) {
                stack_free(open);
                return false;
            }
        } else if (opener_for(c) != '\0') {
            int top = 0;
            if (!stack_pop(open, &top)) {
                printf("%s: '%c' at column %zu has no opening bracket\n", line, c, i + 1);
                stack_free(open);
                return true;
            }
            if (top != opener_for(c)) {
                printf("%s: '%c' at column %zu does not match '%c'\n", line, c, i + 1, top);
                stack_free(open);
                return true;
            }
        }
    }

    int last = 0;
    if (stack_peek(open, &last)) {
        printf("%s: '%c' is not closed\n", line, last);
    } else {
        printf("%s: balanced\n", line);
    }
    stack_free(open);
    return true;
}

int main(void) {
    char line[50] = "";

    while (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        if (!check_line(line)) {
            puts("Not enough memory.");
            return 1;
        }
    }
    return 0;
}
```

```bash
printf '(a[1] + b) * c\n{[}]\nf(x))\nif (a[i] {\n' | ./brackets
```

Output:

    (a[1] + b) * c: balanced
    {[}]: '}' at column 3 does not match '['
    f(x)): ')' at column 5 has no opening bracket
    if (a[i] {: '{' is not closed

`check_line` returns `bool` for one reason only: running out of memory.
A line with unbalanced brackets is not a failure of the function; it
is a result, and it is printed.

**Common mistakes.**

- Counting brackets instead of using a stack. `{[}]` has one of each
  pair, and a count says it is fine. Only the order shows the problem.
- Forgetting `stack_free` on the early returns. The output is right,
  and LeakSanitizer reports one leak per bad line.
- Reaching into the stack (`open->count`). It does not compile: the
  struct is opaque. `stack_count` and `stack_peek` are the way.

## Problem 2 — Hide the struct

**Problem.** Turn a module whose struct is public into one whose struct
is opaque, without changing the output.

**How to think about it.** Do it in the order the problem gives, and
let the compiler find the work. Once `account.h` has only
`struct account;`, every line in `main.c` that touches a member is an
error:

    exercises/35/homework/02-hide-account/main.c: In function 'main':
    exercises/35/homework/02-hide-account/main.c:45:8: error: invalid use of undefined type 'struct account'
       45 |     ana->balance += 500000;
          |        ^~
    exercises/35/homework/02-hide-account/main.c:46:53: error: invalid use of undefined type 'struct account'
       46 |     printf("%s deposits 500000: balance %lld\n", ana->owner, ana->balance);
          |                                                     ^~

24 errors in all: the list of places to change. Each kind of access
becomes a function:

| `main.c` did | Function |
|---|---|
| read `a->owner` | `account_owner(a)` |
| read `a->balance` | `account_balance(a)` |
| `a->balance += amount` after checking `amount > 0` | `account_deposit(a, amount)` |
| `a->balance -= amount` after checking the balance | `account_withdraw(a, amount)` |

The checks move with the changes. Before, `main.c` checked
`ana->balance >= 200000`, and any other program would have had to
remember the same check. Now `account_withdraw` refuses, and no caller
can make a balance negative. That is the point of the exercise.

The readers take `const struct account *`; the two changers return
`bool` and change nothing on failure. `account_owner` returns
`const char *` into the account, and its comment says that the text
belongs to the account.

With the functions, `main.c` repeated the same `if` and `printf` pairs.
Two small `static` helpers, `deposit` and `withdraw`, print the result
of one call each.

**Worked solution.** `account.h`:

```c
// Homework 35, problem 2 -- solution: the header. struct account is only
// declared here, so other files can hold a pointer to an account but
// cannot reach its members. Every change goes through a function, and
// the rule "never below 0" is kept in one place.

#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <stdbool.h>

struct account;

// Returns a new account with a copy of owner and a balance of 0, or
// NULL when there is not enough memory. The caller must free it with
// account_free.
struct account *account_new(const char *owner);

// Frees the account and its owner's name. Accepts NULL.
void account_free(struct account *a);

// Returns the owner's name. It belongs to the account: do not free it,
// and do not use it after account_free.
const char *account_owner(const struct account *a);

// Returns the balance in rupiah.
long long account_balance(const struct account *a);

// Adds amount to the balance. Returns false, and changes nothing, when
// amount is not above 0.
bool account_deposit(struct account *a, long long amount);

// Takes amount from the balance. Returns false, and changes nothing,
// when amount is not above 0 or is more than the balance.
bool account_withdraw(struct account *a, long long amount);

#endif
```

`account.c`:

```c
// Homework 35, problem 2 -- solution: the account module, now with the
// struct definition and the four new functions.

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "account.h"

struct account {
    char *owner;            // owned by the account
    long long balance;      // in rupiah, never below 0
};

// Returns a new copy of text, or NULL. The caller must free it.
static char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;
    char *copy = malloc(size);
    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
}

struct account *account_new(const char *owner) {
    struct account *a = malloc(sizeof *a);
    if (a == NULL) {
        return NULL;
    }
    a->owner = copy_string(owner);
    if (a->owner == NULL) {
        free(a);
        return NULL;
    }
    a->balance = 0;
    return a;
}

void account_free(struct account *a) {
    if (a == NULL) {
        return;
    }
    free(a->owner);
    free(a);
}

const char *account_owner(const struct account *a) {
    return a->owner;
}

long long account_balance(const struct account *a) {
    return a->balance;
}

bool account_deposit(struct account *a, long long amount) {
    if (amount <= 0) {
        return false;
    }
    a->balance += amount;
    return true;
}

bool account_withdraw(struct account *a, long long amount) {
    if (amount <= 0 || amount > a->balance) {
        return false;
    }
    a->balance -= amount;
    return true;
}
```

`main.c`:

```c
// Homework 35, problem 2 -- solution: main.c uses only the functions in
// account.h. The checks moved into account_deposit and account_withdraw,
// so main.c only decides what to print.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o account exercises/35/homework/solutions/02-hide-account/main.c exercises/35/homework/solutions/02-hide-account/account.c
// Run:     ./account

#include <stdio.h>

#include "account.h"

// Deposits amount and prints the result.
static void deposit(struct account *a, long long amount) {
    if (account_deposit(a, amount)) {
        printf("%s deposits %lld: balance %lld\n",
               account_owner(a), amount, account_balance(a));
    } else {
        printf("%s cannot deposit %lld.\n", account_owner(a), amount);
    }
}

// Withdraws amount and prints the result.
static void withdraw(struct account *a, long long amount) {
    if (account_withdraw(a, amount)) {
        printf("%s withdraws %lld: balance %lld\n",
               account_owner(a), amount, account_balance(a));
    } else {
        printf("%s cannot withdraw %lld (balance %lld).\n",
               account_owner(a), amount, account_balance(a));
    }
}

int main(void) {
    struct account *ana = account_new("Ana");
    struct account *budi = account_new("Budi");
    if (ana == NULL || budi == NULL) {
        puts("Not enough memory.");
        account_free(ana);
        account_free(budi);
        return 1;
    }

    deposit(ana, 500000);
    deposit(budi, 120000);
    withdraw(ana, 200000);
    withdraw(budi, 150000);
    deposit(budi, -5000);

    printf("Total: %lld\n", account_balance(ana) + account_balance(budi));

    account_free(ana);
    account_free(budi);
    return 0;
}
```

The output is the same as before the change.

**Common mistakes.**

- Leaving the struct in the header and adding the functions. It works,
  but `main.c` can still write `ana->balance = -1;`. The struct must
  move.
- Forgetting `#include <stdbool.h>` in `account.h`. The header uses
  `bool`, so it includes what it needs (Chapter 25).
- Writing `account_withdraw` so that it changes the balance and then
  checks it. If the check fails, the balance must be as it was.
- `account_balance(struct account *a)` without `const`. It compiles
  here, but a caller with a `const struct account *` could not call it.

## Problem 3 — Test the queue

**Problem.** Write the missing tests for a queue module, and fix the
bugs they find.

**How to think about it.** The two given tests check the obvious path:
push three, pop three, and the count after the pushes. Bugs hide where
nobody looked, and the three tests to write each look at one such
place:

- the count after pops, not only after pushes;
- a pop from an empty queue, including one that had values before;
- using the queue again after it was emptied.

Write them in the style of Chapter 35: one function each, a new queue
in each, the queue freed at the end.

**Running them.** The runs below are the solution's tests on the
starter `queue.c`. The first new test fails at once:

    test-queue: exercises/35/homework/solutions/03-queue-test/test_queue.c:50: test_count_after_pop: Assertion `queue_count(q) == 2' failed.
    Aborted

`queue_count` after one pop is still 3. In `queue_pop`, nothing takes
1 off the count: `q->count--;` is missing. Add it after the `free`.
(Line 50 is in the solution file; in yours, the number depends on
where you wrote the test.)

`test_pop_empty` passes: `queue_pop` checks `q->head == NULL`, which is
right. Keep the test anyway; it guards the case against later changes.

`test_reuse_after_empty` stops with a report that starts:

    ==292411==ERROR: AddressSanitizer: heap-use-after-free on address 0x6fe0235e0118 at pc 0x646f6d67f6a9 bp 0x7ffde4ceae50 sp 0x7ffde4ceae40
    WRITE of size 8 at 0x6fe0235e0118 thread T0
        #0 0x646f6d67f6a8 in queue_push exercises/35/homework/solutions/03-queue-test/queue.c:55
        #1 0x646f6d67f11b in test_reuse_after_empty exercises/35/homework/solutions/03-queue-test/test_queue.c:83

    ...
    freed by thread T0 here:
        #0 0x73c02472a3ff in free ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:51
        #1 0x646f6d67f84b in queue_pop exercises/35/homework/solutions/03-queue-test/queue.c:69

A write of 8 bytes, a pointer, in `queue_push` at
`q->tail->next = n;`, into a node that `queue_pop` freed. When the last
node is popped, `head` becomes `NULL` but `tail` still points to the
freed node, so the next push writes into it. This is the bug from the
queue Challenge of Chapter 34. The fix: when `head` becomes `NULL`, set
`tail` to `NULL` too.

Neither bug shows up in a program that fills a queue once and empties
it once, which is what the given tests did. Both were found by tests of
edge cases, the second only with AddressSanitizer: without it, the
write into freed memory may well give the right values.

**Worked solution.** `queue.h` is unchanged. `queue_pop` in `queue.c`:

```c
bool queue_pop(struct queue *q, int *value) {
    if (q->head == NULL) {
        return false;
    }
    struct node *first = q->head;
    *value = first->value;
    q->head = first->next;
    if (q->head == NULL) {
        q->tail = NULL;     // the queue is empty again
    }
    free(first);
    q->count--;
    return true;
}
```

The tests:

```c
// Homework 35, problem 3 -- solution: the tests.
//
// test_count_after_pop found the missing q->count-- in queue_pop with an
// assert. test_reuse_after_empty found the tail that still pointed to a
// freed node: AddressSanitizer reported a heap-use-after-free in
// queue_push. test_pop_empty passed at once; it stays, because it
// guards an edge case that a later change could break.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o test-queue exercises/35/homework/solutions/03-queue-test/test_queue.c exercises/35/homework/solutions/03-queue-test/queue.c
// Run:     ./test-queue

#include <assert.h>
#include <stdio.h>

#include "queue.h"

static void test_new_queue_is_empty(void) {
    struct queue *q = queue_new();
    assert(q != NULL);
    assert(queue_count(q) == 0);
    queue_free(q);
}

static void test_first_in_first_out(void) {
    struct queue *q = queue_new();
    assert(q != NULL);
    assert(queue_push(q, 10));
    assert(queue_push(q, 20));
    assert(queue_push(q, 30));
    assert(queue_count(q) == 3);

    int value = 0;
    assert(queue_pop(q, &value));
    assert(value == 10);
    assert(queue_pop(q, &value));
    assert(value == 20);
    assert(queue_pop(q, &value));
    assert(value == 30);
    queue_free(q);
}

static void test_count_after_pop(void) {
    struct queue *q = queue_new();
    assert(q != NULL);
    assert(queue_push(q, 1));
    assert(queue_push(q, 2));
    assert(queue_push(q, 3));

    int value = 0;
    assert(queue_pop(q, &value));
    assert(queue_count(q) == 2);
    assert(queue_pop(q, &value));
    assert(queue_pop(q, &value));
    assert(queue_count(q) == 0);
    queue_free(q);
}

static void test_pop_empty(void) {
    struct queue *q = queue_new();
    assert(q != NULL);

    int value = 99;
    assert(!queue_pop(q, &value));
    assert(value == 99);

    assert(queue_push(q, 5));
    assert(queue_pop(q, &value));
    assert(value == 5);
    assert(!queue_pop(q, &value));
    assert(value == 5);
    queue_free(q);
}

static void test_reuse_after_empty(void) {
    struct queue *q = queue_new();
    assert(q != NULL);
    assert(queue_push(q, 1));
    assert(queue_push(q, 2));

    int value = 0;
    assert(queue_pop(q, &value));
    assert(queue_pop(q, &value));

    assert(queue_push(q, 7));
    assert(queue_push(q, 8));
    assert(queue_pop(q, &value));
    assert(value == 7);
    assert(queue_pop(q, &value));
    assert(value == 8);
    assert(queue_count(q) == 0);
    queue_free(q);
}

int main(void) {
    test_new_queue_is_empty();
    test_first_in_first_out();
    test_count_after_pop();
    test_pop_empty();
    test_reuse_after_empty();
    puts("All queue tests passed.");
    return 0;
}
```

```bash
./test-queue
```

Output:

    All queue tests passed.

**Common mistakes.**

- Testing a pop from an empty queue only on a new queue. A queue that
  had values and was emptied is a different state: its `head` was
  changed by pops.
- Fixing the count bug and stopping, because the program now prints
  `All queue tests passed.` without the third test. A test suite only
  finds the bugs it looks for.
- Running the tests without `-fsanitize=address`. The use after free
  may pass unnoticed.

## Challenge — Tally

**Problem.** Work out an interface from the code that uses it, write
the header, then implement it.

**How to think about it.** Collect every use in `main.c` and
`test_tally.c`, and read the types from them:

| Use | What it says |
|---|---|
| `struct tally *votes = tally_new();` and `votes == NULL` | constructor, returns `NULL` on failure |
| `tally_free(votes);`, `tally_free(NULL);` | destructor, accepts `NULL` |
| `if (!tally_add(votes, line))` | returns `bool`; `line` is a `char` array, so the parameter is `const char *` |
| `printf("%zu", tally_get(votes, name))`, `tally_get(t, "Ana") == 0` | returns `size_t`, 0 for an unknown key |
| `i < tally_size(votes)` | `size_t`, the number of different keys |
| `const char *name = tally_key(votes, i);` | returns `const char *`, keys in first-seen order |
| `tally_total(votes)` | `size_t`, all adds |

The readers take `const struct tally *`. `test_keeps_a_copy` changes
the caller's buffer after the add and expects the old key to be
counted, so the tally must store a copy (Chapter 32), and
`tally_free` must free every copy.

For the implementation, a word and its count belong together: a
`struct entry { char *key; size_t count; }`, in a growable array, as
in Chapter 32. Searching from the start keeps the first-seen order for
`tally_key`. `total` could be computed by adding all counts, but a
member that `tally_add` updates is simpler and costs nothing.

`tally_add` has two paths. For a key already there, add 1; nothing can
fail. For a new key, grow first if needed, then copy the key, and only
then change `size`: if the copy fails, the tally is unchanged (a larger
capacity is not a visible change).

**Worked solution.** `tally.h`:

```c
// Homework 35, challenge -- solution: the header of the tally module. A
// tally counts how often each different key (a piece of text) was added.
// struct tally is defined in tally.c.

#ifndef TALLY_H
#define TALLY_H

#include <stdbool.h>
#include <stddef.h>

struct tally;

// Returns a new, empty tally, or NULL when there is not enough memory.
// The caller must free it with tally_free.
struct tally *tally_new(void);

// Frees the tally and its copies of the keys. Accepts NULL.
void tally_free(struct tally *t);

// Counts key once more. A new key is stored as a copy, so the caller may
// change or free its own text afterwards. Returns false, and changes
// nothing, when there is not enough memory.
bool tally_add(struct tally *t, const char *key);

// Returns how often key was added; 0 for a key never added. Keys are
// compared exactly, so "Ana" and "ana" are different keys.
size_t tally_get(const struct tally *t, const char *key);

// Returns the number of different keys.
size_t tally_size(const struct tally *t);

// Returns key number index, counting from 0 in the order the keys were
// first added; index must be below tally_size. The text belongs to the
// tally: do not free it, and do not use it after tally_free.
const char *tally_key(const struct tally *t, size_t index);

// Returns the number of tally_add calls that succeeded.
size_t tally_total(const struct tally *t);

#endif
```

`tally.c`:

```c
// Homework 35, challenge -- solution: the tally module. The entries are a
// growable array of structs (Chapter 32), searched from the start, so
// the keys stay in the order they were first added. Each entry owns a
// copy of its key, and tally_free frees the copies before the array.

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "tally.h"

struct entry {
    char *key;          // owned by the tally
    size_t count;
};

struct tally {
    struct entry *entries;
    size_t size;        // entries in use
    size_t capacity;
    size_t total;       // sum of all counts
};

// Returns a new copy of text, or NULL. The caller must free it.
static char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;
    char *copy = malloc(size);
    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
}

// Returns the entry for key, or NULL when key was never added.
static struct entry *find_entry(const struct tally *t, const char *key) {
    for (size_t i = 0; i < t->size; i++) {
        if (strcmp(t->entries[i].key, key) == 0) {
            return &t->entries[i];
        }
    }
    return NULL;
}

// Makes room for one more entry: 4 at first, then twice as many.
// Returns false, and changes nothing, when there is not enough memory.
static bool grow(struct tally *t) {
    size_t new_capacity = 4;
    if (t->capacity > 0) {
        new_capacity = t->capacity * 2;
    }
    struct entry *bigger = realloc(t->entries, new_capacity * sizeof *bigger);
    if (bigger == NULL) {
        return false;
    }
    t->entries = bigger;
    t->capacity = new_capacity;
    return true;
}

struct tally *tally_new(void) {
    struct tally *t = malloc(sizeof *t);
    if (t == NULL) {
        return NULL;
    }
    t->entries = NULL;
    t->size = 0;
    t->capacity = 0;
    t->total = 0;
    return t;
}

void tally_free(struct tally *t) {
    if (t == NULL) {
        return;
    }
    for (size_t i = 0; i < t->size; i++) {
        free(t->entries[i].key);
    }
    free(t->entries);
    free(t);
}

bool tally_add(struct tally *t, const char *key) {
    struct entry *e = find_entry(t, key);
    if (e != NULL) {
        e->count++;
        t->total++;
        return true;
    }

    if (t->size == t->capacity) {
        if (!grow(t)) {
            return false;
        }
    }
    char *copy = copy_string(key);
    if (copy == NULL) {
        return false;
    }
    t->entries[t->size].key = copy;
    t->entries[t->size].count = 1;
    t->size++;
    t->total++;
    return true;
}

size_t tally_get(const struct tally *t, const char *key) {
    const struct entry *e = find_entry(t, key);
    if (e == NULL) {
        return 0;
    }
    return e->count;
}

size_t tally_size(const struct tally *t) {
    return t->size;
}

const char *tally_key(const struct tally *t, size_t index) {
    return t->entries[index].key;
}

size_t tally_total(const struct tally *t) {
    return t->total;
}
```

`find_entry` takes a `const struct tally *` and returns a
`struct entry *` that `tally_add` uses to change the count. That
compiles without a warning: `const` on the tally makes its members
read-only (`t->entries` cannot be changed), but not the entries that
`t->entries` points to. `const` does not reach through a pointer
member. Because `find_entry` is `static`, this stays inside the module.

```bash
printf 'Ana\nBudi\nAna\nKeiko\n\nBudi\nAna\n' | ./votes
```

Output:

    Ana      3
    Budi     2
    Keiko    1
    6 votes for 3 names

```bash
./test-tally
```

Output:

    All tally tests passed.

**Common mistakes.**

- Storing the caller's pointer instead of a copy. `main.c` reuses
  `line` for every vote, so every stored key would change with the
  next line read. `test_keeps_a_copy` catches it.
- `tally_free` that frees the array but not the keys: one leak per
  different key.
- A `struct tally` with a fixed array of 100 names. The interface has no
  limit, so neither should the module; and `test_many_keys` adds 100
  keys.
- Putting `struct entry` or `struct tally` in the header. Callers never
  need either.

## Done?

You can now design a module: write the interface first, hide a struct
behind it, pair a constructor with a destructor, report failure with
`bool` and change nothing when it happens, mark read-only parameters
`const`, document each function, and test the module on its own under
AddressSanitizer. The next page is the
[Inventory](project-06-inventory.html) project, which builds a larger
module in the same way.
