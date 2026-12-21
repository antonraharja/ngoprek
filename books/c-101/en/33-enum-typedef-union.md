# 33. enum, typedef and union

A direction in the Text Adventure of Part 5 was a number from 0 to 5,
and `#define` gave the counts their names. A task status, a ticket
type, the move in Rock-Paper-Scissors: each was a small whole number,
and the reader had to remember what 0, 1 and 2 meant. Structs
(Chapters 31 and 32) grouped values that belong together; this chapter
adds three keywords that work with them:

1. `enum`: a type for a small set of named values.
2. Enums in `switch`, and the warning that finds a missing case.
3. A count at the end of an enum, and tables indexed by it.
4. `typedef`: a second name for a type, and where this book uses it.
5. `union`: several members in the same memory.
6. Tagged unions: a struct that holds one of several kinds of value,
   and says which.

The examples are in `exercises/33/`.

## enum

An **enumeration**, written with `enum`, is a type whose values are
names chosen by you. This is `exercises/33/01-enum.c`:

```c
// Chapter 33 example: an enum gives names to a small set of values.
// The names stand for whole numbers: NORTH is 0, EAST 1, and so on.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o enum exercises/33/01-enum.c
// Run:     ./enum

#include <stdio.h>

enum direction { NORTH, EAST, SOUTH, WEST };

// Returns the direction after a quarter turn to the right.
enum direction turn_right(enum direction facing) {
    return (facing + 1) % 4;
}

int main(void) {
    enum direction facing = NORTH;
    printf("NORTH=%d EAST=%d SOUTH=%d WEST=%d\n", NORTH, EAST, SOUTH, WEST);
    printf("sizeof(facing) = %zu\n", sizeof(facing));

    for (int i = 0; i < 5; i++) {
        printf("Facing %d\n", facing);
        facing = turn_right(facing);
    }
    return 0;
}
```

Output:

    NORTH=0 EAST=1 SOUTH=2 WEST=3
    sizeof(facing) = 4
    Facing 0
    Facing 1
    Facing 2
    Facing 3
    Facing 0

- **`enum direction { NORTH, EAST, SOUTH, WEST };`** declares the type
  `enum direction`, the same way `struct player { ... };` declared
  `struct player` in Chapter 31. The type name is both words.
- **The names in the braces are enumerators**, also called enumeration
  constants. They are constants of type `int`, so they are written in
  ALL_CAPS like other constants in this book. The first is 0, and each
  one after it is one more.
- **An enum variable is a whole number.** `sizeof(facing)` is 4 here,
  the size of an `int`, and `printf` prints it with `%d`. Arithmetic
  works: `(facing + 1) % 4` turns WEST (3) back into NORTH (0).

What an enum adds is the names, and a type that says what a variable
is for. `enum direction facing` tells the reader that `facing` holds a
direction; `int facing` does not.

What an enum does **not** add is a check. C converts between enums and
`int` without a word, so `facing = 7;` compiles without a warning,
even though 7 is no direction. An enum variable can hold any `int`
value; the enumerators are only the names for some of them.

::: note
The enumerators are names in the file, like function names. Two enums
in the same file cannot both have a `NONE`. That is why larger programs
put a prefix on every enumerator, such as `SHAPE_CIRCLE` and
`SHAPE_RECTANGLE` later in this chapter.
:::

## Values of their own

An enumerator can be given a value with `=`. An enumerator without one
is one more than the enumerator before it. This is
`exercises/33/02-explicit-values.c`:

```c
// Chapter 33 example: enumerators with values of their own. An
// enumerator without "= value" is one more than the one before it.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o explicit-values exercises/33/02-explicit-values.c
// Run:     ./explicit-values

#include <stdio.h>

enum coin { COIN_100 = 100, COIN_200 = 200, COIN_500 = 500, COIN_1000 = 1000 };

enum month { JANUARY = 1, FEBRUARY, MARCH, APRIL };

int main(void) {
    int total = 2 * COIN_500 + COIN_200 + 3 * COIN_100;
    printf("Total: Rp%d\n", total);
    printf("JANUARY=%d FEBRUARY=%d MARCH=%d APRIL=%d\n",
           JANUARY, FEBRUARY, MARCH, APRIL);
    return 0;
}
```

