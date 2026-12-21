# 34. Linked lists — Homework solutions

The `.c` solution files are in `exercises/34/homework/solutions/`. Every
run below was made with `-g -fsanitize=address` and ended without a
report unless one is shown; the shadow bytes part of each report is
left out, and addresses and process IDs differ in every run.

## Problem 1 — Length, sum and largest

**Problem.** Three functions that walk a list without changing it, and
one that prints their results.

**How to think about it.** Each one is the walking loop with a
different body: count, add, compare. They only read, so the parameter
is a `const struct node *`.

`list_largest` is the one that needs thought. Starting the largest at
0 would be wrong for a list of only negative numbers, so it starts at
the first value, which means it must first check that there is one.
And an empty list has no largest value at all, so the function needs
two answers: whether there is one, and what it is. That is Chapter 26's
pattern: return `bool`, hand the value back through `int *largest`.

The test list has negative numbers, and the empty list is tested too.

**Worked solution.**

```c
// Homework 34, problem 1 -- solution.
//
// All three functions only read the list, so they take a
// const struct node * and use the same for loop. list_largest cannot
// start from 0 (all values could be negative), so it starts from the
// first node's value, and it needs a way to say "empty": it returns
// false and hands the value back through a pointer.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct node {
    int value;
    struct node *next;
};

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

void free_list(struct node *head) {
    struct node *n = head;
    while (n != NULL) {
        struct node *next = n->next;
        free(n);
        n = next;
    }
}

size_t list_length(const struct node *head) {
    size_t length = 0;
    for (const struct node *n = head; n != NULL; n = n->next) {
        length++;
    }
    return length;
}

int list_sum(const struct node *head) {
    int sum = 0;
    for (const struct node *n = head; n != NULL; n = n->next) {
        sum += n->value;
    }
    return sum;
}

// Stores the largest value in *largest. Returns false for an empty list.
bool list_largest(const struct node *head, int *largest) {
    if (head == NULL) {
        return false;
    }
    *largest = head->value;
    for (const struct node *n = head->next; n != NULL; n = n->next) {
        if (n->value > *largest) {
            *largest = n->value;
        }
    }
    return true;
}

void print_stats(const struct node *head) {
    int largest = 0;
    printf("Length %zu, sum %d, ", list_length(head), list_sum(head));
    if (list_largest(head, &largest)) {
        printf("largest %d\n", largest);
    } else {
        printf("no largest\n");
    }
}

int main(void) {
    struct node *head = NULL;
    print_stats(head);

    const int values[5] = {-4, 12, 8, -20, 5};
    for (size_t i = 0; i < 5; i++) {
        if (!push_front(&head, values[i])) {
            puts("Not enough memory.");
            free_list(head);
            return 1;
        }
    }
    print_stats(head);

    free_list(head);
    return 0;
}
```

    Length 0, sum 0, no largest
    Length 5, sum 1, largest 12

**Common mistakes.**

- `int largest = 0;` as the start value. With `-4 -> -20`, the answer
  would be 0, a value that is not in the list.
- Reading `head->value` before checking `head != NULL`. For the empty
  list that reads through `NULL` and crashes with `Segmentation fault`.
- Changing `head` inside the function to walk (`head = head->next`).
  That works, because `head` is a copy, but a separate `n` keeps the
  loop the same in every function.

## Problem 2 — A list of words

**Problem.** A list of copied words in input order, freed completely at
the end.

**How to think about it.** Three decisions:

- **Order.** Input order means appending, so the list has a head and a
  tail, as in `exercises/34/03-append.c`.
- **Ownership.** `line` is overwritten by the next `fgets`, so a node
  cannot point into it. Each node gets its own copy from `copy_string`
  and owns it, like the `char *name` member in Chapter 32.
- **Two blocks per node.** `word_list_append` makes the node, then the
  copy. If the copy fails, the node must be freed before returning
  `false`, or it leaks. Only a node with both blocks is linked in.

Freeing goes in the reverse order of building: save `next`, free the
word, free the node.

**Worked solution.**

