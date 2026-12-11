# 32. Structs and pointers

Chapter 31 passed structs to functions by value: each call copies the
whole struct, and a function that wants to change the caller's struct
has to return a new one. Chapter 26 had the answer for `int`: pass the
address. The same works for structs, and it opens the rest of Part 6
to them: structs on the heap, structs that own heap memory, and the
growable list of Chapter 29 as one value.

This chapter covers:

1. Pointers to structs, and the `->` operator.
2. Functions that change a struct through a pointer, and `const`
   pointers for functions that only read.
3. Structs on the heap.
4. Structs with pointer members, and who frees what.
5. The growable list as a struct.
6. Returning a struct by value or a pointer to a heap struct.
7. A struct that points to another struct of its own type.

The examples are in `exercises/32/`.

## A pointer to a struct

`&hero` is the address of a struct, and its type is
`struct player *`. This is `exercises/32/01-arrow.c`:

```c
// Chapter 32 example: a pointer to a struct. (*p).hp reads a member
// through the pointer; p->hp is the short way to write the same thing.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o arrow exercises/32/01-arrow.c
// Run:     ./arrow

#include <stdio.h>

struct player {
    char name[20];
    int hp;
    int level;
};

int main(void) {
    struct player hero = {.name = "Keiko", .hp = 30, .level = 2};
    struct player *p = &hero;

    printf("address of hero: %p\n", (void *) &hero);
    printf("value of p:      %p\n", (void *) p);

    printf("(*p).hp = %d\n", (*p).hp);
    printf("p->hp   = %d\n", p->hp);

    p->hp -= 8;
    p->level++;
    printf("%s: %d HP, level %d\n", hero.name, hero.hp, hero.level);
    return 0;
}
```

Output (the addresses differ from run to run):

    address of hero: 0x7ffe79c8d8e0
    value of p:      0x7ffe79c8d8e0
    (*p).hp = 30
    p->hp   = 30
    Keiko: 22 HP, level 3

- **`struct player *p = &hero;`** is a pointer like those of
  Chapter 26: it holds the address of `hero`, and `*p` is `hero`
  itself.
- **`(*p).hp`** is the member `hp` of the struct that `p` points to.
  The brackets are needed. `.` binds more tightly than `*`, so `*p.hp`
  means `*(p.hp)`: the member `hp` of `p`, which is a pointer and has
  no members. GCC says so and suggests the fix:

      exercises/32/01-arrow.c: In function 'main':
      exercises/32/01-arrow.c:21:32: error: 'p' is a pointer; did you mean to use '->'?
         21 |     printf("*p.hp   = %d\n", *p.hp);
            |                                ^
            |                                ->

- **`p->hp`** means exactly `(*p).hp`. The **arrow** operator `->`,
  a minus sign and a greater-than sign, is how C programs always write
  it. The rule is short: `.` after a struct, `->` after a pointer to a
  struct. `p.hp` gives the same error as `*p.hp`.
- **`p->hp -= 8;`** and **`p->level++;`** change `hero` through the
  pointer. `->` binds more tightly than `++`, so `p->level++` adds 1 to
  the level, not to `p`. That is different from `*count++` in
  Chapter 29, where the brackets were needed.

Members of members chain as before: with a pointer to the
`struct student` of Chapter 31, `s->born.year` is the year (`->` for
the pointer, then `.` for the struct `born`), and `s->scores[1]` the
second score.

## Functions that change a struct

A function that receives `struct player *` can change the caller's
player, the same way `read_in_range` stored a result through an
`int *` in Chapter 26. This is `exercises/32/02-update.c`:

```c
// Chapter 32 example: functions that receive a pointer to a struct.
// player_heal and player_hit change the caller's player through
// struct player *; player_print only reads, so it takes
// const struct player *. No struct is copied in any of the calls.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o update exercises/32/02-update.c
// Run:     ./update

#include <stdio.h>

struct player {
    char name[20];
    int hp;
    int max_hp;
    int level;
};

void player_print(const struct player *p) {
    printf("%-8s HP %2d/%2d  level %d\n", p->name, p->hp, p->max_hp, p->level);
}

// Adds amount to the hit points, but not above max_hp.
void player_heal(struct player *p, int amount) {
    p->hp += amount;
    if (p->hp > p->max_hp) {
        p->hp = p->max_hp;
    }
}

// Takes damage away from the hit points, but not below 0.
void player_hit(struct player *p, int damage) {
    p->hp -= damage;
    if (p->hp < 0) {
        p->hp = 0;
    }
}

int main(void) {
    struct player hero = {.name = "Keiko", .hp = 30, .max_hp = 30, .level = 2};

    player_print(&hero);
    player_hit(&hero, 12);
    player_print(&hero);
    player_heal(&hero, 5);
    player_print(&hero);
    player_heal(&hero, 50);
    player_print(&hero);
    player_hit(&hero, 99);
    player_print(&hero);

    printf("sizeof(struct player): %zu, sizeof(struct player *): %zu\n",
           sizeof(struct player), sizeof(struct player *));
    return 0;
}
```

