# 32. Structs and pointers — Homework solutions

The `.c` solution files are in `exercises/32/homework/solutions/`.

## Problem 1 — Bank account

**Problem.** Write functions that change accounts through pointers,
and refuse withdrawals the balance does not cover.

**How to think about it.** Every function that changes an account
takes `struct account *`; `account_print` only reads, so it takes
`const struct account *`. `account_withdraw` must check before it
changes anything: if it subtracted first and checked after, a refused
withdrawal would have to undo its change. `account_transfer` is a
withdrawal from one account and a deposit to the other, and the deposit
happens only if the withdrawal succeeded.

**Worked solution.**

```c
// Homework 32, problem 1 -- solution.
//
// Functions that change an account take struct account *, and
// account_print, which only reads, takes const struct account *.
// account_withdraw checks before it changes anything, so a refused
// withdrawal leaves the balance as it was. account_transfer is built
// from the other two: it can only deposit what it could withdraw.

#include <stdbool.h>
#include <stdio.h>

struct account {
    char owner[20];
    int balance;
};

void account_print(const struct account *a) {
    printf("%-6s %5d\n", a->owner, a->balance);
}

void account_deposit(struct account *a, int amount) {
    a->balance += amount;
}

// Takes amount out of the account. Returns false, and changes nothing,
// when the balance is too small.
bool account_withdraw(struct account *a, int amount) {
    if (amount > a->balance) {
        return false;
    }
    a->balance -= amount;
    return true;
}

// Moves amount from one account to the other. Returns false, and
// changes nothing, when from has too little.
bool account_transfer(struct account *from, struct account *to, int amount) {
    if (!account_withdraw(from, amount)) {
        return false;
    }
    account_deposit(to, amount);
    return true;
}

int main(void) {
    struct account ana = {.owner = "Ana", .balance = 500};
    struct account budi = {.owner = "Budi", .balance = 120};

    account_deposit(&budi, 80);
    if (!account_withdraw(&ana, 700)) {
        puts("Ana cannot withdraw 700.");
    }
    if (account_transfer(&ana, &budi, 300)) {
        puts("Ana sent 300 to Budi.");
    }
    if (!account_transfer(&budi, &ana, 900)) {
        puts("Budi cannot send 900.");
    }

    account_print(&ana);
    account_print(&budi);
    return 0;
}
```

    Ana cannot withdraw 700.
    Ana sent 300 to Budi.
    Budi cannot send 900.
    Ana      200
    Budi     500

Budi had 120, got 80 and then 300, so he has 500 and cannot send 900.
`account_transfer` passes its pointers on unchanged: `from` is already
a `struct account *`, so the call is `account_withdraw(from, amount)`,
without `&`.

**Common mistakes.**

- `account_withdraw(&from, amount)` inside `account_transfer`. `from`
  is already a pointer; `&from` is a `struct account **`, and GCC
  reports `incompatible pointer type`.
- `a.balance` instead of `a->balance`. GCC says
  `'a' is a pointer; did you mean to use '->'?`.
- Depositing first in `account_transfer`, then withdrawing. When the
  withdrawal fails, the money has been created.

## Problem 2 — More list functions

**Problem.** Add a sum, a search and a removal to `struct int_list`.

**How to think about it.** These are the array functions of Chapter 23,
with `list->data` and `list->count` in place of an array and a count
parameter. The two that only read take `const struct int_list *`.
`list_remove_at` is Chapter 23's `remove_at`: check the index, move
every later element one place forward, and make the count one smaller.
It changes the list, so it takes `struct int_list *`, and it returns a
`bool` instead of the new count, because the count is in the struct.

**Worked solution.**