```c
// Homework 34, problem 2 -- solution.
//
// Each node owns a copy of its word, made with copy_string, because line
// is reused for the next word. A node is only linked in when both of its
// blocks exist; if the copy fails, the node is freed before returning.
// Freeing goes in the opposite order of building: first the word inside
// a node, then the node, and next is saved before either.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct word_node {
    char *word;
    struct word_node *next;
};

struct word_list {
    struct word_node *head;
    struct word_node *tail;
};

// Returns a new copy of text, or NULL. The caller must free it.
char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;
    char *copy = malloc(size);
    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
}

// Adds a copy of word at the end. Returns false, and changes nothing,
// when there is not enough memory.
bool word_list_append(struct word_list *list, const char *word) {
    struct word_node *n = malloc(sizeof *n);
    if (n == NULL) {
        return false;
    }
    n->word = copy_string(word);
    if (n->word == NULL) {
        free(n);
        return false;
    }
    n->next = NULL;

    if (list->tail == NULL) {
        list->head = n;
    } else {
        list->tail->next = n;
    }
    list->tail = n;
    return true;
}

void word_list_free(struct word_list *list) {
    struct word_node *n = list->head;
    while (n != NULL) {
        struct word_node *next = n->next;
        free(n->word);
        free(n);
        n = next;
    }
    list->head = NULL;
    list->tail = NULL;
}

int main(void) {
    struct word_list words = {.head = NULL, .tail = NULL};
    char line[50] = "";

    while (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        if (line[0] == '\0') {
            continue;
        }
        if (!word_list_append(&words, line)) {
            puts("Not enough memory.");
            word_list_free(&words);
            return 1;
        }
    }

    size_t number = 1;
    for (const struct word_node *n = words.head; n != NULL; n = n->next) {
        printf("%zu. %s\n", number, n->word);
        number++;
    }

    word_list_free(&words);
    return 0;
}
```

```bash
printf 'apple\nbanana\n\ncherry tree\n' | ./word-list
```

Output:

    1. apple
    2. banana
    3. cherry tree

**Common mistakes.**

- `n->word = line;` instead of a copy. Every node then points to the
  same buffer, and all words print as the last line read.
- Freeing the node before its word: `free(n); free(n->word);` reads a
  freed node, a `heap-use-after-free`.
- Freeing only the nodes. LeakSanitizer reports the words as a
  `Direct leak`, allocated in `copy_string`.

## Problem 3 — Remove every match

**Problem.** Remove every node with a given value and count them.

**How to think about it.** Start from `remove_value` and change what
happens after a match: instead of stopping, continue with the node
after the removed one. Two details follow from that:

- **Save `next` first.** After `free(cur)`, `cur->next` is gone, so
  the loop takes `next = cur->next` at the top of each round and moves
  on with `cur = next`.
- **`prev` moves only when `cur` stays.** After a removal, the node
  before the gap is still `prev`; the node that now follows it has not
  been checked. If `prev` moved to the removed node, the next link
  would be made from a freed node.

The first-node case stays the same: `prev == NULL` means the head
moves. When several nodes at the front match, the head moves several
times, and `prev` stays `NULL` all along.

**Worked solution.**

```c
// Homework 34, problem 3 -- solution.
//
// The walk is the one from remove_value, but it does not stop at the
// first match. After a removal, prev stays where it is: the node after
// it is now the one that came after cur, and it has not been checked
// yet. Only when cur is kept does prev move forward.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct node {
    int value;
    struct node *next;
};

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

void free_list(struct node *head) {
    struct node *n = head;
    while (n != NULL) {
        struct node *next = n->next;
        free(n);
        n = next;
    }
}

// Removes and frees every node that holds value. Returns how many.
size_t remove_all(struct node **head, int value) {
    size_t removed = 0;
    struct node *prev = NULL;
    struct node *cur = *head;

    while (cur != NULL) {
        struct node *next = cur->next;
        if (cur->value == value) {
            if (prev == NULL) {
                *head = next;
            } else {
                prev->next = next;
            }
            free(cur);
            removed++;
        } else {
            prev = cur;
        }
        cur = next;
    }
    return removed;
}

// Builds a list with the count values in that order.
bool build(struct node **head, const int *values, size_t count) {
    for (size_t i = count; i > 0; i--) {
        if (!push_front(head, values[i - 1])) {
            return false;
        }
    }
    return true;
}

int main(void) {
    const int first[7] = {7, 7, 3, 7, 7, 5, 7};
    const int second[2] = {7, 7};
    struct node *a = NULL;
    struct node *b = NULL;

    if (!build(&a, first, 7) || !build(&b, second, 2)) {
        puts("Not enough memory.");
        free_list(a);
        free_list(b);
        return 1;
    }

    print_list(a);
    size_t removed = remove_all(&a, 7);
    printf("Removed %zu: ", removed);
    print_list(a);

    print_list(b);
    removed = remove_all(&b, 7);
    printf("Removed %zu: ", removed);
    print_list(b);

    removed = remove_all(&b, 7);
    printf("Removed %zu: ", removed);
    print_list(b);

    free_list(a);
    free_list(b);
    return 0;
}
```

    7 -> 7 -> 3 -> 7 -> 7 -> 5 -> 7 -> NULL
    Removed 5: 3 -> 5 -> NULL
    7 -> 7 -> NULL
    Removed 2: NULL
    Removed 0: NULL

