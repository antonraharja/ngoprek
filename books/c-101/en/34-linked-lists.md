# 34. Linked lists

The growable list of Chapters 29 and 32 keeps its values in one block,
side by side, and `realloc` moves the whole block when it is full.
Inserting at the front means moving every value one place up. A
**linked list** stores each value in a block of its own, a **node**,
and each node points to the next one. Nothing ever moves: adding or
removing a node changes a pointer or two.

Chapter 32 ended with the node type:

```c
struct node {
    int value;
    struct node *next;
};
```

This chapter builds everything a list needs out of it:

1. Nodes on the heap, and pushing at the front.
2. Walking a list, and freeing it.
3. The free bug, as AddressSanitizer reports it.
4. Appending at the end with a tail pointer.
5. Inserting in order.
6. Finding and removing, with a pointer to the previous node, and the
   same with a pointer to a link.
7. When a list is better than a growable array, and when it is not.

The examples are in `exercises/34/`. Every function in this chapter is
tested with AddressSanitizer (Chapter 30); compile with
`-g -fsanitize=address` when you try them.

## Nodes and the head

A `struct node` holds one value and the address of the next node. A
struct may contain a pointer to its own type, because a pointer has the
same size whatever it points to; it cannot contain a whole
`struct node`, which would have to contain itself.

A list is known by one pointer, the **head**: the address of the first
node. The last node's `next` is `NULL`, and the empty list is a head
that is `NULL`. A list of 10, 20 and 30 looks like this:

    head
     |
     v
    +----+---+    +----+---+    +----+------+
    | 10 | --+--->| 20 | --+--->| 30 | NULL |
    +----+---+    +----+---+    +----+------+

Each box is a separate block from `malloc`, anywhere on the heap. The
arrows are the only thing that makes them a list.

## Pushing at the front

The simplest way to build a list is to put each new node in front of
the old head. This is `exercises/34/01-push-front.c`:

```c
// Chapter 34 example: a linked list built by pushing at the front. Each
// node is a separate block from malloc, and holds a value and a pointer
// to the next node. The last node points to NULL.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o push-front exercises/34/01-push-front.c
// Run:     ./push-front

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct node {
    int value;
    struct node *next;
};

// Adds value in a new node at the front of the list. Returns false, and
// changes nothing, when there is not enough memory.
bool push_front(struct node **head, int value) {
    struct node *n = malloc(sizeof *n);
    if (n == NULL) {
        return false;
    }
    n->value = value;
    n->next = *head;
    *head = n;
    return true;
}

void print_list(const struct node *head) {
    for (const struct node *n = head; n != NULL; n = n->next) {
        printf("%d -> ", n->value);
    }
    printf("NULL\n");
}

// Frees every node. The list must not be used afterwards.
void free_list(struct node *head) {
    struct node *n = head;
    while (n != NULL) {
        struct node *next = n->next;    // save it: n is gone after free
        free(n);
        n = next;
    }
}

int main(void) {
    struct node *head = NULL;           // the empty list
    print_list(head);

    const int values[3] = {30, 20, 10};
    for (size_t i = 0; i < 3; i++) {
        if (!push_front(&head, values[i])) {
            puts("Not enough memory.");
            free_list(head);
            return 1;
        }
        print_list(head);
    }

    free_list(head);
    return 0;
}
```

Output:

    NULL
    30 -> NULL
    20 -> 30 -> NULL
    10 -> 20 -> 30 -> NULL

The values were pushed as 30, 20, 10, and the list holds them the other
way round: each push puts its value in front of all the others.

**`push_front`, step by step.** Pushing 10 onto the list `20 -> 30`:

1. `malloc(sizeof *n)` makes a node, with `sizeof *n` as in
   Chapter 32. It is not linked to anything yet.
2. `n->next = *head;` points the new node at the old first node, 20.
   Now the new node leads into the list, but the list does not lead to
   it.
3. `*head = n;` makes the new node the first one.

The order matters. With step 3 first, `*head` already is `n`, and step
2 would point `n` at itself; the rest of the list is lost.

**Why `struct node **head`.** `push_front` must change the caller's
`head`, a `struct node *` in `main`. To change a variable of the caller,
a function needs its address (Chapter 26), and the address of a
`struct node *` is a `struct node **`. It is the same as `int **data`
in Chapter 29's `list_append`. Inside, `*head` is the caller's head
pointer. The call passes `&head`.