Output:

    Total: Rp1500
    JANUARY=1 FEBRUARY=2 MARCH=3 APRIL=4

`enum coin` gives every enumerator its value, because the values of
coins are fixed by the coins, not by their order. `enum month` only
moves the start: `JANUARY = 1` makes the months count from 1 like a
calendar, and the rest follow.

Give values when the numbers mean something outside the program: a
coin, a month, a code another program expects. When the numbers are
only there to tell the values apart, leave them out and let them count
from 0. Then the enum can also index an array, which comes below.

## enum and switch

A `switch` can choose by an enum value, with an enumerator in each
`case`. This is `exercises/33/03-switch.c`:

```c
// Chapter 33 example: a switch over an enum, with no default. If a case
// is missing, -Wall makes GCC name the enumerator it does not handle.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o switch exercises/33/03-switch.c
// Run:     ./switch

#include <stdio.h>

enum direction { NORTH, EAST, SOUTH, WEST };

// Returns the name of a direction.
const char *direction_name(enum direction d) {
    switch (d) {
    case NORTH:
        return "north";
    case EAST:
        return "east";
    case SOUTH:
        return "south";
    case WEST:
        return "west";
    }
    return "unknown";
}

// Returns the direction that points the other way.
enum direction opposite(enum direction d) {
    switch (d) {
    case NORTH:
        return SOUTH;
    case EAST:
        return WEST;
    case SOUTH:
        return NORTH;
    case WEST:
        return EAST;
    }
    return d;
}

int main(void) {
    enum direction d = EAST;
    printf("%s is the opposite of %s\n",
           direction_name(opposite(d)), direction_name(d));
    printf("A bad value: %s\n", direction_name(7));
    return 0;
}
```

Output:

    west is the opposite of east
    A bad value: unknown

Each `case` ends with `return` instead of `break`; a `return` leaves
the `switch` and the function at once, so nothing falls through.

These switches have **no `default`**. Chapter 16 said to always write
one; a switch over an enum is the exception, and this is why. Delete
the `case WEST:` lines from `direction_name` and compile:

    exercises/33/03-switch.c: In function 'direction_name':
    exercises/33/03-switch.c:12:5: warning: enumeration value 'WEST' not handled in switch [-Wswitch]
       12 |     switch (d) {
          |     ^~~~~~

With `-Wall`, GCC checks a switch over an enum against the enum's
list, and names every enumerator without a `case`. That is most useful
later: when a fifth value is added to the enum, every switch that does
not handle it gets a warning, and the warnings are a list of the places
to change. A `default` turns this off, because then every value is
handled, by the default. The program compiles silently and does
whatever the default does for the new value. Homework Problem 2 shows
the difference.

The `return` after each switch is still needed. An enum variable can
hold any `int` (`direction_name(7)` compiled without a warning), so
GCC cannot assume one of the cases always runs. Delete
`return "unknown";` and it says so:

    exercises/33/03-switch.c: In function 'direction_name':
    exercises/33/03-switch.c:22:1: warning: control reaches end of non-void function [-Wreturn-type]
       22 | }
          | ^

So a switch over an enum in this book has a `case` for every
enumerator, no `default`, and after the switch a `return` (or other
statement) for a value that is not in the enum at all.

::: try-this
Add `NORTH_EAST` to the end of `enum direction` in
`exercises/33/03-switch.c` and compile. How many warnings are there,
and which functions do they name? Add the cases (the opposite of
north-east is south-west, which the enum does not have yet: add that
too, and compile again).
:::

## A count at the end, and tables

An enum that counts from 0 can index an array. One more enumerator at
the end, after the real values, is then the number of values. This is
`exercises/33/04-names-table.c`:

```c
// Chapter 33 example: a COUNT enumerator at the end gives the number of
// values. It sizes a table of names indexed by the enum, and a loop can
// go over every value.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o names-table exercises/33/04-names-table.c
// Run:     ./names-table

#include <stdio.h>

enum direction { NORTH, EAST, SOUTH, WEST, DIRECTION_COUNT };

static const char *const DIRECTION_NAMES[DIRECTION_COUNT] = {
    [NORTH] = "north",
    [EAST] = "east",
    [SOUTH] = "south",
    [WEST] = "west",
};

// How far one step in each direction moves on a map.
static const int STEP_X[DIRECTION_COUNT] = {[EAST] = 1, [WEST] = -1};
static const int STEP_Y[DIRECTION_COUNT] = {[NORTH] = -1, [SOUTH] = 1};

int main(void) {
    for (enum direction d = NORTH; d < DIRECTION_COUNT; d++) {
        printf("%-5s x %2d, y %2d\n", DIRECTION_NAMES[d], STEP_X[d], STEP_Y[d]);
    }

    int x = 0;
    int y = 0;
    enum direction path[5] = {NORTH, NORTH, EAST, SOUTH, EAST};
    for (size_t i = 0; i < 5; i++) {
        x += STEP_X[path[i]];
        y += STEP_Y[path[i]];
    }
    printf("After the path: x %d, y %d\n", x, y);
    return 0;
}
```

Output:

    north x  0, y -1
    east  x  1, y  0
    south x  0, y  1
    west  x -1, y  0
    After the path: x 2, y -1

- **`DIRECTION_COUNT`** is 4, because it comes after the four
  directions. It is not a direction; it is the count. When a direction
  is added before it, the count goes up by itself.
- **Enumerators are constants in the sense C needs for array sizes.**
  Chapter 25 showed that a `const int` cannot size an array outside a
  function, and that this is one of the two places where `#define` was
  needed. An enumerator can: `DIRECTION_NAMES[DIRECTION_COUNT]` at file
  level compiles. So can `size_t counts[DIRECTION_COUNT] = {0};` inside a
  function.
- **`[NORTH] = "north"`** is a designated initialiser for an array:
  Chapter 31 named struct members in braces, and an array element is
  named by its index in brackets. Each name is written next to the
  value it belongs to, so the table stays right even if the order of
  the enum changes. Elements not named are 0, which is why `STEP_X`
  only names `EAST` and `WEST`.
- **`const char *const`**: the table holds pointers to text that must
  not change (`const char *`), and the pointers themselves must not
  change either (the second `const`). `static` keeps the table private
  to the file, as in Chapter 25.
- **`for (enum direction d = NORTH; d < DIRECTION_COUNT; d++)`** visits
  every direction. Because the count follows the last value, the loop
  is still right after a direction is added.

A table replaces a switch when every value maps to data: a name, a
step, a price. A switch is better when the values need different code.

A count has one cost. `DIRECTION_COUNT` is an enumerator like the
others, so a switch over `enum direction` without a `case
DIRECTION_COUNT:` gets the warning `enumeration value 'DIRECTION_COUNT'
not handled in switch`. List it with the value that is not a
direction:

```c
    case DIRECTION_COUNT:
        break;
    }
    return "unknown";
```

### Enums instead of numbers and `#define`

The Text Adventure used `#define` for its sizes and plain numbers for
directions and rooms:

```c
#define ROOM_COUNT 4
#define DIRECTION_COUNT 6
```

With an enum, the names of the directions and their count come from
one list, and the count cannot disagree with the list:

```c
enum direction { DIR_NORTH, DIR_SOUTH, DIR_EAST, DIR_WEST, DIR_UP, DIR_DOWN, DIRECTION_COUNT };
```

A function that takes an `enum direction` says what it wants. A
function that takes an `int` could mean a room, a direction or an
item. Use an enum for a set of related values; keep `#define` for a
single size that belongs to no set, such as a buffer size in a header.
A file-level `enum { NAME_SIZE = 20 };`, an enum with no type name,
also works as a single constant, and some programs use it that way.