Output:

    Keiko    HP 30/30  level 2
    Keiko    HP 18/30  level 2
    Keiko    HP 23/30  level 2
    Keiko    HP 30/30  level 2
    Keiko    HP  0/30  level 2
    sizeof(struct player): 32, sizeof(struct player *): 8

- **`player_heal(&hero, 5)`** passes the address of `hero`. Inside,
  `p->hp += amount;` changes `hero.hp`. Compare `heal_copy` in
  Chapter 31, which changed only its copy.
- **`player_print(const struct player *p)`** only reads. The `const`
  says that the struct it points to is not changed through `p`, the
  same promise as `const int *` in Chapter 27. A write through it is an
  error; with `p->hp = 0;` added to `player_print`:

      exercises/32/02-update.c: In function 'player_print':
      exercises/32/02-update.c:18:11: error: assignment of member 'hp' in read-only object
         18 |     p->hp = 0;
            |           ^

- **No copies.** Each call passes 8 bytes, the size of a pointer,
  whatever the size of the struct. For this 32-byte struct the
  difference is small. For a struct with an array of a thousand
  `int`s, passing by value copies 4000 bytes on every call, and the
  pointer still 8.
- **The names start with the type**: `player_print`, `player_heal`,
  `player_hit`. This is the module prefix of Chapter 25, and the first
  parameter is always the struct the function works on.

Which to use, from now on:

| The function | Parameter |
|---|---|
| changes the struct | `struct player *p` |
| only reads a large struct, or one that owns memory | `const struct player *p` |
| only reads a small struct of plain values (a point, a date) | `struct point p` is fine |

Most code passes structs by pointer, `const` when it only reads, and
this book does the same from here on, except for small value types like
`struct date`. Passing a pointer has one more requirement: it must
point to a struct. A function that can receive `NULL` must check for it
first.

::: try-this
Write `void player_level_up(struct player *p)` for
`exercises/32/02-update.c`: one level more, `max_hp` 5 higher, and the
hit points back to the new maximum. Call it on `hero` and print.
:::

## Structs on the heap

A struct can live on the heap like any other value. `malloc` needs its
size, and `sizeof *p` gives it, as for an `int` in Chapter 29. This is
`exercises/32/03-heap-struct.c`:

```c
// Chapter 32 example: a struct on the heap. player_new takes the
// memory with malloc(sizeof *p), fills every member and returns the
// pointer; the caller owns the struct and frees it with one free.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o heap-struct exercises/32/03-heap-struct.c
// Run:     ./heap-struct

#include <stdio.h>
#include <stdlib.h>

struct player {
    char name[20];
    int hp;
    int level;
};

// Returns a new player, or NULL. The caller must free it.
struct player *player_new(const char *name, int hp) {
    struct player *p = malloc(sizeof *p);
    if (p == NULL) {
        return NULL;
    }
    snprintf(p->name, sizeof(p->name), "%s", name);
    p->hp = hp;
    p->level = 1;
    return p;
}

void player_print(const struct player *p) {
    printf("%s: %d HP, level %d\n", p->name, p->hp, p->level);
}

int main(void) {
    struct player *team[3] = {NULL};
    const char *names[3] = {"Ana", "Budi", "Keiko"};

    for (size_t i = 0; i < 3; i++) {
        team[i] = player_new(names[i], 20 + 5 * (int) i);
        if (team[i] == NULL) {
            puts("Not enough memory.");
            for (size_t j = 0; j < i; j++) {
                free(team[j]);
            }
            return 1;
        }
    }

    team[1]->level = 4;
    for (size_t i = 0; i < 3; i++) {
        player_print(team[i]);
    }

    for (size_t i = 0; i < 3; i++) {
        free(team[i]);
    }
    return 0;
}
```