The first list has matches at the front, next to each other, and at
the end. The second has only matches, and the third call removes from
an empty list.

**Common mistakes.**

- Calling `remove_value` in a loop until it returns `false`. It works,
  but each call walks from the head again: for a long list with many
  matches, the number of steps grows with the square of the length.
- `prev = cur;` after every round, also after a removal. Then `prev`
  is a freed node, and the next removal writes `prev->next` into it.
  AddressSanitizer reports a `heap-use-after-free` WRITE.

## Problem 4 — Fix the list

**Problem.** Three memory bugs, found by the compiler and by
AddressSanitizer, one at a time.

**How to think about it.** Compile first, and read the warning:

    exercises/34/homework/04-fix-list.c: In function 'push_front':
    exercises/34/homework/04-fix-list.c:29:22: warning: allocation of insufficient size '8' for type 'struct node' with size '16' [-Walloc-size]
       29 |     struct node *n = malloc(sizeof n);
          |                      ^~~~~~

**Bug 1, push_front.** `sizeof n` is the size of `n`, a pointer: 8
bytes. A node is 16. The `*` is missing: `malloc(sizeof *n)`. Without
the fix, `n->next = *head;` writes past the 8-byte block; under
AddressSanitizer that is a `heap-buffer-overflow`, `WRITE of size 8`,
`0 bytes after 8-byte region`. Without ASan it crashed with
`Segmentation fault`. GCC 14 and later warn about this; earlier
versions did not, which is why `sizeof *n` is the habit.

With the first fix, the run gets to the removals:

    5 -> 10 -> 15 -> 20 -> 25 -> 30 -> NULL
    Popped 5
    Popped 10
    15 -> 20 -> 25 -> 30 -> NULL
    =================================================================
    ==265789==ERROR: AddressSanitizer: heap-use-after-free on address 0x7807821e0070 at pc 0x6300fac47592 bp 0x7ffd3f5ffb00 sp 0x7ffd3f5ffaf0
    READ of size 4 at 0x7807821e0070 thread T0
        #0 0x6300fac47591 in remove_value exercises/34/homework/04-fix-list.c:55
        #1 0x6300fac479ab in main exercises/34/homework/04-fix-list.c:106
        #2 0x7be782e2a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #3 0x7be782e2a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #4 0x6300fac47224 in _start (/home/budi/c-work/fix-list+0x1224) (BuildId: 6b9db48fc0b5c9045f2fec24092f9baf5626a537)

    0x7807821e0070 is located 0 bytes inside of 16-byte region [0x7807821e0070,0x7807821e0080)
    freed by thread T0 here:
        #0 0x7be78332a3ff in free ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:51
        #1 0x6300fac47617 in remove_value exercises/34/homework/04-fix-list.c:66
        #2 0x6300fac4799a in main exercises/34/homework/04-fix-list.c:105
        #3 0x7be782e2a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x7be782e2a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x6300fac47224 in _start (/home/budi/c-work/fix-list+0x1224) (BuildId: 6b9db48fc0b5c9045f2fec24092f9baf5626a537)

    previously allocated by thread T0 here:
        #0 0x7be78332b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x6300fac47305 in push_front exercises/34/homework/04-fix-list.c:28
        #2 0x6300fac47821 in main exercises/34/homework/04-fix-list.c:89
        #3 0x7be782e2a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x7be782e2a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x6300fac47224 in _start (/home/budi/c-work/fix-list+0x1224) (BuildId: 6b9db48fc0b5c9045f2fec24092f9baf5626a537)

    SUMMARY: AddressSanitizer: heap-use-after-free exercises/34/homework/04-fix-list.c:55 in remove_value
    ...
    ==265789==ABORTING