```c
// Homework 32, problem 2 -- solution.
//
// list_sum and list_contains only read, so they take a const pointer.
// list_remove_at is remove_at from Chapter 23 on the struct: check the
// index first, move every later element one place forward, and make
// the count one smaller. The capacity stays; the block does not shrink.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct int_list {
    int *data;
    size_t count;
    size_t capacity;
};

// Makes the list empty. Call once before the first list_append.
void list_init(struct int_list *list) {
    list->data = NULL;
    list->count = 0;
    list->capacity = 0;
}

// Adds value at the end, growing the block when it is full. Returns
// false, and changes nothing, when there is not enough memory.
bool list_append(struct int_list *list, int value) {
    if (list->count == list->capacity) {
        size_t new_capacity = 4;
        if (list->capacity > 0) {
            new_capacity = list->capacity * 2;
        }
        int *bigger = realloc(list->data, new_capacity * sizeof *bigger);
        if (bigger == NULL) {
            return false;
        }
        list->data = bigger;
        list->capacity = new_capacity;
    }
    list->data[list->count] = value;
    list->count++;
    return true;
}

void list_print(const struct int_list *list) {
    printf("[");
    for (size_t i = 0; i < list->count; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("%d", list->data[i]);
    }
    printf("] (%zu used, capacity %zu)\n", list->count, list->capacity);
}

// Frees the block and makes the list empty again.
void list_free(struct int_list *list) {
    free(list->data);
    list_init(list);
}

long long list_sum(const struct int_list *list) {
    long long total = 0;
    for (size_t i = 0; i < list->count; i++) {
        total += list->data[i];
    }
    return total;
}

bool list_contains(const struct int_list *list, int value) {
    for (size_t i = 0; i < list->count; i++) {
        if (list->data[i] == value) {
            return true;
        }
    }
    return false;
}

// Removes the element at index. Returns false, and changes nothing,
// when index is not in the list.
bool list_remove_at(struct int_list *list, size_t index) {
    if (index >= list->count) {
        return false;
    }
    for (size_t i = index; i + 1 < list->count; i++) {
        list->data[i] = list->data[i + 1];
    }
    list->count--;
    return true;
}

int main(void) {
    const int DIGITS[8] = {3, 1, 4, 1, 5, 9, 2, 6};
    struct int_list list;
    list_init(&list);
    for (size_t i = 0; i < 8; i++) {
        if (!list_append(&list, DIGITS[i])) {
            puts("Not enough memory.");
            list_free(&list);
            return 1;
        }
    }
    list_print(&list);

    printf("Sum: %lld\n", list_sum(&list));
    bool has_9 = list_contains(&list, 9);
    bool has_7 = list_contains(&list, 7);
    printf("Contains 9: %d\n", has_9);
    printf("Contains 7: %d\n", has_7);

    bool removed = list_remove_at(&list, 0);
    printf("Removed index 0: %d\n", removed);
    removed = list_remove_at(&list, 99);
    printf("Removed index 99: %d\n", removed);
    list_print(&list);

    list_free(&list);
    return 0;
}
```

    [3, 1, 4, 1, 5, 9, 2, 6] (8 used, capacity 8)
    Sum: 31
    Contains 9: 1
    Contains 7: 0
    Removed index 0: 1
    Removed index 99: 0
    [1, 4, 1, 5, 9, 2, 6] (7 used, capacity 8)

The loop condition `i + 1 < list->count` reads `data[i + 1]` only while
it is in the list. Written as `i < list->count - 1`, it would break for
an empty list, where `0 - 1` on a `size_t` is the largest value; the
index check already stops that case here, but the `+ 1` form is safe
everywhere. The capacity stays 8 after the removal: the list keeps its
block for the next append.

**Common mistakes.**

- `index < 0` as the check. A `size_t` is never negative; the check is
  `index >= list->count`.
- Forgetting `list->count--;`. The last element then appears twice.
- `list_sum(list)` in `main`, where `list` is a struct, not a pointer.
  The call needs `&list`.

## Problem 3 — Fix the monster

**Problem.** Fix one compile error and three memory bugs in a struct
with a heap string.