Output:

    Ana: 20 HP, level 1
    Budi: 25 HP, level 4
    Keiko: 30 HP, level 1

- **`malloc(sizeof *p)`** takes room for one `struct player`: 28 bytes.
  `sizeof *p` is the size of what `p` points to. Writing `sizeof p`
  by mistake takes 8 bytes, the size of the pointer; GCC warns with
  `allocation of insufficient size` when it can see the mistake, but
  not in every case.
- **`player_new` fills every member** before it returns the pointer.
  The memory from `malloc` is not initialised, so a member that is not
  set holds garbage.
- **`team` is an array of pointers to structs.** `team[1]->level` is
  the level of the second player: `team[1]` is a `struct player *`, so
  `->` follows. Compare an array of structs, `struct player team[3]`,
  where the structs themselves are in the array and the access is
  `team[1].level`.
- **One `free` per `player_new`.** The struct is one block, so freeing
  the pointer frees all its members. If `player_new` fails halfway, the
  players made so far are freed before `return 1;`.

An array of pointers is useful when the structs must stay at the same
address while the list changes, or when they are made one by one as the
program runs. For a fixed number of structs, an array of structs is
simpler.

## Structs that own memory

A `char name[20]` member is part of the struct, but limits the name to
19 characters. A `char *name` member can point to a heap string of any
length. Then the struct contains only the address, and the string is a
separate block that the struct **owns**: whoever frees the struct must
free the string too. This is `exercises/32/04-owned-name.c`:

```c
// Chapter 32 example: a struct with pointer members that own heap
// strings. contact_new makes the struct and a copy of each string;
// contact_free frees the strings first, then the struct that holds
// their addresses.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o owned-name exercises/32/04-owned-name.c
// Run:     ./owned-name

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct contact {
    char *name;         // owned by the contact
    char *email;        // owned by the contact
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

// Frees the strings, then the contact. Accepts NULL.
void contact_free(struct contact *c) {
    if (c == NULL) {
        return;
    }
    free(c->name);
    free(c->email);
    free(c);
}

// Returns a new contact with its own copies of name and email, or NULL.
// The caller must free it with contact_free.
struct contact *contact_new(const char *name, const char *email) {
    struct contact *c = malloc(sizeof *c);
    if (c == NULL) {
        return NULL;
    }
    c->name = copy_string(name);
    c->email = copy_string(email);
    if (c->name == NULL || c->email == NULL) {
        contact_free(c);
        return NULL;
    }
    return c;
}

// Replaces the email with a copy of new_email. Returns false, and keeps
// the old email, when there is not enough memory.
bool contact_set_email(struct contact *c, const char *new_email) {
    char *copy = copy_string(new_email);
    if (copy == NULL) {
        return false;
    }
    free(c->email);
    c->email = copy;
    return true;
}

int main(void) {
    char line[50] = "keiko@example.com";
    struct contact *keiko = contact_new("Keiko", line);
    if (keiko == NULL) {
        puts("Not enough memory.");
        return 1;
    }

    snprintf(line, sizeof line, "%s", "something else");
    printf("%s <%s>\n", keiko->name, keiko->email);

    if (!contact_set_email(keiko, "keiko@example.org")) {
        puts("Not enough memory.");
    }
    printf("%s <%s>\n", keiko->name, keiko->email);

    contact_free(keiko);
    return 0;
}
```

Output:

    Keiko <keiko@example.com>
    Keiko <keiko@example.org>

- **`contact_new` makes three blocks**: the struct and a copy of each
  string, with `copy_string` from Chapter 29. The struct stores copies,
  not the caller's pointers: `main` overwrites `line` after the call,
  and the contact still has its email.
- **Freeing goes from the inside out.** `contact_free` frees
  `c->name` and `c->email` first, then `c`. In the other order, the
  struct is gone when the next line reads `c->name`: a use after free.
  After `free(c)` the addresses of the strings are lost.
- **`contact_free` accepts `NULL`**, like `free`. That makes the error
  path in `contact_new` simple: if one of the copies failed, it is
  `NULL`, `free(NULL)` does nothing, and `contact_free(c)` cleans up
  whatever was made.