**Bug 2, remove_value.** Read the three places: the node was freed by
`remove_value` at line 66, called from `main` at line 105, the
removal of 15. Then `remove_value` read it at line 55, the walk's
`cur->value`, called from line 106, the removal of 25. 15 was the first
node, so `prev` was `NULL`, and the starter only relinks when `prev`
is not `NULL`. `head` kept pointing to the freed node, and the second
walk started there. The fix is the first-node case from the chapter:
`if (prev == NULL) { *head = cur->next; } else { ... }`.

With the second fix (two lines longer, so `main` has moved down by
two), the output is complete, and the leak check runs at the end:

    =================================================================
    ==265800==ERROR: LeakSanitizer: detected memory leaks

    Direct leak of 16 byte(s) in 1 object(s) allocated from:
        #0 0x78786152b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x5f1bd50a4305 in push_front exercises/34/homework/04-fix-list.c:28
        #2 0x5f1bd50a487b in main exercises/34/homework/04-fix-list.c:91
        #3 0x78786102a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x78786102a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x5f1bd50a4224 in _start (/home/budi/c-work/fix-list+0x1224) (BuildId: b38f0fcebf6395d456004a6c57d919abc81e485a)

    Indirect leak of 16 byte(s) in 1 object(s) allocated from:
        #0 0x78786152b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x5f1bd50a4305 in push_front exercises/34/homework/04-fix-list.c:28
        #2 0x5f1bd50a487b in main exercises/34/homework/04-fix-list.c:91
        #3 0x78786102a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x78786102a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x5f1bd50a4224 in _start (/home/budi/c-work/fix-list+0x1224) (BuildId: b38f0fcebf6395d456004a6c57d919abc81e485a)

    SUMMARY: AddressSanitizer: 32 byte(s) leaked in 2 allocation(s).

**Bug 3, pop_front.** Two nodes leaked, both made by `push_front`.
Two nodes is the number popped: `pop_front` unlinks the first node and
never frees it. Node 5 still points to node 10, so node 5 is the
direct leak and node 10 the indirect one (Chapter 30). The fix is
`free(first);` after its value and its `next` have been read.

**Worked solution.**

```c
// Homework 34, problem 4 -- solution.
//
// Three fixes, in the order the tools found them:
// 1. push_front: malloc(sizeof n) is the size of a pointer, 8 bytes, not
//    of a node, 16. GCC warned (-Walloc-size). Now malloc(sizeof *n).
// 2. remove_value: when the value is in the first node, prev is NULL and
//    nothing pointed head past the freed node. AddressSanitizer reported
//    a heap-use-after-free at the next walk. Now *head = cur->next.
// 3. pop_front: the node was unlinked but never freed. LeakSanitizer
//    reported it at the end. Now free(first), after its value and next
//    have been read.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct node {
    int value;
    struct node *next;
};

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

// Takes the first node off the list and stores its value in *value.
// Returns false for an empty list.
bool pop_front(struct node **head, int *value) {
    struct node *first = *head;
    if (first == NULL) {
        return false;
    }
    *value = first->value;
    *head = first->next;
    free(first);
    return true;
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

    if (cur == NULL) {
        return false;
    }
    if (prev == NULL) {
        *head = cur->next;
    } else {
        prev->next = cur->next;
    }
    free(cur);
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
    for (int value = 30; value > 0; value -= 5) {
        if (!push_front(&head, value)) {
            puts("Not enough memory.");
            free_list(head);
            return 1;
        }
    }
    print_list(head);

    int value = 0;
    for (int i = 0; i < 2; i++) {
        if (pop_front(&head, &value)) {
            printf("Popped %d\n", value);
        }
    }
    print_list(head);

    remove_value(&head, 15);
    remove_value(&head, 25);
    print_list(head);

    free_list(head);
    return 0;
}
```

    5 -> 10 -> 15 -> 20 -> 25 -> 30 -> NULL
    Popped 5
    Popped 10
    15 -> 20 -> 25 -> 30 -> NULL
    20 -> 30 -> NULL

**Common mistakes.**

- Ignoring the warning because the program "only" has a warning. It is
  the first of the three bugs.
- In `pop_front`, freeing first: `free(first); *head = first->next;`
  reads the freed node. Read everything you need from a node, then
  free it.
- Fixing the use after free by deleting `free(cur);` in
  `remove_value`. The report goes away and a leak takes its place.

## Challenge — A queue

**Problem.** A queue as a list with head, tail and count, where neither
adding nor taking walks the list.