**How to think about it.** Compile first:

    exercises/32/homework/03-fix-monster.c: In function 'monster_new':
    exercises/32/homework/03-fix-monster.c:39:25: warning: allocation of insufficient size '8' for type 'struct monster' with size '16' [-Walloc-size]
       39 |     struct monster *m = malloc(sizeof m);
          |                         ^~~~~~
    exercises/32/homework/03-fix-monster.c: In function 'monster_print':
    exercises/32/homework/03-fix-monster.c:51:37: error: 'm' is a pointer; did you mean to use '->'?
       51 |     printf("%s: %d HP\n", m->name, m.hp);
          |                                     ^
          |                                     ->

The error is `m.hp`. The warning already points at the first memory
bug. After `m->hp`, the program compiles with two warnings: the same
size warning and `pointer 'm' used after 'free'` in `monster_free`.
Run it anyway, to see how AddressSanitizer reports each one (trimmed):

    =================================================================
    ==264236==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x6f5d909e0018 at pc 0x653848ec53f9 bp 0x7fffc649b890 sp 0x7fffc649b880
    WRITE of size 4 at 0x6f5d909e0018 thread T0
        #0 0x653848ec53f8 in monster_new exercises/32/homework/03-fix-monster.c:48
        #1 0x653848ec55da in main exercises/32/homework/03-fix-monster.c:81
        ...
    0x6f5d909e0018 is located 0 bytes after 8-byte region [0x6f5d909e0010,0x6f5d909e0018)
    allocated by thread T0 here:
        #0 0x733d91b2b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x653848ec535d in monster_new exercises/32/homework/03-fix-monster.c:39
        ...
    SUMMARY: AddressSanitizer: heap-buffer-overflow exercises/32/homework/03-fix-monster.c:48 in monster_new

Line 48 is `m->hp = hp;`, a 4-byte write right after an 8-byte block:
the block has room for `name` (a pointer) and nothing else. With
`malloc(sizeof *m)`, the next run stops in `monster_free`:

    ==264270==ERROR: AddressSanitizer: heap-use-after-free on address 0x798aa8fe0010 at pc 0x55c64a7635a9 bp 0x7ffe20917920 sp 0x7ffe20917910
    READ of size 8 at 0x798aa8fe0010 thread T0
        #0 0x55c64a7635a8 in monster_free exercises/32/homework/03-fix-monster.c:77
        #1 0x55c64a763688 in main exercises/32/homework/03-fix-monster.c:97
        ...
    0x798aa8fe0010 is located 0 bytes inside of 16-byte region [0x798aa8fe0010,0x798aa8fe0020)
    freed by thread T0 here:
        #0 0x7d6aaa12a3ff in free ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:51
        #1 0x55c64a763587 in monster_free exercises/32/homework/03-fix-monster.c:76
        ...

A read of 8 bytes, a pointer, at the start of the 16-byte struct: that
is `m->name`, read after `free(m)` on the line before. With the two
`free` calls swapped, the output is right, and the last report is a
leak:

    Slime: 12 HP
    Slime: 5 HP
    Big slime: 5 HP
    Big slime: 0 HP

    =================================================================
    ==264279==ERROR: LeakSanitizer: detected memory leaks

    Direct leak of 6 byte(s) in 1 object(s) allocated from:
        #0 0x797b0e92b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x60ae2da0d318 in copy_string exercises/32/homework/03-fix-monster.c:29
        #2 0x60ae2da0d37e in monster_new exercises/32/homework/03-fix-monster.c:43
        #3 0x60ae2da0d5da in main exercises/32/homework/03-fix-monster.c:81
        ...
    SUMMARY: AddressSanitizer: 6 byte(s) leaked in 1 allocation(s).

6 bytes is `"Slime"` and its `'\0'`, the first name. It was copied in
`monster_new` and never freed. `monster_free` frees the name the
monster has at the end, `"Big slime"`, so the old one was lost
earlier: in `monster_rename`, which overwrote `m->name` without
freeing it.

**Worked solution.**