- **`contact_set_email`** copies the new text first and frees the old
  one only when the copy succeeded. If it freed first and the copy then
  failed, the contact would point to a freed block.
- **One function frees a contact.** `main` calls `contact_free`, never
  `free(keiko)` directly, which would leak both strings. The comment
  on `contact_new` says which function to use.

::: warn
`=` copies a struct member by member, and for a pointer member that
copies the address, not the string. After `struct contact copy = *keiko;`
both structs point to the same two strings. Freeing both is a double
free; freeing one leaves the other pointing to freed memory. A struct
that owns memory needs a copy function that copies what it owns, like
`contact_new(keiko->name, keiko->email)`.
:::

## The growable list as a struct

Chapter 29 kept the list as three variables and passed three addresses
to every function, one of them an `int **`. As a struct, the three
belong together and travel as one pointer. This is
`exercises/32/05-int-list.c`:

```c
// Chapter 32 example: the growable list of Chapter 29 as one struct.
// The three variables become three members, and every function takes
// one pointer to the list instead of three separate addresses.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o int-list exercises/32/05-int-list.c
// Run:     ./int-list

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

int main(void) {
    struct int_list squares;
    list_init(&squares);

    list_print(&squares);
    for (int n = 1; n <= 9; n++) {
        if (!list_append(&squares, n * n)) {
            puts("Not enough memory.");
            break;
        }
        if (n == 1 || n == 5 || n == 9) {
            list_print(&squares);
        }
    }

    list_free(&squares);
    list_print(&squares);
    return 0;
}
```

Output:

    [] (0 used, capacity 0)
    [1] (1 used, capacity 4)
    [1, 4, 9, 16, 25] (5 used, capacity 8)
    [1, 4, 9, 16, 25, 36, 49, 64, 81] (9 used, capacity 16)
    [] (0 used, capacity 0)

Compare it with `exercises/29/04-list-functions.c`:

- **`list_append(&squares, n * n)`** instead of
  `list_append(&squares, &count, &capacity, n * n)`. A function cannot
  forget one of the three or pass them in the wrong order.
- **No `int **`.** The function changes `list->data`, a member of the
  caller's struct, through the one pointer `list`. `(*data)[*count]`
  becomes `list->data[list->count]`: `->` first, then `[]`.
- **`list_init`** sets the members of an empty list. The struct is on
  the stack in `main`, uninitialised until `list_init(&squares)`;
  `struct int_list squares = {0};` would do the same, because a zero
  pointer member is `NULL`.
- **`list_free`** frees the block and calls `list_init`, so the list is
  empty and usable again, and a second `list_free` does nothing
  harmful. The struct itself is not freed: it is a local variable of
  `main`.
- **`sizeof *bigger`** is the size of one `int`; `bigger` has the
  type of the data.

The struct lives in `main`, and the numbers live on the heap. Only
`data` points to heap memory, so only `data` is freed. This is the
list that the rest of the book uses, and the pattern for any list:
`struct string_list` with `char **items` and `struct word_list` with
an array of structs are in the homework.

## Returning a struct or a pointer

A function that makes a struct can return it in two ways:

```c
struct player make_player(const char *name);     // Chapter 31: a copy
struct player *player_new(const char *name, int hp);    // a heap block
```

| | Return by value | Return a pointer to the heap |
|---|---|---|
| Who frees | nobody: the caller has a copy | the caller, with `free` or a `_free` function |
| Failure | needs another way, such as a `bool` and a pointer parameter | `NULL` |
| Cost | copies the struct | copies 8 bytes, plus a `malloc` |
| The struct's address | changes with every copy | stays the same until freed |

For small structs of plain values, like a date or a rectangle, return
by value: there is nothing to free. When the struct owns memory, is
large, or must stay at one address because other parts of the program
point to it, return a pointer to a heap struct, and say in the comment
who frees it.

Returning the address of a local struct is the mistake of Chapter 26,
and GCC warns about it:

    local.c: In function 'player_new':
    local.c:11:12: warning: function returns address of local variable [-Wreturn-local-addr]
       11 |     return &p;
          |            ^~

A third way is common for structs that live on the stack: the caller
owns the struct and passes its address, and the function fills it.
`list_init(&squares)` is that kind.

## `qsort` with `->`

The compare function of Chapter 31 copied each struct out of its
`const void *`. With `->`, it can read the members where they are:

```c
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
```

A `const void *` converts to `const struct word_count *` without a
cast, the same as the string version of Chapter 28. Nothing is copied,
which matters for large structs. This is the form to use from now on.

## A struct that points to its own kind

A member can be a pointer to the struct type being defined. This is
`exercises/32/06-node.c`:

```c
// Chapter 32 example: a struct with a pointer to its own type. Each
// node holds a value and the address of the next node; the last one
// holds NULL. Chapter 34 builds whole lists from this.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o node exercises/32/06-node.c
// Run:     ./node

#include <stdio.h>

struct node {
    int value;
    struct node *next;
};

int main(void) {
    struct node third = {.value = 30, .next = NULL};
    struct node second = {.value = 20, .next = &third};
    struct node first = {.value = 10, .next = &second};

    for (const struct node *n = &first; n != NULL; n = n->next) {
        printf("%d at %p, next %p\n", n->value, (void *) n, (void *) n->next);
    }
    return 0;
}
```

Output (the addresses differ from run to run):

    10 at 0x7fffd7c307b0, next 0x7fffd7c307a0
    20 at 0x7fffd7c307a0, next 0x7fffd7c30790
    30 at 0x7fffd7c30790, next (nil)

- **`struct node *next;`** is allowed inside `struct node` because it
  is a pointer: the compiler knows the size of a pointer before it
  knows the size of the struct. A member `struct node next;` is not
  allowed, because a node would then have to contain a whole node,
  which contains a whole node, without end:

      exercises/32/06-node.c:11:17: error: field 'next' has incomplete type
         11 |     struct node next;
            |                 ^~~~

- **Each node points to the next one**, and the last holds `NULL`.
  glibc prints a `NULL` pointer as `(nil)`.
- **The loop follows the chain**: start at the first node,
  `n = n->next` moves to the next, and `NULL` ends it. `n` is a
  `const struct node *` because the loop only reads.

The three nodes here are local variables, written out one by one. A
chain like this, with nodes made on the heap as values arrive, is a
**linked list**, and Chapter 34 is about it.

## Homework

Homework files are in `exercises/32/homework/`. Each starter compiles
and runs as it is, except Problem 3, which is the "fix the error"
kind.

::: homework
### Problem 1 — Bank account

Open `exercises/32/homework/01-account.c`. Write `account_print`,
`account_deposit`, `account_withdraw` and `account_transfer`, each
taking pointers to `struct account`. A withdrawal or transfer that the
balance does not cover returns `false` and changes nothing:

    Ana cannot withdraw 700.
    Ana sent 300 to Budi.
    Budi cannot send 900.
    Ana      200
    Budi     500

### Problem 2 — More list functions

Open `exercises/32/homework/02-list-more.c`. Add `list_sum`,
`list_contains` and `list_remove_at` to `struct int_list`:

    [3, 1, 4, 1, 5, 9, 2, 6] (8 used, capacity 8)
    Sum: 31
    Contains 9: 1
    Contains 7: 0
    Removed index 0: 1
    Removed index 99: 0
    [1, 4, 1, 5, 9, 2, 6] (7 used, capacity 8)

### Problem 3 — Fix the monster

Open `exercises/32/homework/03-fix-monster.c`. It has one compile
error and three memory bugs: a wrong size, a leak and a use after
free. Fix the error, then use `-g -fsanitize=address` to find the
rest, one report at a time, until it prints this with no report:

    Slime: 12 HP
    Slime: 5 HP
    Big slime: 5 HP
    Big slime: 0 HP

### Problem 4 — Sorted names

Open `exercises/32/homework/04-name-list.c`. Write
`struct string_list` with `char **items`, and its functions
`string_list_init`, `string_list_append` (which stores a copy) and
`string_list_free`. Read names until the end of input, skip empty
lines, sort them with `qsort` and print them:

    1. Ana
    2. Budi
    3. Keiko
    4. Mei
    5. Rina
    5 names, capacity 8

### Challenge — Word tally

Open `exercises/32/homework/05-word-tally.c`. Count the words of the
input with `struct word_count { char *word; int count; }` in a growable
`struct word_list`, then sort with `qsort` and print every word with
its count. The input and output are in the file. Check it with
AddressSanitizer.
:::

Stuck or finished? Open the
[homework solutions page](32-structs-and-pointers-solutions.html).
