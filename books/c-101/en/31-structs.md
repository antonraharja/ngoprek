# 31. Structs

A player in a game has a name, hit points and a level. So far each of
those was its own variable, and a list of players was one array per
field: the parallel arrays of Chapter 23, which only your care keeps in
step. Project 4 kept its rooms that way, and project 5 its words and
counts, which is why `qsort` could not sort them.

A **struct** puts several values of different types into one value
with one name. This chapter covers:

1. Defining a struct type and declaring variables of it.
2. Giving a struct its first values, and reading and changing members
   with `.`.
3. Copying a whole struct with `=`.
4. Structs that hold arrays and other structs, and arrays of structs.
5. Passing structs to functions and returning them.
6. Comparing structs, and their size.
7. Sorting an array of structs with `qsort`.

The examples are in `exercises/31/`.

## Defining a struct type

This is `exercises/31/01-player.c`:

```c
// Chapter 31 example: a struct type, struct player, that keeps a name,
// hit points and a level together. Three ways to give a struct its
// first values, and the . operator to read and change one member.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o player exercises/31/01-player.c
// Run:     ./player

#include <stdio.h>

struct player {
    char name[20];
    int hp;
    int level;
};

int main(void) {
    struct player hero = {"Keiko", 30, 2};      // in member order
    struct player rival = {.level = 3, .name = "Budi", .hp = 25};
    struct player empty = {0};                  // every member 0

    printf("%s: %d HP, level %d\n", hero.name, hero.hp, hero.level);
    printf("%s: %d HP, level %d\n", rival.name, rival.hp, rival.level);
    printf("\"%s\": %d HP, level %d\n", empty.name, empty.hp, empty.level);

    hero.hp -= 12;
    rival.level++;
    printf("%s now has %d HP; %s is level %d\n", hero.name, hero.hp, rival.name, rival.level);
    return 0;
}
```

Output:

    Keiko: 30 HP, level 2
    Budi: 25 HP, level 3
    "": 0 HP, level 0
    Keiko now has 18 HP; Budi is level 4

The definition at the top:

```c
struct player {
    char name[20];
    int hp;
    int level;
};
```

- **It creates a type, not a variable.** No memory is set aside yet.
  It says that a value of type `struct player` is made of a `char`
  array of 20, an `int` and another `int`, in that order. The parts are
  called **members** (some books say fields).
- **The name of the type is `struct player`**, both words. `player` on
  its own is a **tag**, not a type, so a variable is declared as
  `struct player hero;`. Chapter 33 shows `typedef`, which gives the
  type a one-word name; until then every declaration writes `struct`.
- **The definition ends with `;`** after the closing brace, unlike a
  function. This is the most common typo with structs.
- **It goes above the functions that use it**, usually right after the
  `#include` lines. A struct type that several `.c` files use goes into
  a header, and that is why headers have include guards (Chapter 25):
  the same struct definition may appear only once in a file.

Each member has a type of its own, and member names only need to be
different inside one struct: two struct types can both have a member
called `name`.