```c
// Homework 32, problem 3 -- solution.
//
// 1. m is a pointer, so its members are reached with ->: m->hp.
// 2. malloc(sizeof m) took the size of the pointer, 8 bytes, for a
//    16-byte struct. sizeof *m is the size of what m points to.
// 3. monster_rename lost the old name. It frees the old string after
//    the copy succeeded, then stores the new one.
// 4. monster_free read m->name after free(m). The strings go first,
//    then the struct that holds their addresses.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct monster {
    char *name;         // owned by the monster
    int hp;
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

// Returns a new monster, or NULL. The caller must free it with
// monster_free.
struct monster *monster_new(const char *name, int hp) {
    struct monster *m = malloc(sizeof *m);
    if (m == NULL) {
        return NULL;
    }
    m->name = copy_string(name);
    if (m->name == NULL) {
        free(m);
        return NULL;
    }
    m->hp = hp;
    return m;
}

void monster_print(const struct monster *m) {
    printf("%s: %d HP\n", m->name, m->hp);
}

// Replaces the name with a copy of new_name. Returns false, and keeps
// the old name, when there is not enough memory.
bool monster_rename(struct monster *m, const char *new_name) {
    char *copy = copy_string(new_name);
    if (copy == NULL) {
        return false;
    }
    free(m->name);
    m->name = copy;
    return true;
}

// Takes damage away from the hit points, but not below 0.
void monster_hit(struct monster *m, int damage) {
    m->hp -= damage;
    if (m->hp < 0) {
        m->hp = 0;
    }
}

void monster_free(struct monster *m) {
    free(m->name);
    free(m);
}

int main(void) {
    struct monster *slime = monster_new("Slime", 12);
    if (slime == NULL) {
        puts("Not enough memory.");
        return 1;
    }

    monster_print(slime);
    monster_hit(slime, 7);
    monster_print(slime);
    if (!monster_rename(slime, "Big slime")) {
        puts("Not enough memory.");
    }
    monster_print(slime);
    monster_hit(slime, 7);
    monster_print(slime);

    monster_free(slime);
    return 0;
}
```

    Slime: 12 HP
    Slime: 5 HP
    Big slime: 5 HP
    Big slime: 0 HP

and no report. The four fixes:

1. **`m->hp`** in `monster_print`: `m` is a pointer.
2. **`malloc(sizeof *m)`**: the size of the struct, 16 bytes, not of
   the pointer.
3. **`free(m->name);` in `monster_rename`**, after the copy succeeded
   and before the new pointer is stored.
4. **`monster_free` frees the name first**, then the struct.

**Common mistakes.**

- Fixing only what GCC reports. The leak has no warning; only the ASan
  run shows it.
- Freeing the old name before copying the new one in
  `monster_rename`. If the copy fails, the monster's name points to a
  freed block.
- `malloc(sizeof(struct monster *))`. Spelled out, it is the same
  mistake: the size of a pointer.

## Problem 4 — Sorted names

**Problem.** A growable list of strings, with an owner for every
string.

**How to think about it.** `struct string_list` is `struct int_list`
with `char *` elements: `char **items`, and one element is
`sizeof *bigger`, the size of a pointer. The `fgets` buffer is reused
for every line, so the list must store a copy, which makes the list
the owner of every string in it. `string_list_free` frees each string
and then the array, as the challenge of Chapter 29 did.

**Worked solution.**