::: try-this
In `exercises/33/04-names-table.c`, change the order of the enum to
`{ WEST, NORTH, EAST, SOUTH, DIRECTION_COUNT }`, compile and run. Is the
output still right? Then rewrite `DIRECTION_NAMES` without the `[NORTH]
=` designators, as a plain list in the old order, and run it again.
:::

## typedef

**`typedef`** gives an existing type a second name. It makes no new
type and changes nothing about the old one; it only adds a name. It is
written like a variable declaration with `typedef` in front, and the
name that would have been the variable becomes the name of the type:

```c
typedef unsigned char byte;     // byte is now another name for unsigned char
byte b = 200;
```

You have used two typedefs from the C library all along. The
preprocessor output of Chapter 25 shows them:

```bash
gcc -std=c17 -E -P exercises/33/01-enum.c | grep -E ' (size_t|FILE);$'
```

Output:

    typedef long unsigned int size_t;
    typedef struct _IO_FILE FILE;

`size_t` is `unsigned long` on this system, and on another system it
may be a different type of the right size. That is the point of the
typedef: programs write `size_t`, and each system fills in its own
type. `FILE`, which Chapter 36 uses for files, is a struct whose name
the library does not want you to depend on.

### typedef for structs

Many C programs give their structs a one-word name with typedef. You
will meet these forms in other code:

```c
struct point { int x; int y; };
typedef struct point point;             // point means struct point

typedef struct player {                 // in one declaration
    char name[20];
    int score;
} Player;

typedef struct {                        // a struct with no tag at all
    double width;
    double height;
} Size;
```

After them, `point p;`, `Player best;` and `Size s;` declare variables
without the word `struct`.

**This book does not do that.** It keeps writing `struct player`,
`enum direction` and `union number` in full, and uses typedef only for
function pointer types (below). The reasons:

- The word `struct` tells the reader what a value is: something with
  members, read with `.` or `->`, copied whole by `=`, compared member
  by member because `==` does not work on it (Chapter 31). A typedef
  name hides that.
- It is what you have written since Chapter 31, and what the Linux
  kernel and many other C projects write.
- A typedef saves one word. A function pointer type is the only case
  where it saves real reading effort.

Both styles are correct C. In a project that already uses one, follow
it.

::: note
Names that end in `_t`, such as `size_t`, are reserved by POSIX, the
standard behind Linux and macOS, for its own types. Do not use that
ending for your own typedefs.
:::

### typedef for function pointers

Chapter 27 passed a compare function to `qsort` and showed the type of
its parameter: `int (*)(const void *, const void *)`, "pointer to a
function that takes two `const void *` and returns `int`". glibc gives
that type a name, `__compar_fn_t`, and the error message in Chapter 27
showed it. A program can do the same. This is
`exercises/33/05-typedef.c`:

```c
// Chapter 33 example: typedef gives a type a second name. Here it names
// the type of a qsort compare function, so a table of compare functions
// and a parameter that takes one are easy to read.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o typedef exercises/33/05-typedef.c
// Run:     ./typedef

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef int (*compare_fn)(const void *a, const void *b);

struct player {
    char name[20];
    int score;
};

enum sort_order { BY_NAME, BY_SCORE, SORT_ORDER_COUNT };

int compare_by_name(const void *a, const void *b) {
    const struct player *left = a;
    const struct player *right = b;
    return strcmp(left->name, right->name);
}

// Highest score first.
int compare_by_score(const void *a, const void *b) {
    const struct player *left = a;
    const struct player *right = b;
    if (left->score > right->score) {
        return -1;
    }
    if (left->score < right->score) {
        return 1;
    }
    return 0;
}

static const compare_fn COMPARERS[SORT_ORDER_COUNT] = {
    [BY_NAME] = compare_by_name,
    [BY_SCORE] = compare_by_score,
};

static const char *const ORDER_NAMES[SORT_ORDER_COUNT] = {
    [BY_NAME] = "By name",
    [BY_SCORE] = "By score",
};

void print_players(const struct player *players, size_t count) {
    for (size_t i = 0; i < count; i++) {
        printf("  %-6s %3d\n", players[i].name, players[i].score);
    }
}

void sort_players(struct player *players, size_t count, compare_fn compare) {
    qsort(players, count, sizeof *players, compare);
}

int main(void) {
    struct player players[4] = {
        {.name = "Keiko", .score = 82},
        {.name = "Budi", .score = 95},
        {.name = "Ana", .score = 77},
        {.name = "Mei", .score = 88},
    };

    for (enum sort_order order = BY_NAME; order < SORT_ORDER_COUNT; order++) {
        sort_players(players, 4, COMPARERS[order]);
        printf("%s:\n", ORDER_NAMES[order]);
        print_players(players, 4);
    }
    return 0;
}
```