**How to think about it.** A queue adds at one end and takes from the
other. Which end is which? Adding at the tail is one step (the
chapter's `list_append`). Taking from the head is one step too (the
first node and `head = first->next`). Taking from the tail would need
the node before the tail, and finding that means a walk. So: enqueue
at the tail, dequeue at the head.

The tail must stay right in every case:

- **enqueue on an empty queue**: the new node is head and tail.
- **dequeue of the last node**: head becomes `NULL`, and tail must
  become `NULL` too. Otherwise tail points to the freed node, and the
  next `enqueue` writes `tail->next` into it.

The input in the problem tests that: after `Queue is empty.`, 7 joins
an empty queue.

**Worked solution.**

```c
// Homework 34, challenge -- solution.
//
// A queue adds at one end and takes from the other: enqueue at the tail,
// dequeue at the head, both without a walk. The one easy-to-miss step is
// in dequeue: when the last node leaves, head becomes NULL, and tail must
// become NULL too. Otherwise tail still points to the freed node, and the
// next enqueue writes into it (a heap-use-after-free under ASan).

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node {
    int value;
    struct node *next;
};

struct queue {
    struct node *head;
    struct node *tail;
    size_t count;
};

// Adds value at the back. Returns false, and changes nothing, when there
// is not enough memory.
bool enqueue(struct queue *q, int value) {
    struct node *n = malloc(sizeof *n);
    if (n == NULL) {
        return false;
    }
    n->value = value;
    n->next = NULL;

    if (q->tail == NULL) {
        q->head = n;
    } else {
        q->tail->next = n;
    }
    q->tail = n;
    q->count++;
    return true;
}

// Takes the value at the front and stores it in *value. Returns false
// when the queue is empty.
bool dequeue(struct queue *q, int *value) {
    struct node *first = q->head;
    if (first == NULL) {
        return false;
    }
    *value = first->value;
    q->head = first->next;
    if (q->head == NULL) {
        q->tail = NULL;
    }
    free(first);
    q->count--;
    return true;
}

void queue_free(struct queue *q) {
    struct node *n = q->head;
    while (n != NULL) {
        struct node *next = n->next;
        free(n);
        n = next;
    }
    q->head = NULL;
    q->tail = NULL;
    q->count = 0;
}

int main(void) {
    struct queue waiting = {.head = NULL, .tail = NULL, .count = 0};
    char line[50] = "";
    int value = 0;

    while (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        if (strcmp(line, "next") == 0) {
            if (dequeue(&waiting, &value)) {
                printf("Serving %d\n", value);
            } else {
                puts("Queue is empty.");
            }
        } else if (sscanf(line, "%d", &value) == 1) {
            if (!enqueue(&waiting, value)) {
                puts("Not enough memory.");
                queue_free(&waiting);
                return 1;
            }
        }
    }

    printf("Left in queue (%zu):", waiting.count);
    for (const struct node *n = waiting.head; n != NULL; n = n->next) {
        printf(" %d", n->value);
    }
    printf("\n");

    queue_free(&waiting);
    return 0;
}
```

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

Without the `q->tail = NULL;` line, the run stops at the `7` with a
report that starts:

    ==266185==ERROR: AddressSanitizer: heap-use-after-free on address 0x75993bde0058 at pc 0x64661a33e512 bp 0x7ffc6acde450 sp 0x7ffc6acde440
    WRITE of size 8 at 0x75993bde0058 thread T0
        #0 0x64661a33e511 in enqueue exercises/34/homework/05-queue.c:38

A `WRITE of size 8` in `enqueue`: `q->tail->next = n;` into the node
that `dequeue` freed.

**Common mistakes.**

- Enqueueing at the head and dequeueing at the tail. It is a queue, but
  every dequeue walks the list to find the node before the tail.
- Forgetting `count` in one of the functions. The count printed at the
  end then disagrees with the values printed after it.
- Freeing the remaining nodes but not resetting `head`, `tail` and
  `count` in `queue_free`. It works here, because the queue is not used
  again, but a queue that is freed and then reused would point at
  freed nodes.

## Done?

You can now build a linked list on the heap, walk it, add at the front,
at the end and in order, find and remove nodes with all their edge
cases, free it without a use after free, and choose between a list and
a growable array. The next chapter,
[Designing a small module](35-designing-a-module.html), puts a data
structure like these behind a header, so the rest of a program uses it
only through its functions.