**Out of memory.** `push_front` returns `false` and leaves the list as
it was, so `main` can still free the nodes made so far. This is the
pattern of Chapters 26 and 29: return `bool`, hand results back through
pointers.

## Walking a list

Every function that looks at all nodes has the same loop:

```c
for (const struct node *n = head; n != NULL; n = n->next) {
    // use n->value
}
```

`n` starts at the first node, and `n = n->next` moves it to the next
one, until it is `NULL`, past the last node. An empty list (`head` is
`NULL`) runs the loop zero times, with no special case. `print_list`
only reads, so its parameter and `n` are `const struct node *`, like
the `const struct x *` parameters of Chapter 32.

Compare the loop with the one for an array:

| Array | List |
|---|---|
| `size_t i = 0` | `const struct node *n = head` |
| `i < count` | `n != NULL` |
| `i++` | `n = n->next` |
| `values[i]` | `n->value` |

There is no index. To reach the fifth value, a list must walk past the
first four; `values[4]` in an array jumps straight there.

::: try-this
Add `printf("%p\n", (void *) n);` inside the loop of `print_list` in
`exercises/34/01-push-front.c` and run it. Are the nodes next to each
other in memory? Is the first node at the lowest address?
:::

## Freeing a list

Each node is its own block, so each one needs its own `free`. The loop
in `free_list` is not the `for` loop above, and the reason is the one
line marked in it:

```c
void free_list(struct node *head) {
    struct node *n = head;
    while (n != NULL) {
        struct node *next = n->next;    // save it: n is gone after free
        free(n);
        n = next;
    }
}
```

After `free(n)`, the node no longer belongs to the program, and that
includes its `next` member. So the address of the next node is copied
out first, into `next`, and the loop continues from the copy.

The walking loop looks shorter, and is a real bug.
`exercises/34/02-free-bug.c` is the same program with this
`free_list`:

```c
void free_list(struct node *head) {
    for (struct node *n = head; n != NULL; n = n->next) {
        free(n);                        // BUG: n->next is read after this
    }
}
```

