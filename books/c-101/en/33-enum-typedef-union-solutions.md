# 33. enum, typedef and union — Homework solutions

The `.c` solution files are in `exercises/33/homework/solutions/`.

## Problem 1 — Traffic light

**Problem.** Three functions over `enum light`, each a switch with a
case for every light, and a loop that prints five steps and the total.

**How to think about it.** Each question about a light has one answer
per light: what comes next, what it is called, how long it lasts. That
is one switch per question, with three cases. No case needs `break`,
because each one returns. After each switch comes a `return` for a
value that is not a light; without it, GCC warns `control reaches end
of non-void function`.

The loop keeps the current light in an `enum light` variable, prints,
adds the seconds, and moves on with `current = next_light(current);`.

**Worked solution.**

```c
// Homework 33, problem 1 -- solution.
//
// Each function is one switch over the enum, with a case for every light
// and no default. The return after the switch is only reached with a
// value that is not a light. If a fourth light is added to the enum,
// GCC names every switch that needs a new case.

#include <stdio.h>

enum light { RED, GREEN, YELLOW };

enum light next_light(enum light current) {
    switch (current) {
    case RED:
        return GREEN;
    case GREEN:
        return YELLOW;
    case YELLOW:
        return RED;
    }
    return RED;
}

const char *light_name(enum light current) {
    switch (current) {
    case RED:
        return "red";
    case GREEN:
        return "green";
    case YELLOW:
        return "yellow";
    }
    return "unknown";
}

int light_seconds(enum light current) {
    switch (current) {
    case RED:
        return 30;
    case GREEN:
        return 25;
    case YELLOW:
        return 5;
    }
    return 0;
}

int main(void) {
    enum light current = RED;
    int total = 0;

    for (int i = 0; i < 5; i++) {
        printf("%-6s for %d seconds\n", light_name(current), light_seconds(current));
        total += light_seconds(current);
        current = next_light(current);
    }
    printf("Total: %d seconds\n", total);
    return 0;
}
```

    red    for 30 seconds
    green  for 25 seconds
    yellow for 5 seconds
    red    for 30 seconds
    green  for 25 seconds
    Total: 115 seconds

**Common mistakes.**

- `return (current + 1) % 3;` in `next_light`. It works for this order,
  but it depends on the order of the enum, and the next person who adds
  `FLASHING` at the end gets a silent bug. The switch says which light
  follows which.
- Adding `default:` "to be safe". It turns off the warning that would
  find the missing case when a light is added.

## Problem 2 — The missing ticket

**Problem.** Remove the `default` labels, read the warnings, and add
the missing ticket.

**How to think about it.** With the defaults deleted, the compiler has
four warnings:

    exercises/33/homework/02-ticket-prices.c: In function 'ticket_name':
    exercises/33/homework/02-ticket-prices.c:24:5: warning: enumeration value 'STUDENT' not handled in switch [-Wswitch]
       24 |     switch (t) {
          |     ^~~~~~
    exercises/33/homework/02-ticket-prices.c: In function 'ticket_price':
    exercises/33/homework/02-ticket-prices.c:35:5: warning: enumeration value 'STUDENT' not handled in switch [-Wswitch]
       35 |     switch (t) {
          |     ^~~~~~
    exercises/33/homework/02-ticket-prices.c: In function 'ticket_name':
    exercises/33/homework/02-ticket-prices.c:32:1: warning: control reaches end of non-void function [-Wreturn-type]
       32 | }
          | ^
    exercises/33/homework/02-ticket-prices.c: In function 'ticket_price':
    exercises/33/homework/02-ticket-prices.c:43:1: warning: control reaches end of non-void function [-Wreturn-type]
       43 | }
          | ^

The first two name the value and the function: `STUDENT` is missing in
`ticket_name` and in `ticket_price`. The other two say that each
function can reach its end without a `return`, because the enum
variable could hold a value with no case. So each function gets a
`case STUDENT:` and a `return` after the switch. The bug was always
there; the `default` hid it and turned it into `unknown  Rp0`.

**Worked solution.**