Output:

    By name:
      Ana     77
      Budi    95
      Keiko   82
      Mei     88
    By score:
      Budi    95
      Mei     88
      Keiko   82
      Ana     77

**Reading the typedef.** Without `typedef`,
`int (*compare_fn)(const void *a, const void *b);` would declare a
variable `compare_fn` that points to such a function. With `typedef` in
front, `compare_fn` is the name of that pointer type. The brackets
around `*compare_fn` matter: without them,
`int *compare_fn(const void *, const void *)` is a function that
returns `int *`.

**Using it.** After the typedef, a function pointer reads like any
other type:

- a parameter: `compare_fn compare` in `sort_players`, where the full
  form would be `int (*compare)(const void *, const void *)`;
- an array: `COMPARERS[SORT_ORDER_COUNT]` holds one function per sort
  order. Without the typedef, the same declaration is
  `static int (*const COMPARERS[SORT_ORDER_COUNT])(const void *, const void *)`.

**Calling it.** `COMPARERS[order]` is a function pointer; `qsort`
calls it. A program can call one directly too, with brackets after it
as for any function: `COMPARERS[BY_NAME](&players[0], &players[1])`.

The enum and the table together replace a switch over the sort order:
adding a third order means one enumerator, one function, one line in
each table.

## union

A **union** is declared like a struct, but its members do not follow
each other in memory: they all start at the same address, and share
it. Writing one member overwrites the others. This is
`exercises/33/06-union.c`:

```c
// Chapter 33 example: the members of a union share the same memory. A
// union is as large as its largest member, and only the member written
// last holds a meaningful value.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o union exercises/33/06-union.c
// Run:     ./union

#include <stdio.h>

union number {
    int whole;
    double real;
};

struct both {
    int whole;
    double real;
};

int main(void) {
    printf("sizeof(union number) = %zu\n", sizeof(union number));
    printf("sizeof(struct both)  = %zu\n", sizeof(struct both));

    union number n;
    n.whole = 42;
    printf("whole = %d\n", n.whole);

    n.real = 3.14;                      // overwrites the bytes of whole
    printf("real  = %.2f\n", n.real);
    printf("whole = %d (meaningless: these are bytes of 3.14)\n", n.whole);

    printf("&n.whole = %p\n", (void *) &n.whole);
    printf("&n.real  = %p\n", (void *) &n.real);
    return 0;
}
```

Output (the addresses differ in every run):

    sizeof(union number) = 8
    sizeof(struct both)  = 16
    whole = 42
    real  = 3.14
    whole = 1374389535 (meaningless: these are bytes of 3.14)
    &n.whole = 0x7ffddf269b50
    &n.real  = 0x7ffddf269b50

- **Size.** A union is as large as its largest member: 8 bytes, a
  `double`. The struct with the same members needs room for both, 4 +
  8, plus 4 bytes of padding (Chapter 31): 16.
- **Shared memory.** Both members have the same address. After
  `n.real = 3.14;`, the first 4 of the 8 bytes of 3.14 are what
  `n.whole` reads, and as an `int` they are 1374389535.
- **One member at a time.** A union holds one value. Only the member
  written last means anything.

A union saves memory when a value is one of several kinds, but never
two at once. On its own, a union does not remember which member was
written last. That is the job of the next section.