```c
// Homework 32, problem 4 -- solution.
//
// struct string_list is int_list with char * elements: one element is
// sizeof *list->items, the size of a pointer. string_list_append stores
// a copy of the text, so the list owns every string in it and the
// fgets buffer can be reused. string_list_free frees the strings, then
// the array of their addresses. qsort sorts the pointers, as in
// Chapter 28.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct string_list {
    char **items;
    size_t count;
    size_t capacity;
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

void string_list_init(struct string_list *list) {
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}

// Adds a copy of text at the end. Returns false, and changes nothing,
// when there is not enough memory.
bool string_list_append(struct string_list *list, const char *text) {
    if (list->count == list->capacity) {
        size_t new_capacity = 4;
        if (list->capacity > 0) {
            new_capacity = list->capacity * 2;
        }
        char **bigger = realloc(list->items, new_capacity * sizeof *bigger);
        if (bigger == NULL) {
            return false;
        }
        list->items = bigger;
        list->capacity = new_capacity;
    }
    char *copy = copy_string(text);
    if (copy == NULL) {
        return false;
    }
    list->items[list->count] = copy;
    list->count++;
    return true;
}

// Frees every string, then the array, and makes the list empty again.
void string_list_free(struct string_list *list) {
    for (size_t i = 0; i < list->count; i++) {
        free(list->items[i]);
    }
    free(list->items);
    string_list_init(list);
}

int compare_strings(const void *a, const void *b) {
    const char *const *left = a;
    const char *const *right = b;
    return strcmp(*left, *right);
}

int main(void) {
    struct string_list names;
    string_list_init(&names);
    char line[50] = "";

    while (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        if (line[0] == '\0') {
            continue;
        }
        if (!string_list_append(&names, line)) {
            puts("Not enough memory.");
            break;
        }
    }

    qsort(names.items, names.count, sizeof(names.items[0]), compare_strings);
    for (size_t i = 0; i < names.count; i++) {
        printf("%zu. %s\n", i + 1, names.items[i]);
    }
    printf("%zu names, capacity %zu\n", names.count, names.capacity);

    string_list_free(&names);
    return 0;
}
```

With the input `Mei`, `Budi`, an empty line, `Keiko`, `Ana`, `Rina`:

    1. Ana
    2. Budi
    3. Keiko
    4. Mei
    5. Rina
    5 names, capacity 8

`qsort` gets `names.items`, the array of pointers, and moves pointers;
the strings stay where they are. The compare function receives the
address of an element, a pointer to a `char *`, so it is
`const char *const *` as in Chapter 28. `names` is a struct in `main`,
so the members are `names.items` and `names.count`, with `.`; inside
the functions they are `list->items`, with `->`.

In `string_list_append`, the array grows before the copy is made. If
the copy then fails, the array is larger but nothing else changed, so
"changes nothing" still holds for the contents.

**Common mistakes.**

- `list->items[list->count] = (char *) text;` without a copy. Every
  element points to `line`, and all names print as the last one.
- `free(list->items);` alone in `string_list_free`. Every name leaks.
- `sizeof **bigger` as the element size. That is the size of a `char`,
  1 byte, and the array is 8 times too small.

## Challenge — Word tally

**Problem.** Count words with an array of structs that grows, and sort
it with `qsort`.

**How to think about it.** Project 5 needed two parallel arrays and did
the growing in `main`, because a function would have needed `char ***`
to change `words`. With a struct, the list is one value:
`struct word_list` holds a pointer to an array of
`struct word_count`, plus the count and capacity. `word_list_add` gets
a pointer to the list and can grow it.

The ownership rule decides the shape of `word_list_add`. The word comes
from `lower_copy`, a new block. If it is already in the list, the copy
is not needed and is freed. If it is new, the list keeps it. Either way
the caller hands the word over and never frees it itself, so the
function frees it on failure too.

**Worked solution.**