```c
// Homework 33, problem 2 -- solution.
//
// With the two default labels gone, GCC printed one warning per switch:
// enumeration value 'STUDENT' not handled in switch. Adding the STUDENT
// case to both fixes the output and the warnings. The returns after the
// switches stay: they are reached only by a value that is not a ticket.

#include <stdio.h>

enum ticket { CHILD, ADULT, SENIOR, STUDENT };

const char *ticket_name(enum ticket t) {
    switch (t) {
    case CHILD:
        return "child";
    case ADULT:
        return "adult";
    case SENIOR:
        return "senior";
    case STUDENT:
        return "student";
    }
    return "unknown";
}

int ticket_price(enum ticket t) {
    switch (t) {
    case CHILD:
        return 15000;
    case ADULT:
        return 25000;
    case SENIOR:
        return 20000;
    case STUDENT:
        return 18000;
    }
    return 0;
}

int main(void) {
    enum ticket sold[6] = {ADULT, CHILD, STUDENT, ADULT, SENIOR, STUDENT};
    int total = 0;

    for (size_t i = 0; i < 6; i++) {
        printf("%-8s Rp%d\n", ticket_name(sold[i]), ticket_price(sold[i]));
        total += ticket_price(sold[i]);
    }
    printf("Total:   Rp%d\n", total);
    return 0;
}
```

    adult    Rp25000
    child    Rp15000
    student  Rp18000
    adult    Rp25000
    senior   Rp20000
    student  Rp18000
    Total:   Rp121000

**Common mistakes.**

- Fixing only the warning that comes first. Both functions need the
  case; the second warning is as real as the first.
- Putting the `default` back to silence the `-Wreturn-type` warnings.
  The `return` after the switch does the same and keeps `-Wswitch`
  working.

## Problem 3 — Names instead of numbers

**Problem.** Replace the numbers 0, 1 and 2 with an enum, a table of
names and an array of counts.

**How to think about it.** Three things in the starter depend on the
meaning of the numbers: the comment on `status`, the if-chain that
prints a name, and the three counters. An enum that counts from 0 with
`STATUS_COUNT` at the end replaces all three:

- The member becomes `enum status status;`, and the initialisers say
  `DONE` instead of `2`.
- `STATUS_NAMES[tasks[i].status]` is the name; no if-chain.
- `counts[tasks[i].status]++` counts; `size_t counts[STATUS_COUNT] =
  {0};` works because `STATUS_COUNT` is a constant.
- One loop over all statuses prints the counts.

**Worked solution.**

```c
// Homework 33, problem 3 -- solution.
//
// The numbers 0, 1 and 2 become TODO, DOING and DONE. STATUS_COUNT,
// the last enumerator, sizes both the table of names and the array of
// counts, and the counting loop uses a status as an index, so the
// if-chains are gone. A fourth status needs one enumerator and one name.

#include <stdio.h>

enum status { TODO, DOING, DONE, STATUS_COUNT };

static const char *const STATUS_NAMES[STATUS_COUNT] = {
    [TODO] = "to do",
    [DOING] = "doing",
    [DONE] = "done",
};

struct task {
    char title[30];
    enum status status;
};

int main(void) {
    struct task tasks[5] = {
        {.title = "Write outline", .status = DONE},
        {.title = "Draft chapter 1", .status = DOING},
        {.title = "Draw diagrams", .status = TODO},
        {.title = "Check examples", .status = DONE},
        {.title = "Send to editor", .status = TODO},
    };
    size_t counts[STATUS_COUNT] = {0};

    for (size_t i = 0; i < 5; i++) {
        printf("%-16s %s\n", tasks[i].title, STATUS_NAMES[tasks[i].status]);
        counts[tasks[i].status]++;
    }

    for (enum status s = TODO; s < STATUS_COUNT; s++) {
        printf("%s: %zu\n", STATUS_NAMES[s], counts[s]);
    }
    return 0;
}
```

The output is the same as before the change.

**Common mistakes.**

- `counts[tasks[i].status]++;` with `counts` not set to `{0}`. A local
  array starts with whatever was in that memory (Chapter 30).