`n = n->next` runs after the body, so it reads `next` from the node
that was just freed. Here GCC sees it, because the `free` and the read
are in the same function:

    exercises/34/02-free-bug.c: In function 'free_list':
    exercises/34/02-free-bug.c:35:46: warning: pointer 'n' used after 'free' [-Wuse-after-free]
       35 |     for (struct node *n = head; n != NULL; n = n->next) {
          |                                            ~~^~~~~~~~~
    exercises/34/02-free-bug.c:36:9: note: call to 'free' here
       36 |         free(n);                        // BUG: n->next is read after this
          |         ^~~~~~~

Run without AddressSanitizer, the program printed the list and then
glibc stopped it:

    10 -> 20 -> 30 -> NULL
    free(): invalid pointer
    Aborted (core dumped)

glibc keeps its own bookkeeping inside freed blocks, and it overwrote
the bytes where `next` was. The loop read that bookkeeping as an
address and passed it to `free`. With a different allocator, or a different node
layout, the same bug could run without any sign. With AddressSanitizer:

```bash
gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o free-bug exercises/34/02-free-bug.c
./free-bug
```

Output:

    10 -> 20 -> 30 -> NULL
    =================================================================
    ==264568==ERROR: AddressSanitizer: heap-use-after-free on address 0x7bf945be0058 at pc 0x582588e1e4b8 bp 0x7ffeebc4dec0 sp 0x7ffeebc4deb0
    READ of size 8 at 0x7bf945be0058 thread T0
        #0 0x582588e1e4b7 in free_list exercises/34/02-free-bug.c:35
        #1 0x582588e1e76e in main exercises/34/02-free-bug.c:52
        #2 0x7fd94682a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #3 0x7fd94682a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #4 0x582588e1e224 in _start (/home/budi/c-work/free-bug+0x1224) (BuildId: 991a4b3d8e295b93487f3cbb64d8f06ce420bf48)

    0x7bf945be0058 is located 8 bytes inside of 16-byte region [0x7bf945be0050,0x7bf945be0060)
    freed by thread T0 here:
        #0 0x7fd946d2a3ff in free ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:51
        #1 0x582588e1e492 in free_list exercises/34/02-free-bug.c:36
        #2 0x582588e1e76e in main exercises/34/02-free-bug.c:52
        #3 0x7fd94682a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x7fd94682a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x582588e1e224 in _start (/home/budi/c-work/free-bug+0x1224) (BuildId: 991a4b3d8e295b93487f3cbb64d8f06ce420bf48)

    previously allocated by thread T0 here:
        #0 0x7fd946d2b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x582588e1e305 in push_front exercises/34/02-free-bug.c:17
        #2 0x582588e1e6b4 in main exercises/34/02-free-bug.c:44
        #3 0x7fd94682a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x7fd94682a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x582588e1e224 in _start (/home/budi/c-work/free-bug+0x1224) (BuildId: 991a4b3d8e295b93487f3cbb64d8f06ce420bf48)

    SUMMARY: AddressSanitizer: heap-use-after-free exercises/34/02-free-bug.c:35 in free_list
    ...
    ==264568==ABORTING

Read it as in Chapter 30:

- **Kind**: `heap-use-after-free`.
- **Access**: `READ of size 8`, a pointer, in `free_list` at line 35,
  the loop header. That is `n->next`.
- **The block**: `8 bytes inside of 16-byte region`. A node is 16 bytes,
  `value` (4), padding (4) and `next` (8); offset 8 is `next`.
- **`freed by`**: line 36, `free(n)`, one statement earlier.
- **`previously allocated by`**: `push_front`, line 17. The node is one
  of the list's own.

Read together: the loop freed a node and then read its `next`. The fix
is the `free_list` above.

## Appending at the end

Pushing at the front reverses the order. To keep values in the order
they come in, each new node goes after the last one. Finding the last
node means walking the whole list, every time: for 10,000 values,
about 50 million steps in total. A second pointer that always points to
the last node, the **tail**, makes it one step. This is
`exercises/34/03-append.c`:

```c
// Chapter 34 example: appending at the end. A second pointer, tail, keeps
// the last node, so adding at the end does not need a walk through the
// whole list. The numbers come from the input and stay in that order.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o append exercises/34/03-append.c
// Run:     ./append
// End the input with Ctrl+D on a new line.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct node {
    int value;
    struct node *next;
};

struct list {
    struct node *head;
    struct node *tail;
};

// Adds value in a new node at the end. Returns false, and changes
// nothing, when there is not enough memory.
bool list_append(struct list *list, int value) {
    struct node *n = malloc(sizeof *n);
    if (n == NULL) {
        return false;
    }
    n->value = value;
    n->next = NULL;

    if (list->tail == NULL) {           // empty: n is the first node too
        list->head = n;
    } else {
        list->tail->next = n;
    }
    list->tail = n;
    return true;
}

void print_list(const struct node *head) {
    for (const struct node *n = head; n != NULL; n = n->next) {
        printf("%d -> ", n->value);
    }
    printf("NULL\n");
}

void free_list(struct node *head) {
    struct node *n = head;
    while (n != NULL) {
        struct node *next = n->next;
        free(n);
        n = next;
    }
}

int main(void) {
    struct list numbers = {.head = NULL, .tail = NULL};
    char line[50] = "";
    int value = 0;

    while (fgets(line, sizeof line, stdin) != NULL) {
        if (sscanf(line, "%d", &value) != 1) {
            continue;
        }
        if (!list_append(&numbers, value)) {
            puts("Not enough memory.");
            free_list(numbers.head);
            return 1;
        }
    }

    print_list(numbers.head);
    free_list(numbers.head);
    return 0;
}
```

```bash
printf '4\n8\nx\n15\n16\n' | ./append
```

Output:

    4 -> 8 -> 15 -> 16 -> NULL

- **`struct list`** keeps the two pointers together, the way Chapter
  32's `struct int_list` kept data, count and capacity. A function that
  changes the list takes a `struct list *`, and changes `list->head`
  and `list->tail` through it; no `**` is needed.
- **The new node is the last**, so its `next` is `NULL`.
- **Two cases.** In an empty list there is no last node to link from:
  the new node becomes the head. Otherwise the old last node,
  `list->tail`, points to it. In both cases it becomes the tail.

The tail has a cost: every function that changes the list must keep it
right. A function that removes the last node must move the tail back;
one that empties the list must set it to `NULL`. The rest of this
chapter uses a list with only a head, so that inserting and removing
have one pointer to keep right. The homework Challenge, a queue, keeps
both.

## Inserting in order

To keep a list sorted, a new value goes in front of the first node
with a value that is not smaller. The walk needs two pointers: `cur`,
the node being looked at, and `prev`, the node before it, because the
new node is linked in after `prev`. This is
`exercises/34/04-insert-sorted.c`:

```c
// Chapter 34 example: inserting in order. The loop walks with two
// pointers: cur, the node being looked at, and prev, the node before it.
// The new node goes between prev and cur.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o insert-sorted exercises/34/04-insert-sorted.c
// Run:     ./insert-sorted

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct node {
    int value;
    struct node *next;
};

// Inserts value so that the list stays sorted from small to large.
// Returns false, and changes nothing, when there is not enough memory.
bool insert_sorted(struct node **head, int value) {
    struct node *n = malloc(sizeof *n);
    if (n == NULL) {
        return false;
    }
    n->value = value;

    struct node *prev = NULL;
    struct node *cur = *head;
    while (cur != NULL && cur->value < value) {
        prev = cur;
        cur = cur->next;
    }

    n->next = cur;
    if (prev == NULL) {                 // no node is smaller: n is the new head
        *head = n;
    } else {
        prev->next = n;
    }
    return true;
}

void print_list(const struct node *head) {
    for (const struct node *n = head; n != NULL; n = n->next) {
        printf("%d -> ", n->value);
    }
    printf("NULL\n");
}

void free_list(struct node *head) {
    struct node *n = head;
    while (n != NULL) {
        struct node *next = n->next;
        free(n);
        n = next;
    }
}

int main(void) {
    struct node *head = NULL;
    const int values[6] = {42, 7, 19, 3, 50, 19};

    for (size_t i = 0; i < 6; i++) {
        if (!insert_sorted(&head, values[i])) {
            puts("Not enough memory.");
            free_list(head);
            return 1;
        }
        printf("insert %2d: ", values[i]);
        print_list(head);
    }

    free_list(head);
    return 0;
}
```

Output:

    insert 42: 42 -> NULL
    insert  7: 7 -> 42 -> NULL
    insert 19: 7 -> 19 -> 42 -> NULL
    insert  3: 3 -> 7 -> 19 -> 42 -> NULL
    insert 50: 3 -> 7 -> 19 -> 42 -> 50 -> NULL
    insert 19: 3 -> 7 -> 19 -> 19 -> 42 -> 50 -> NULL

Inserting 19 into `7 -> 42`:

    prev = NULL, cur = 7     7 < 19: move on
    prev = 7,    cur = 42    42 < 19 is false: stop

    n->next = cur;           19 -> 42
    prev->next = n;          7 -> 19 -> 42

- **The condition `cur != NULL && cur->value < value`** stops at the
  first node that is not smaller, or at the end. The order of the two
  tests matters: `&&` evaluates the right side only when the left is
  true (Chapter 17), so `cur->value` is never read through `NULL`.
- **`prev == NULL`** after the loop means the loop never moved: the new
  value is smaller than every value, or the list is empty. Then there
  is no node before it, and the new node becomes the head, through
  `*head`.
- **The four places.** Test an insert into an empty list, before the
  first node, between two nodes and after the last. The output above
  has all four, and a duplicate.

## Finding and removing

Finding is a walk that stops early. Removing is like inserting
backwards: find the node and the one before it, link the one before it
past the node, and free the node. This is the
new part of `exercises/34/05-find-remove.c`; `push_front`, `print_list`
and `free_list` are the same as in the first example:

```c
// Returns the first node that holds value, or NULL if there is none.
const struct node *find(const struct node *head, int value) {
    for (const struct node *n = head; n != NULL; n = n->next) {
        if (n->value == value) {
            return n;
        }
    }
    return NULL;
}

// Removes and frees the first node that holds value. Returns false if
// there is none.
bool remove_value(struct node **head, int value) {
    struct node *prev = NULL;
    struct node *cur = *head;
    while (cur != NULL && cur->value != value) {
        prev = cur;
        cur = cur->next;
    }

    if (cur == NULL) {                  // walked off the end: not found
        return false;
    }
    if (prev == NULL) {                 // cur is the first node
        *head = cur->next;
    } else {
        prev->next = cur->next;
    }
    free(cur);
    return true;
}

int main(void) {
    struct node *head = NULL;
    const int values[5] = {42, 25, 19, 7, 3};
    for (size_t i = 0; i < 5; i++) {
        if (!push_front(&head, values[i])) {
            puts("Not enough memory.");
            free_list(head);
            return 1;
        }
    }
    print_list(head);

    const int wanted[2] = {19, 8};
    for (size_t i = 0; i < 2; i++) {
        const struct node *found = find(head, wanted[i]);
        if (found != NULL) {
            printf("find %d: found, next is %d\n", wanted[i], found->next->value);
        } else {
            printf("find %d: not found\n", wanted[i]);
        }
    }

    const int doomed[4] = {3, 25, 42, 8};
    for (size_t i = 0; i < 4; i++) {
        bool removed = remove_value(&head, doomed[i]);
        printf("remove %2d (%d): ", doomed[i], removed);
        print_list(head);
    }

    free_list(head);
    return 0;
}
```

**`find`** returns a pointer to the node, not an index: a list has no
indexes. `NULL` means not found, like `strchr` in Chapter 28. The
caller may read the node; it must not free it, because the list still
owns it. `found->next->value` is safe here only because 19 is known
not to be last.

**`remove_value`, step by step.** Removing 25 from
`7 -> 19 -> 25 -> 42`:

1. The walk stops with `cur` at 25 and `prev` at 19.
2. `prev->next = cur->next;` makes 19 point to 42. The list is now
   `7 -> 19 -> 42`; nothing in the list leads to 25 any more.
3. `free(cur);` frees 25. `cur->next` was read in step 2, before the
   `free`, as in `free_list`.

There are three other cases, and each one is a line in the function:

- **Not found**: the walk reaches `NULL`. Nothing changes; return
  `false`.
- **The first node**: `prev` is `NULL`, so there is no node to change;
  the head itself must move to the second node, through `*head`.
- **The last node**: `cur->next` is `NULL`, and `prev->next = NULL`
  makes `prev` the new last node. No extra code.

The removals in `main` cover all four: the first node (3), a middle one
(25), the last (42), and a value that is not there (8). A clean run
under AddressSanitizer, no report and no leaks:

```bash
gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o find-remove exercises/34/05-find-remove.c
./find-remove
```

Output:

    3 -> 7 -> 19 -> 25 -> 42 -> NULL
    find 19: found, next is 25
    find 8: not found
    remove  3 (1): 7 -> 19 -> 25 -> 42 -> NULL
    remove 25 (1): 7 -> 19 -> 42 -> NULL
    remove 42 (1): 7 -> 19 -> NULL
    remove  8 (0): 7 -> 19 -> NULL

`(1)` and `(0)` are the `bool` that `remove_value` returned.

::: warn
Forgetting the first-node case is the most common bug in list code.
Without the `prev == NULL` branch, removing 3 frees the first node
while `head` still points to it. The next walk reads a freed node. The
output may even look right; AddressSanitizer reports a
`heap-use-after-free` at the next use of `head`. Homework Problem 4 has
this bug.
:::

### The same with a pointer to a link

`remove_value` needs two pointers and an `if` for the first node,
because the pointer that leads to `cur` is either `*head` or
`prev->next`. A second way to write it keeps a pointer to **that
pointer**, whichever it is. This is `exercises/34/06-remove-link.c`:

```c
bool remove_value(struct node **head, int value) {
    struct node **link = head;
    while (*link != NULL && (*link)->value != value) {
        link = &(*link)->next;
    }

    if (*link == NULL) {
        return false;
    }
    struct node *doomed = *link;
    *link = doomed->next;
    free(doomed);
    return true;
}
```

Step by step:

- **`link` is a `struct node **`**: the address of a `struct node *`.
  At the start it is `head`, the address of the caller's head pointer.
- **`*link`** is the pointer `link` points to, which is the current
  node. `(*link)->value` is that node's value; the brackets are needed
  because `->` binds tighter than `*`.
- **`link = &(*link)->next;`** moves on: from now on `link` points to
  the `next` member inside the current node, which is the pointer that
  leads to the following node.
- **`*link = doomed->next;`** changes the pointer that led to the
  doomed node: the caller's head if it was the first node, or the
  `next` of the node before it. One assignment covers both, so there is
  no `prev` and no special case.

It prints the same removals as `05-find-remove.c`, and is shorter. This book
uses the `prev` version, because every variable in it is a node you
can draw in a diagram, and the first-node case is a visible `if` that
you can test on its own; the link version asks you to follow a pointer
to a pointer inside a node. Both are correct, and the link version is
common in real C code, so it is worth reading once more slowly.

## Lists and growable arrays

A linked list is not a better array. It is better at some things and
worse at others:

| | Growable array (Ch 32) | Linked list |
|---|---|---|
| Reach element number `i` | one step: `data[i]` | `i` steps from the head |
| Add at the end | one step, sometimes a `realloc` copy | one step with a tail pointer |
| Add or remove at the front | move every element | one step |
| Add or remove in the middle, once found | move the elements after it | change one or two pointers |
| Memory per value | the value, plus unused capacity | the value plus a pointer, in its own block |
| Blocks from `malloc` | one | one per value |
| Sort with `qsort` | yes | no |
| Pointers to elements | invalid after a `realloc` (Ch 30) | stay valid until that node is freed |

For a list of a few thousand numbers that is mostly read, the array
usually wins, even when the table says otherwise: its values lie next
to each other in memory, which the processor reads much faster than
nodes spread over the heap. A list is the better choice when values are
added and removed at the front or in the middle often, when other code
keeps pointers to elements, or when elements are large and must not
move. Queues (the Challenge) and the free lists inside `malloc` itself
are linked lists.

## Testing list functions

List code has the same few edge cases everywhere: the empty list, one
node, the first node, the last node, a value that is not there. Test
each function with each of them, under AddressSanitizer, and look at
the whole run:

- the output is right in every case,
- there is no report,
- the run ends without a leak report, so every node was freed.

A list bug is usually a pointer changed in the wrong order, or one not
changed at all. AddressSanitizer turns most of them into a report with
three places: where the node was made, where it was freed, and where it
was used after.

## Homework

Homework files are in `exercises/34/homework/`. Each starter compiles
and runs; Problem 4 compiles with one warning, which is part of the
task. Test every solution with `-g -fsanitize=address`.

::: homework
### Problem 1 — Length, sum and largest

Open `exercises/34/homework/01-list-stats.c`. Write `list_length`,
`list_sum` and `list_largest`, which only read the list, and
`print_stats`, which prints all three. `list_largest` returns `false`
for an empty list. For the empty list, then `5 -> -20 -> 8 -> 12 -> -4`:

    Length 0, sum 0, no largest
    Length 5, sum 1, largest 12

### Problem 2 — A list of words

Open `exercises/34/homework/02-word-list.c`. Read lines and keep each
non-empty one in a list, in the order typed, with a tail pointer. Each
node owns a copy of its word (`copy_string`). Print the words with
numbers, then free each word and each node:

```bash
printf 'apple\nbanana\n\ncherry tree\n' | ./word-list
```

Output:

    1. apple
    2. banana
    3. cherry tree

### Problem 3 — Remove every match

Open `exercises/34/homework/03-remove-all.c`. Write
`size_t remove_all(struct node **head, int value)`, which removes and
frees every node holding `value` and returns how many. Matches can be
first, last, next to each other, or everything:

    7 -> 7 -> 3 -> 7 -> 7 -> 5 -> 7 -> NULL
    Removed 5: 3 -> 5 -> NULL
    7 -> 7 -> NULL
    Removed 2: NULL
    Removed 0: NULL

### Problem 4 — Fix the list

Open `exercises/34/homework/04-fix-list.c`. It has three memory bugs.
Fix the compiler warning first, then run under AddressSanitizer, fix
the bug in the first report, and repeat until the run is clean. Write
down the kind of each bug:

    5 -> 10 -> 15 -> 20 -> 25 -> 30 -> NULL
    Popped 5
    Popped 10
    15 -> 20 -> 25 -> 30 -> NULL
    20 -> 30 -> NULL

### Challenge — A queue

Open `exercises/34/homework/05-queue.c`. Write a queue as a list with a
head, a tail and a count: `enqueue` adds at the tail, `dequeue` takes
from the head, and neither walks the list. A number on a line joins the
queue; `next` serves the one in front:

```bash
printf '5\n9\nnext\n2\nnext\nnext\nnext\n7\n4\nnext\n8\n' | ./queue
```

Output:

    Serving 5
    Serving 9
    Serving 2
    Queue is empty.
    Serving 7
    Left in queue (2): 4 8
:::

Stuck or finished? Open the
[homework solutions page](34-linked-lists-solutions.html).