```c
// Homework 32, challenge -- solution.
//
// One struct word_count per different word, in one growable array
// inside struct word_list. word_list_add receives a pointer to the
// list, so it can grow the array itself; no char *** is needed. The
// list owns every word: word_list_add stores the copy it is given only
// for a new word, and frees it otherwise. qsort sorts the structs, so a
// word and its count always move together.

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct word_count {
    char *word;         // owned by the list
    int count;
};

struct word_list {
    struct word_count *entries;
    size_t count;
    size_t capacity;
};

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

// Returns a new lower-case copy of the length characters at start, or
// NULL. The caller must free it.
char *lower_copy(const char *start, size_t length) {
    char *word = malloc(length + 1);
    if (word == NULL) {
        return NULL;
    }
    for (size_t i = 0; i < length; i++) {
        word[i] = (char) tolower(start[i]);
    }
    word[length] = '\0';
    return word;
}

void word_list_init(struct word_list *list) {
    list->entries = NULL;
    list->count = 0;
    list->capacity = 0;
}

// Counts word. If it is already in the list, its count goes up and word
// is freed; otherwise the list takes word over with count 1. Returns
// false when there is not enough memory; word is freed then too.
bool word_list_add(struct word_list *list, char *word) {
    for (size_t i = 0; i < list->count; i++) {
        if (strcmp(list->entries[i].word, word) == 0) {
            list->entries[i].count++;
            free(word);
            return true;
        }
    }

    if (list->count == list->capacity) {
        size_t new_capacity = 8;
        if (list->capacity > 0) {
            new_capacity = list->capacity * 2;
        }
        struct word_count *bigger = realloc(list->entries, new_capacity * sizeof *bigger);
        if (bigger == NULL) {
            free(word);
            return false;
        }
        list->entries = bigger;
        list->capacity = new_capacity;
    }
    list->entries[list->count].word = word;
    list->entries[list->count].count = 1;
    list->count++;
    return true;
}

// Frees every word, then the array, and makes the list empty again.
void word_list_free(struct word_list *list) {
    for (size_t i = 0; i < list->count; i++) {
        free(list->entries[i].word);
    }
    free(list->entries);
    word_list_init(list);
}

// Highest count first; equal counts in alphabetical order.
int compare_word_counts(const void *a, const void *b) {
    const struct word_count *left = a;
    const struct word_count *right = b;
    if (left->count > right->count) {
        return -1;
    }
    if (left->count < right->count) {
        return 1;
    }
    return strcmp(left->word, right->word);
}

int main(void) {
    struct word_list words;
    word_list_init(&words);

    while (true) {
        char *line = read_line();
        if (line == NULL) {
            break;
        }
        const char *p = line;
        while (*p != '\0') {
            bool is_letter = isalpha(*p);
            if (!is_letter) {
                p++;
                continue;
            }
            const char *start = p;
            while (isalpha(*p)) {
                p++;
            }
            char *word = lower_copy(start, (size_t) (p - start));
            if (word == NULL || !word_list_add(&words, word)) {
                puts("Not enough memory.");
                free(line);
                word_list_free(&words);
                return 1;
            }
        }
        free(line);
    }

    qsort(words.entries, words.count, sizeof(words.entries[0]), compare_word_counts);
    for (size_t i = 0; i < words.count; i++) {
        printf("%-8s %d\n", words.entries[i].word, words.entries[i].count);
    }
    printf("%zu different words\n", words.count);

    word_list_free(&words);
    return 0;
}
```

With the input from the starter:

    The cat and the dog.
    The dog saw a cat, and the cat ran!
    A bird? The END.
    the      5
    cat      3
    a        2
    and      2
    dog      2
    bird     1
    end      1
    ran      1
    saw      1
    9 different words

The three input lines are shown as typed, before Ctrl+D. Compiled with
`-g -fsanitize=address`, the run ends with no report, also for an
empty input and for a line with no letters.

- **`list->entries[i].count++`**: `list->entries` is the array,
  `[i]` one struct in it, `.count` its member. `->` for the pointer to
  the list, `.` for the struct in the array.
- **`realloc(list->entries, new_capacity * sizeof *bigger)`**: one
  element is a whole `struct word_count`, 16 bytes (a pointer and an
  `int`, with padding).
- **`compare_word_counts`** uses `->` on `const struct word_count *`,
  without copying.
- **`word_list_free`** frees each word, then the array of structs.

**Common mistakes.**

- Freeing the word in `main` after `word_list_add`. When it was new,
  the list now holds a freed pointer, and the next `strcmp` reads it.
- Not freeing the word when it is already in the list. ASan reports
  one leak per repeated word, as in project 5.
- `qsort(words.entries, words.count, sizeof(struct word_count *), ...)`.
  The elements are structs, not pointers; `sizeof(words.entries[0])`
  is the safe way to write it.

## Done?

You can now reach struct members through pointers with `->`, write
functions that change a struct or only read it through a `const`
pointer, put structs on the heap, give a struct heap memory of its own
and free it in the right order, and keep a growable list in one
struct. The next chapter, **enum, typedef and union**, gives types
short names, gives names to sets of constants, and shows a struct
whose members share memory.