- Writing the names table without designators, as a plain list. It
  works until someone changes the order of the enum.
- Indexing `STATUS_NAMES` with `STATUS_COUNT`. It is one past the end,
  like `values[count]`.

## Problem 4 — Add a triangle

**Problem.** A third kind of shape, found with the help of the
warnings.

**How to think about it.** Change the enum first and compile, before
writing anything else:

    exercises/33/homework/04-triangle.c: In function 'shape_area':
    exercises/33/homework/04-triangle.c:40:5: warning: enumeration value 'SHAPE_TRIANGLE' not handled in switch [-Wswitch]
       40 |     switch (s->kind) {
          |     ^~~~~~
    exercises/33/homework/04-triangle.c: In function 'print_shape':
    exercises/33/homework/04-triangle.c:50:5: warning: enumeration value 'SHAPE_TRIANGLE' not handled in switch [-Wswitch]
       50 |     switch (s->kind) {
          |     ^~~~~~

That is the to-do list: `shape_area` and `print_shape`. In a program
with twenty functions that switch on the kind, the list is just as
complete. Then the data: a `struct triangle` with `base` and `height`,
and a member `struct triangle triangle;` in the union. Each case reads
only `s->triangle`.

**Worked solution.**

```c
// Homework 33, problem 4 -- solution.
//
// Adding SHAPE_TRIANGLE to the enum first, before anything else, made
// GCC print "enumeration value 'SHAPE_TRIANGLE' not handled in switch"
// for shape_area and for print_shape: a list of every place to change.
// Then struct triangle, the union member, the two cases and the new
// shape in main.

#include <stdio.h>

enum shape_kind { SHAPE_CIRCLE, SHAPE_RECTANGLE, SHAPE_TRIANGLE };

struct circle {
    double radius;
};

struct rectangle {
    double width;
    double height;
};

struct triangle {
    double base;
    double height;
};

struct shape {
    enum shape_kind kind;
    union {
        struct circle circle;
        struct rectangle rectangle;
        struct triangle triangle;
    };
};

const double PI = 3.14159265358979;

double shape_area(const struct shape *s) {
    switch (s->kind) {
    case SHAPE_CIRCLE:
        return PI * s->circle.radius * s->circle.radius;
    case SHAPE_RECTANGLE:
        return s->rectangle.width * s->rectangle.height;
    case SHAPE_TRIANGLE:
        return s->triangle.base * s->triangle.height / 2;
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
    case SHAPE_TRIANGLE:
        printf("triangle, base %.1f, height %.1f", s->triangle.base, s->triangle.height);
        break;
    }
    printf(": area %.2f\n", shape_area(s));
}

int main(void) {
    struct shape shapes[3] = {
        {.kind = SHAPE_CIRCLE, .circle = {.radius = 1.0}},
        {.kind = SHAPE_RECTANGLE, .rectangle = {.width = 3.0, .height = 2.0}},
        {.kind = SHAPE_TRIANGLE, .triangle = {.base = 4.0, .height = 3.0}},
    };

    double total = 0.0;
    for (size_t i = 0; i < 3; i++) {
        print_shape(&shapes[i]);
        total += shape_area(&shapes[i]);
    }
    printf("Total area: %.2f\n", total);
    return 0;
}
```

    circle, radius 1.0: area 3.14
    rectangle, 3.0 x 2.0: area 6.00
    triangle, base 4.0, height 3.0: area 6.00
    Total area: 15.14

**Common mistakes.**

- Writing `.kind = SHAPE_TRIANGLE, .rectangle = {...}` because a
  rectangle also has a width and a height. It compiles and prints
  something; it is the wrong-member bug from the chapter.
- `s->triangle.base * s->triangle.height / 2` is fine here because the
  values are `double`. With `int` members, `/ 2` would cut off the half
  (Chapter 12).

## Challenge — A calculator with tables

**Problem.** A calculator whose operations live in two tables indexed
by an enum, with a typedef for the function pointer type.

**How to think about it.** Split the work in three:

1. **Data.** `enum operation` with `OPERATION_COUNT`, a table of
   symbols (`char`) and a table of functions (`operation_fn`), both
   with designators, so each symbol sits next to its operation.
2. **Lookup.** `find_operation` searches the symbol table with a loop
   over the enum, and hands the result back through a pointer,
   returning `false` when no symbol matches (Chapter 26's pattern).
3. **Use.** `main` reads a line with `sscanf(line, "%d %c %d", ...)`,
   looks up the symbol, and calls `OPERATIONS[op](a, b)`: the element
   is a function pointer, and the brackets call it.

Division by zero is the one rule that belongs to one operation, so it
is the one place `main` names an operation: `op == OP_DIVIDE && b == 0`.
The check comes before the call, because integer division by zero
stops the program (Chapter 16).

**Worked solution.**

```c
// Homework 33, challenge -- solution.
//
// The operations are an enum, and two tables indexed by it hold the
// symbol and the function of each one. find_operation turns a symbol
// into an enum value by searching the symbol table; main then calls the
// function from the other table through an operation_fn. Division is
// the only operation that needs a check before the call, so it is the
// only place that names OP_DIVIDE.

#include <stdbool.h>
#include <stdio.h>

typedef int (*operation_fn)(int a, int b);

enum operation { OP_ADD, OP_SUBTRACT, OP_MULTIPLY, OP_DIVIDE, OPERATION_COUNT };

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

int multiply(int a, int b) {
    return a * b;
}

int divide(int a, int b) {
    return a / b;
}

static const char OPERATION_SYMBOLS[OPERATION_COUNT] = {
    [OP_ADD] = '+',
    [OP_SUBTRACT] = '-',
    [OP_MULTIPLY] = '*',
    [OP_DIVIDE] = '/',
};

static const operation_fn OPERATIONS[OPERATION_COUNT] = {
    [OP_ADD] = add,
    [OP_SUBTRACT] = subtract,
    [OP_MULTIPLY] = multiply,
    [OP_DIVIDE] = divide,
};

// Finds the operation for symbol. Returns false if there is none.
bool find_operation(char symbol, enum operation *op) {
    for (enum operation o = OP_ADD; o < OPERATION_COUNT; o++) {
        if (OPERATION_SYMBOLS[o] == symbol) {
            *op = o;
            return true;
        }
    }
    return false;
}

int main(void) {
    char line[50] = "";
    int a = 0;
    int b = 0;
    char symbol = ' ';
    enum operation op = OP_ADD;

    while (fgets(line, sizeof line, stdin) != NULL) {
        if (sscanf(line, "%d %c %d", &a, &symbol, &b) != 3) {
            puts("Write: number operator number");
            continue;
        }
        if (!find_operation(symbol, &op)) {
            printf("Unknown operator '%c'.\n", symbol);
            continue;
        }
        if (op == OP_DIVIDE && b == 0) {
            puts("Cannot divide by zero.");
            continue;
        }
        printf("%d %c %d = %d\n", a, symbol, b, OPERATIONS[op](a, b));
    }
    return 0;
}
```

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

Adding `%` for the remainder takes one enumerator, one function and one
line in each table. Nothing in `main` changes.

**Common mistakes.**

- `typedef int *operation_fn(int a, int b);` without the brackets
  around `*operation_fn`. That is the type of a function returning
  `int *`, and the table of them does not compile.
- `"%d%c %d"` without the space before `%c`. Unlike `%d`, `%c`
  does not skip spaces, so it reads the space after
  `7`, and `7 * 6` is rejected with `Write: number operator number`.
  Only `7*6` works. The space in `"%d %c %d"` skips any spaces first.
- Calling the function before the division check: `10 / 0` stops the
  program with `Floating point exception`.

## Done?

You can now name a set of values with `enum`, let GCC find a missing
`case`, index tables with an enum, give a function pointer type a name
with `typedef`, and store one of several kinds of value in a tagged
union. The next chapter, [Linked lists](34-linked-lists.html), builds a
list out of heap structs that point to each other.