## Tagged unions

A **tagged union** is a struct with two parts: an enum, the **tag**,
that says which kind of value it holds, and a union with one member per
kind. Every piece of code checks the tag before it reads the union.
This is `exercises/33/07-tagged-union.c`:

```c
// Chapter 33 example: a tagged union. The enum member kind says which
// member of the union holds the value, and every function checks kind
// before it reads the union.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o tagged-union exercises/33/07-tagged-union.c
// Run:     ./tagged-union

#include <stdio.h>

enum shape_kind { SHAPE_CIRCLE, SHAPE_RECTANGLE };

struct circle {
    double radius;
};

struct rectangle {
    double width;
    double height;
};

struct shape {
    enum shape_kind kind;
    union {
        struct circle circle;
        struct rectangle rectangle;
    };
};

const double PI = 3.14159265358979;

double shape_area(const struct shape *s) {
    switch (s->kind) {
    case SHAPE_CIRCLE:
        return PI * s->circle.radius * s->circle.radius;
    case SHAPE_RECTANGLE:
        return s->rectangle.width * s->rectangle.height;
    }
    return 0.0;
}

void print_shape(const struct shape *s) {
    switch (s->kind) {
    case SHAPE_CIRCLE:
        printf("circle, radius %.1f", s->circle.radius);
        break;
    case SHAPE_RECTANGLE:
        printf("rectangle, %.1f x %.1f", s->rectangle.width, s->rectangle.height);
        break;
    }
    printf(": area %.2f\n", shape_area(s));
}

int main(void) {
    struct shape shapes[3] = {
        {.kind = SHAPE_CIRCLE, .circle = {.radius = 1.0}},
        {.kind = SHAPE_RECTANGLE, .rectangle = {.width = 3.0, .height = 2.0}},
        {.kind = SHAPE_CIRCLE, .circle = {.radius = 2.5}},
    };

    printf("sizeof(struct shape) = %zu\n", sizeof(struct shape));
    for (size_t i = 0; i < 3; i++) {
        print_shape(&shapes[i]);
    }
    return 0;
}
```

Output:

    sizeof(struct shape) = 24
    circle, radius 1.0: area 3.14
    rectangle, 3.0 x 2.0: area 6.00
    circle, radius 2.5: area 19.63

- **The union has no name.** It is a member of `struct shape` without a
  type tag or a member name, an **anonymous union** (C11 and later).
  Its members are reached as if they were members of the struct:
  `s->circle.radius`, not `s->something.circle.radius`.
- **Each kind is its own struct.** `struct circle` and `struct
  rectangle` hold what that kind needs. The union is as large as the
  larger one, 16 bytes; with the 4-byte tag and padding, a shape is 24.
- **Initialising.** `.kind = SHAPE_CIRCLE, .circle = {.radius = 1.0}`
  sets the tag and the matching member. The two always go together.
- **Every reader switches on `kind`,** with no default, so that a new
  kind of shape makes GCC point at every function that must learn it
  (Homework Problem 4).

An array of `struct shape` holds circles and rectangles side by side,
which an array of `struct circle` cannot. That is what tagged unions
are for: one type for "one of these kinds", such as a value in a
calculator that is a number or a word, or a message that is a move or
an attack.

## Reading the wrong member

Nothing in C connects the tag to the union. If the tag says circle and
the rectangle member was written, the program reads the bytes of the
width as a radius. This is `exercises/33/08-wrong-member.c`, which has
a bug on purpose; the types and `shape_area` are the same as in the
last example:

```c
struct shape make_square(double side) {
    struct shape s = {
        .kind = SHAPE_CIRCLE,           // BUG: should be SHAPE_RECTANGLE
        .rectangle = {.width = side, .height = side},
    };
    return s;
}

int main(void) {
    struct shape square = make_square(2.0);
    printf("Area of a 2 x 2 square: %.2f\n", shape_area(&square));
    return 0;
}
```

Output:

    Area of a 2 x 2 square: 12.57