Leaving out the `;` after the definition gives an error on the next
line, because the compiler is still reading the struct:

    exercises/31/01-player.c:15:1: error: expected ';', identifier or '(' before 'int'
       15 | int main(void) {
          | ^~~

Writing `player` without `struct` is also an error, and GCC says what
is missing:

    exercises/31/01-player.c: In function 'main':
    exercises/31/01-player.c:18:5: error: unknown type name 'player'; use 'struct' keyword to refer to the type
       18 |     player empty = {0};
          |     ^~~~~~
          |     struct 

(Several more errors follow from that one, for every use of `empty`.
Fix the first and compile again, as in Chapter 10.)

## First values

A struct is initialised with a list in braces, like an array. There are
three forms:

- **Positional**: `{"Keiko", 30, 2}` gives the values in the order of
  the members: `name`, `hp`, `level`.
- **Designated**: `{.level = 3, .name = "Budi", .hp = 25}` names each
  member with a `.`. The order does not matter, and the code says which
  value is which. This book uses this form from here on.
- **`{0}`**: every member is zero. For a `char` array that is an empty
  string.

Members that the list leaves out are set to zero, in every form. With
designated initialisers that is quiet and intended:
`{.name = "Ana"}` is a player with 0 HP at level 0. With the positional
form, `-Wextra` warns, because a forgotten value is a likely mistake.
With `{"Keiko", 30}`:

    exercises/31/01-player.c: In function 'main':
    exercises/31/01-player.c:16:12: warning: missing initializer for field 'level' of 'struct player' [-Wmissing-field-initializers]
       16 |     struct player hero = {"Keiko", 30};
          |            ^~~~~~
    exercises/31/01-player.c:12:9: note: 'level' declared here
       12 |     int level;
          |         ^~~~~

A struct declared with no list at all, `struct player hero;`, is like
any uninitialised local variable: its members hold whatever was in
memory before (Chapter 11). Give every struct a list, if only `{0}`.

## Reading and changing members

`hero.name`, `hero.hp` and `hero.level` are the members of `hero`. The
`.` is the **member access** operator: on its left a struct value, on
its right a member name. The result is a variable of the member's type
and can be used wherever such a variable can:

- `hero.hp -= 12;` changes one `int`. The other members stay as they
  are.
- `rival.level++;` adds 1 to the level. `.` binds more tightly than
  `++`, so this changes `rival.level`, not `rival`.
- `hero.name` is a `char` array, so it is passed to `printf` with `%s`
  like any other.

Because `name` is an array, the rules of Chapter 22 apply to it: it
cannot be assigned with `=`. `original.name = "Mei";` gives:

    exercises/31/02-copy.c: In function 'main':
    exercises/31/02-copy.c:20:19: error: assignment to expression with array type
       20 |     original.name = "Mei";
          |                   ^

New text goes into a `char` array member with `snprintf`, as into any
other `char` array:

```c
snprintf(hero.name, sizeof(hero.name), "%s", "Mei");
```

`sizeof(hero.name)` is 20, the size of the member.

::: try-this
In `exercises/31/01-player.c`, add a fourth player with
`{.name = "Ana", .level = 5}` and print it. What is its HP? Then
change it to the positional form `{"Ana", 5}`. Which warning appears,
and which member did the 5 go into?
:::

## Copying a struct with `=`

Arrays cannot be assigned (Chapter 22). Structs can, even when they
contain arrays: `=` copies every member, byte for byte. This is
`exercises/31/02-copy.c`:

```c
// Chapter 31 example: = copies a whole struct, every member, including
// the char array inside it. The copy and the original are separate
// values afterwards.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o copy exercises/31/02-copy.c
// Run:     ./copy

#include <stdio.h>

struct player {
    char name[20];
    int hp;
    int level;
};

int main(void) {
    struct player original = {.name = "Keiko", .hp = 30, .level = 2};
    struct player saved = original;             // copies all 28 bytes

    original.hp = 5;
    original.name[0] = 'M';

    printf("original: %s, %d HP\n", original.name, original.hp);
    printf("saved:    %s, %d HP\n", saved.name, saved.hp);

    original = saved;                           // restore everything
    printf("restored: %s, %d HP\n", original.name, original.hp);
    return 0;
}
```

Output:

    original: Meiko, 5 HP
    saved:    Keiko, 30 HP
    restored: Keiko, 30 HP

- **`saved` is a copy**, not a second name for `original`. Changing
  `original.hp` and the first letter of `original.name` leaves `saved`
  as it was. The whole `name` array was copied, all 20 `char`s.
- **`original = saved;`** puts every member back in one statement. With
  parallel arrays, that would be one assignment per array and a
  `snprintf` for the name.
- **`original.name[0]`** is element 0 of the member array: `.` first,
  then `[]`, from left to right.

Only `=` works on a whole struct. Arithmetic, `==` and `printf` work on
members.

## Structs inside structs

A member can be of any type, including an array and another struct
type, defined before it. This is `exercises/31/03-nested.c`:

```c
// Chapter 31 example: a struct that holds an array and another struct.
// Member access chains from left to right: s.born.year, s.scores[1].
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o nested exercises/31/03-nested.c
// Run:     ./nested

#include <stdio.h>

struct date {
    int year;
    int month;
    int day;
};

struct student {
    char name[20];
    struct date born;
    int scores[3];
};

int main(void) {
    struct student ana = {
        .name = "Ana",
        .born = {.year = 2011, .month = 4, .day = 9},
        .scores = {78, 85, 91},
    };

    ana.scores[0] = 80;
    ana.born.day++;

    printf("%s, born %d-%02d-%02d\n", ana.name, ana.born.year, ana.born.month, ana.born.day);
    int total = 0;
    for (size_t i = 0; i < 3; i++) {
        printf("Test %zu: %d\n", i + 1, ana.scores[i]);
        total += ana.scores[i];
    }
    printf("Total: %d\n", total);
    return 0;
}
```

Output:

    Ana, born 2011-04-10
    Test 1: 80
    Test 2: 85
    Test 3: 91
    Total: 256

- **`ana.born` is a `struct date`**, so `ana.born.year` is its `year`.
  The chain is read from the left: in `ana`, the member `born`; in
  that, the member `year`.
- **`ana.scores[i]`** is element `i` of the array member.
- **The initialiser nests the same way**: `.born` gets a list of its
  own in braces, and `.scores` an array list. The comma after the last
  item is allowed and makes adding a member a one-line change.
- **`%02d`** pads the month and the day to two digits with zeros
  (Chapter 9).

`struct date` must be defined before `struct student`, because the
compiler needs its size to lay out `struct student`.

## Arrays of structs

An array can hold structs like any other type. Chapter 23 kept players
in two parallel arrays, `names` and `scores`, and warned that nothing
kept them together. This is the same program with one array of structs,
`exercises/31/04-array-of-structs.c`:

```c
// Chapter 31 example: exercises/23/08-parallel.c with one array of
// structs instead of two parallel arrays. players[i] is one player, and
// its name and score can no longer get out of step.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o array-of-structs exercises/31/04-array-of-structs.c
// Run:     ./array-of-structs

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

struct entry {
    char name[20];
    int score;
};

int main(void) {
    struct entry players[4] = {
        {"Ana", 82},
        {"Budi", 67},
        {"Keiko", 91},
        {"Mei", 74},
    };
    size_t count = sizeof(players) / sizeof(players[0]);
    char line[50] = "";

    size_t best = 0;
    for (size_t i = 0; i < count; i++) {
        printf("%-6s %3d\n", players[i].name, players[i].score);
        if (players[i].score > players[best].score) {
            best = i;
        }
    }
    printf("Best: %s with %d\n", players[best].name, players[best].score);

    printf("Look up a player: ");
    if (fgets(line, sizeof line, stdin) == NULL) {
        printf("\n");
        return 1;
    }
    line[strcspn(line, "\n")] = '\0';

    bool found = false;
    for (size_t i = 0; i < count; i++) {
        if (strcmp(players[i].name, line) == 0) {
            printf("%s has %d points\n", players[i].name, players[i].score);
            found = true;
            break;
        }
    }
    if (!found) {
        printf("No player called %s\n", line);
    }
    return 0;
}
```

A run:

    Ana     82
    Budi    67
    Keiko   91
    Mei     74
    Best: Keiko with 91
    Look up a player: Keiko
    Keiko has 91 points

- **`players[i]` is one `struct entry`**, and `players[i].score` its
  score: `[]` first, then `.`.
- **The list has one pair of braces per element.** Positional values
  are fine here: each element has exactly two members, so every value
  is given and `-Wextra` does not warn. For larger structs, write the
  members' names.
- **`sizeof(players) / sizeof(players[0])`** works as for any array:
  `sizeof(players[0])` is the size of one struct.
- **Moving a player moves everything about it.** A sort that swaps
  `players[i]` and `players[j]` with a temporary `struct entry`
  swaps name and score together, the job that Chapter 23's challenge
  did with two swaps.

From here on, a list of records is an array of structs. Parallel
arrays stay useful only when the fields really are separate lists.

::: try-this
Add a selection sort to `exercises/31/04-array-of-structs.c` that puts
the highest score first. The swap needs only three lines with one
`struct entry temp`. Print the table after the sort.
:::

## Structs and functions

A struct can be a parameter and a return value. Both are **copies**,
like `int` and unlike arrays: the function gets its own struct, and
returns a whole struct. This is `exercises/31/05-functions.c`:

```c
// Chapter 31 example: structs as parameters and return values. Both
// are copies: a function that changes its parameter changes its own
// copy, and a function that builds a struct returns all of it.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o functions exercises/31/05-functions.c
// Run:     ./functions

#include <stdio.h>

struct player {
    char name[20];
    int hp;
    int level;
};

// Returns a new player at level 1 with full hit points.
struct player make_player(const char *name) {
    struct player p = {.hp = 20, .level = 1};
    snprintf(p.name, sizeof(p.name), "%s", name);
    return p;
}

void print_player(struct player p) {
    printf("%-8s HP %3d  level %d\n", p.name, p.hp, p.level);
}

// Does not work: p is a copy, and the copy ends when the function returns.
void heal_copy(struct player p, int amount) {
    p.hp += amount;
}

// Returns the player one level higher, with 5 more hit points.
struct player level_up(struct player p) {
    p.level++;
    p.hp += 5;
    return p;
}

int main(void) {
    struct player hero = make_player("Keiko");
    print_player(hero);

    heal_copy(hero, 10);
    print_player(hero);

    hero = level_up(hero);
    print_player(hero);
    return 0;
}
```

Output:

    Keiko    HP  20  level 1
    Keiko    HP  20  level 1
    Keiko    HP  25  level 2

- **`make_player` returns a struct.** It fills a local `struct player`
  and returns it; the caller receives a copy of the whole value. This
  is not the mistake of Chapter 26: the function returns the struct
  itself, not its address, so nothing points into the ended call. A
  function that must hand back several values can now return them in
  one struct.
- **`print_player`** is the usual helper for printing a struct.
  `printf` has no conversion for a struct, so every program that uses
  one writes a function like this once and calls it everywhere.
- **`heal_copy` changes nothing.** `p` is a copy of `hero`, made at the
  call. Adding to `p.hp` changes the copy, and the copy ends with the
  function. This is the same as for an `int` parameter (Chapter 21).
- **`level_up` returns the changed copy**, and
  `hero = level_up(hero);` stores it. That is one way to change a
  struct through a function. Chapter 32 shows the other: pass a
  pointer to it.

Every call copies the whole struct: 28 bytes here, which costs nothing
worth counting. A struct with an array of 1000 elements is copied in
full on every call too. Chapter 32 passes large structs by pointer.

## Comparing structs

`=` works on whole structs, `==` does not. With
`bool a_is_b = a == b;` in `exercises/31/06-compare.c`:

    exercises/31/06-compare.c: In function 'main':
    exercises/31/06-compare.c:26:21: error: invalid operands to binary == (have 'struct player' and 'struct player')
       26 |     bool a_is_b = a == b;
          |                     ^~

C cannot know what "equal" means for a struct. Two players with the
same name may hold different bytes after the `'\0'` of their names, so
a byte-by-byte comparison would call them different; and for a name,
equal means `strcmp`, not the same array. So the program says what
equal means, in a function that compares member by member. This is
`exercises/31/06-compare.c`:

```c
// Chapter 31 example: C has no == for structs. Two structs are equal
// when every member is equal, so a function compares them one member
// at a time; strings with strcmp.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o compare exercises/31/06-compare.c
// Run:     ./compare

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

struct player {
    char name[20];
    int hp;
    int level;
};

bool same_player(struct player a, struct player b) {
    return strcmp(a.name, b.name) == 0 && a.hp == b.hp && a.level == b.level;
}

int main(void) {
    struct player a = {.name = "Keiko", .hp = 30, .level = 2};
    struct player b = a;
    struct player c = {.name = "Keiko", .hp = 30, .level = 3};

    bool a_is_b = same_player(a, b);
    bool a_is_c = same_player(a, c);
    printf("a and b: %d\n", a_is_b);
    printf("a and c: %d\n", a_is_c);
    return 0;
}
```

Output:

    a and b: 1
    a and c: 0

`&&` stops at the first member that differs (Chapter 17). The function
can also compare only some members, for example only the names, when
that is what "the same player" means in the program. Then its name
should say so: `same_name`.

## The size of a struct

`sizeof(struct player)` is the number of bytes one value takes. It is
at least the sum of the members, and can be more. This is
`exercises/31/07-sizeof.c`:

```c
// Chapter 31 example: the size of a struct is at least the sum of its
// members, and can be more: the compiler adds padding so that each
// member starts at an address that suits its type.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o sizeof exercises/31/07-sizeof.c
// Run:     ./sizeof

#include <stddef.h>
#include <stdio.h>

struct player {
    char name[20];
    int hp;
    int level;
};

struct mixed {
    char tag;
    int value;
    char flag;
};

struct sorted {
    int value;
    char tag;
    char flag;
};

int main(void) {
    printf("struct player: %zu bytes\n", sizeof(struct player));
    printf("struct mixed:  %zu bytes\n", sizeof(struct mixed));
    printf("struct sorted: %zu bytes\n", sizeof(struct sorted));

    printf("mixed: tag at %zu, value at %zu, flag at %zu\n",
           offsetof(struct mixed, tag), offsetof(struct mixed, value),
           offsetof(struct mixed, flag));
    return 0;
}
```

Output:

    struct player: 28 bytes
    struct mixed:  12 bytes
    struct sorted: 8 bytes
    mixed: tag at 0, value at 4, flag at 8

`struct player` is 20 + 4 + 4 = 28 bytes, the sum. `struct mixed` holds 1 + 4 + 1 = 6 bytes of
data, but takes 12. The processor reads an `int` fastest from an
address that is a multiple of 4, so the compiler places `value` at
offset 4 and leaves bytes 1 to 3 unused. That gap is **padding**.
After `flag`, 3 more bytes of padding make the size a multiple of 4,
so that in an array of `struct mixed` every element's `value` lines up
too. `offsetof(type, member)`, from `<stddef.h>`, gives a member's
position in bytes from the start of the struct.

`struct sorted` has the same members in a different order and needs
only 2 bytes of padding at the end. Ordering members from largest to
smallest often saves space. For the structs in this book it makes no
difference worth the effort; what matters is:

- **Always use `sizeof`** for the size of a struct, never the sum of
  the members counted by hand.
- **Padding is one reason there is no `==`**: the padding bytes hold
  whatever was there, and two equal structs can differ in them.

## Sorting structs with `qsort`

Project 5 could not use `qsort`, because a word and its count were in
two arrays. In an array of structs, each element is a word **and** its
count, and `qsort` moves whole elements. This is
`exercises/31/08-qsort.c`:

```c
// Chapter 31 example: qsort on an array of structs. Each element is a
// word and its count, so sorting moves both together. Highest count
// first; equal counts in alphabetical order.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o qsort-structs exercises/31/08-qsort.c
// Run:     ./qsort-structs

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct word_count {
    char word[20];
    int count;
};

// Negative when a comes first, positive when b comes first, 0 when equal.
int compare_word_counts(const void *a, const void *b) {
    struct word_count left = *(const struct word_count *) a;
    struct word_count right = *(const struct word_count *) b;
    if (left.count > right.count) {
        return -1;
    }
    if (left.count < right.count) {
        return 1;
    }
    return strcmp(left.word, right.word);
}

void print_word_counts(const struct word_count entries[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        printf("%-6s %d\n", entries[i].word, entries[i].count);
    }
}

int main(void) {
    struct word_count words[6] = {
        {"night", 2},
        {"the", 5},
        {"cat", 2},
        {"and", 3},
        {"moon", 1},
        {"a", 3},
    };
    size_t count = sizeof(words) / sizeof(words[0]);

    qsort(words, count, sizeof(words[0]), compare_word_counts);
    print_word_counts(words, count);
    return 0;
}
```

Output:

    the    5
    a      3
    and    3
    cat    2
    night  2
    moon   1

- **`sizeof(words[0])`** is the size of one `struct word_count`, 24
  bytes. `qsort` moves blocks of that size, so the word and its count
  always travel together.
- **The compare function** follows `compare_ints` of Chapter 27: turn
  each `const void *` back into the real pointer type,
  `const struct word_count *`, and take the value it points to with
  `*`. Here that copies each struct into `left` and `right`.
- **Two keys**: the counts decide first, with `>` and `<` (highest
  first, so `>` returns -1). Only when they are equal does `strcmp`
  decide; its sign is all that matters.
- **`const struct word_count entries[]`** in `print_word_counts`: an
  array of structs is passed like any other array, as a pointer to its
  first element, and `const` says the function does not change it.

This is the order of project 5, with `qsort` instead of a hand-written
selection sort. Copying two structs on every comparison is fine for 24
bytes. Chapter 32 shows how to read the members through the pointer
without copying, and how to put the words themselves on the heap.

::: try-this
Add a compare function to `exercises/31/08-qsort.c` that sorts the
words alphabetically and ignores the counts. Call `qsort` with it and
print again.
:::

## Homework

Homework files are in `exercises/31/homework/`. Each starter compiles
and runs as it is, except Problem 3, which is the "fix the error" kind.

::: homework
### Problem 1 — Rectangles

Open `exercises/31/homework/01-rectangles.c`. For
`struct rectangle { int width; int height; };`, write `area`,
`perimeter`, `scaled` (returns a rectangle with both sides multiplied
by a factor), `same_size` and `print_rectangle`, each taking the
rectangle by value:

    3 x 4: area 12, perimeter 14
    6 x 8: area 48, perimeter 28
    small and big same size: 0
    big and other same size: 1

### Problem 2 — Class scores

Open `exercises/31/homework/02-class-scores.c`. Define
`struct student` with a name and an array of three scores, fill an
array of four students, and write `student_average`. Print the table
and the best student:

    Ana     78  85  91  average 84.7
    Budi    64  70  58  average 64.0
    Keiko   88  92  95  average 91.7
    Mei     90  72  81  average 81.0
    Best: Keiko

### Problem 3 — Fix the struct errors

Open `exercises/31/homework/03-fix-structs.c`. It does not compile.
Find the four mistakes from this chapter and fix them, without removing
any feature, so it prints:

    Lamp: 12 in stock
    Rope: 12 in stock
    Lamp and Rope are different items

### Problem 4 — Sort the inventory

Open `exercises/31/homework/04-sort-items.c`. Sort the array of items
with `qsort` twice: by price, with equal prices in alphabetical order,
then by stock value (price times quantity), largest first. The expected
output is in the file.

### Challenge — Dates

Open `exercises/31/homework/05-dates.c`. Define `struct date` and
write `is_leap_year`, `days_in_month`, `valid_date`, `next_day`,
`date_add` and `print_date`. Read a date and a number of days, and
print the date that many days later:

    Date (YYYY-MM-DD): 2023-12-30
    Days to add: 40
    2023-12-30 + 40 days = 2024-02-08
:::

Stuck or finished? Open the
[homework solutions page](31-structs-solutions.html).