The answer should be 4.00. `shape_area` saw `SHAPE_CIRCLE`, read
`circle.radius`, which is the same 8 bytes as `rectangle.width`, and
computed the area of a circle of radius 2.

There was no warning with `-Wall -Wextra`, and AddressSanitizer
(Chapter 30) has nothing to report either: every byte that was read
belongs to `square`, and every byte was written before. The memory is
fine; only its meaning is wrong. No tool in this book finds this bug.
The defences are habits:

- **Set the tag and the member together**, in one initialiser or in one
  small function per kind, such as `make_square`. Then there is one
  place to check.
- **Read the union only inside a switch on the tag**, in the case for
  that member.
- **Keep the number of places that touch the union small.** The rest of
  the program calls `shape_area` and `print_shape` and never sees the
  union.

::: try-this
Fix `exercises/33/08-wrong-member.c`. Then change the bug the other
way: keep `.kind = SHAPE_RECTANGLE`, but initialise
`.circle = {.radius = side}` instead of the rectangle. What does the
program print now? Which member does `shape_area` read that was never
written?
:::

## Homework

Homework files are in `exercises/33/homework/`. Each starter compiles
without warnings and runs. Solutions use `struct` and `enum` in full,
and typedef only for function pointer types, as this chapter does.

::: homework
### Problem 1 — Traffic light

Open `exercises/33/homework/01-traffic-light.c`. With
`enum light { RED, GREEN, YELLOW }`, write `next_light`, `light_name`
and `light_seconds`, each a switch with a case for every light and no
default. Starting at red, print five steps and the total:

    red    for 30 seconds
    green  for 25 seconds
    yellow for 5 seconds
    red    for 30 seconds
    green  for 25 seconds
    Total: 115 seconds

### Problem 2 — The missing ticket

Open `exercises/33/homework/02-ticket-prices.c`. `STUDENT` was added to
the enum later, and the program prints `unknown  Rp0` for it, without
any warning. Delete the two `default` labels, compile, read the
warnings, and fix the program:

    adult    Rp25000
    child    Rp15000
    student  Rp18000
    adult    Rp25000
    senior   Rp20000
    student  Rp18000
    Total:   Rp121000

### Problem 3 — Names instead of numbers

Open `exercises/33/homework/03-task-status.c`. The status of a task is
0, 1 or 2. Rewrite it with `enum status { TODO, DOING, DONE,
STATUS_COUNT }`, a table of names indexed by the status, and an array
of counts indexed by the status, so that no if-chain is left. The
output stays the same:

    Write outline    done
    Draft chapter 1  doing
    Draw diagrams    to do
    Check examples   done
    Send to editor   to do
    to do: 2
    doing: 1
    done: 2

### Problem 4 — Add a triangle

Open `exercises/33/homework/04-triangle.c`. Add a third kind of shape,
a triangle with a base and a height (area: base times height divided by
2). Add `SHAPE_TRIANGLE` to the enum first, and let the warnings tell
you what else to change. The third shape in `main` becomes a triangle
with base 4.0 and height 3.0:

    circle, radius 1.0: area 3.14
    rectangle, 3.0 x 2.0: area 6.00
    triangle, base 4.0, height 3.0: area 6.00
    Total area: 15.14

### Challenge — A calculator with tables

Open `exercises/33/homework/05-calculator.c`. Read lines such as
`7 * 6` and print the result. The operations are an enum with a count,
a function each, and two tables indexed by the enum: the symbols, and
the functions as `typedef int (*operation_fn)(int a, int b);`. `main`
must not contain a switch or an if-chain over the symbols:

```bash
printf '7 * 6\n10 / 4\n5 ^ 2\n8 / 0\nhello\n3 - 9\n' | ./calculator
```

Output:

    7 * 6 = 42
    10 / 4 = 2
    Unknown operator '^'.
    Cannot divide by zero.
    Write: number operator number
    3 - 9 = -6
:::

Stuck or finished? Open the
[homework solutions page](33-enum-typedef-union-solutions.html).
