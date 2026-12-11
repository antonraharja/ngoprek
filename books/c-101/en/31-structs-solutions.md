# 31. Structs — Homework solutions

The `.c` solution files are in `exercises/31/homework/solutions/`.

## Problem 1 — Rectangles

**Problem.** Write functions that take a `struct rectangle` by value,
including one that returns a changed copy.

**How to think about it.** Every function here only needs the two
numbers, and the struct is 8 bytes, so passing it by value is the
simple choice. `scaled` is the `level_up` pattern: the parameter is a
copy, so the function may change it and return it, and the caller's
rectangle stays as it was. `same_size` is `same_player` with two `int`
members.

**Worked solution.**

```c
// Homework 31, problem 1 -- solution.
//
// Each function takes the rectangle by value: it only reads the two
// members. scaled changes its own copy and returns it, so the caller's
// rectangle stays as it was. same_size compares member by member,
// because == does not work on structs.

#include <stdbool.h>
#include <stdio.h>

struct rectangle {
    int width;
    int height;
};

int area(struct rectangle r) {
    return r.width * r.height;
}

int perimeter(struct rectangle r) {
    return 2 * (r.width + r.height);
}

// Returns r with both sides multiplied by factor.
struct rectangle scaled(struct rectangle r, int factor) {
    r.width *= factor;
    r.height *= factor;
    return r;
}

bool same_size(struct rectangle a, struct rectangle b) {
    return a.width == b.width && a.height == b.height;
}

void print_rectangle(struct rectangle r) {
    printf("%d x %d: area %d, perimeter %d\n", r.width, r.height, area(r), perimeter(r));
}

int main(void) {
    struct rectangle small = {.width = 3, .height = 4};
    struct rectangle big = scaled(small, 2);
    struct rectangle other = {.width = 6, .height = 8};

    print_rectangle(small);
    print_rectangle(big);

    bool small_big = same_size(small, big);
    bool big_other = same_size(big, other);
    printf("small and big same size: %d\n", small_big);
    printf("big and other same size: %d\n", big_other);
    return 0;
}
```

    3 x 4: area 12, perimeter 14
    6 x 8: area 48, perimeter 28
    small and big same size: 0
    big and other same size: 1

`print_rectangle` calls `area` and `perimeter` instead of computing
them again, so each formula is written once. `small` is still 3 by 4
after `scaled(small, 2)`: only the copy was doubled.

**Common mistakes.**

- `void scaled(struct rectangle r, int factor)` that changes `r` and
  returns nothing. The change is lost with the copy, as in
  `heal_copy`.
- `return a == b;` in `same_size`. The compiler stops with
  `invalid operands to binary ==`.
- Forgetting the `;` after the struct definition. The error points at
  the line after it.

## Problem 2 — Class scores

**Problem.** Keep four students, each with a name and three scores, in
one array, and find the best average.

**How to think about it.** One `struct student` holds what Chapter 23
needed two arrays for: a name and a row of scores. The array of
students is the table. The average of one student needs only that
student, so `student_average` takes one `struct student`. Finding the
best is the index search of Chapter 23, comparing averages.

**Worked solution.**

```c
// Homework 31, problem 2 -- solution.
//
// One array of struct student replaces a names array and a 2D scores
// array. student_average gets one whole student by value and reads its
// scores array. The best student is found by index, as in Chapter 23,
// comparing the averages.

#include <stdio.h>

struct student {
    char name[20];
    int scores[3];
};

double student_average(struct student s) {
    int total = 0;
    for (size_t i = 0; i < 3; i++) {
        total += s.scores[i];
    }
    return total / 3.0;
}

int main(void) {
    struct student class[4] = {
        {"Ana", {78, 85, 91}},
        {"Budi", {64, 70, 58}},
        {"Keiko", {88, 92, 95}},
        {"Mei", {90, 72, 81}},
    };
    size_t count = sizeof(class) / sizeof(class[0]);

    size_t best = 0;
    for (size_t i = 0; i < count; i++) {
        double average = student_average(class[i]);
        printf("%-6s %3d %3d %3d  average %.1f\n", class[i].name, class[i].scores[0],
               class[i].scores[1], class[i].scores[2], average);
        if (average > student_average(class[best])) {
            best = i;
        }
    }
    printf("Best: %s\n", class[best].name);
    return 0;
}
```

    Ana     78  85  91  average 84.7
    Budi    64  70  58  average 64.0
    Keiko   88  92  95  average 91.7
    Mei     90  72  81  average 81.0
    Best: Keiko

`total / 3.0` divides by a `double`, so the average keeps its fraction
(Chapter 12). The initialiser has one pair of braces per student and a
second pair inside for the scores array: `{"Ana", {78, 85, 91}}`.

The loop calls `student_average(class[best])` again in every round.
That is a little extra work for clearer code; keeping the best average
in a variable works too.

**Common mistakes.**

- `{"Ana", 78, 85, 91}` without the inner braces. GCC accepts it, since
  the values fill the members in order, but `-Wall` warns with
  `missing braces around initializer`.
- Integer division: `total / 3` gives 84 instead of 84.7.
- Starting `best` at an average of 0 instead of at index 0. That works
  here but fails for a list where every average could be negative;
  starting at the first element always works.

## Problem 3 — Fix the struct errors

**Problem.** Find and fix four mistakes with structs.

**How to think about it.** Compile, fix the first error, compile again.
The first round:

    exercises/31/homework/03-fix-structs.c:21:1: error: expected ';', identifier or '(' before 'void'
       21 | void print_item(struct item it) {
          | ^~~~
    exercises/31/homework/03-fix-structs.c: In function 'main':
    exercises/31/homework/03-fix-structs.c:27:5: error: unknown type name 'item'; use 'struct' keyword to refer to the type
       27 |     item rope = lamp;
          |     ^~~~
          |     struct 

followed by five more errors that all come from `rope` not being a
struct. Line 21 is the line after the struct definition: the `;` is
missing. After adding it and `struct` before `item`, the second round
shows the other two:

    exercises/31/homework/03-fix-structs.c: In function 'main':
    exercises/31/homework/03-fix-structs.c:28:15: error: assignment to expression with array type
       28 |     rope.name = "Rope";
          |               ^
    exercises/31/homework/03-fix-structs.c:33:14: error: invalid operands to binary == (have 'struct item' and 'struct item')
       33 |     if (lamp == rope) {
          |              ^~

**Worked solution.**

```c
// Homework 31, problem 3 -- solution.
//
// 1. A struct definition ends with a semicolon after the closing brace.
// 2. The type is struct item, with the keyword, not item.
// 3. An array member cannot be assigned; the name is copied with
//    snprintf into rope.name.
// 4. Structs have no ==. Two items are the same when every member is
//    equal, compared one at a time in same_item.

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

struct item {
    char name[20];
    int quantity;
};

void print_item(struct item it) {
    printf("%s: %d in stock\n", it.name, it.quantity);
}

bool same_item(struct item a, struct item b) {
    return strcmp(a.name, b.name) == 0 && a.quantity == b.quantity;
}

int main(void) {
    struct item lamp = {.name = "Lamp", .quantity = 12};
    struct item rope = lamp;
    snprintf(rope.name, sizeof(rope.name), "%s", "Rope");

    print_item(lamp);
    print_item(rope);

    if (same_item(lamp, rope)) {
        puts("Same item");
    } else {
        printf("%s and %s are different items\n", lamp.name, rope.name);
    }
    return 0;
}
```

    Lamp: 12 in stock
    Rope: 12 in stock
    Lamp and Rope are different items

The four fixes:

1. **`;` after the struct definition.**
2. **`struct item rope`**: the type name has two words.
3. **`snprintf(rope.name, sizeof(rope.name), "%s", "Rope");`**: a
   `char` array member is filled like any `char` array.
4. **`same_item(lamp, rope)`** instead of `==`, comparing the members
   one by one.

**Common mistakes.**

- Removing the comparison to make the error go away. The task says to
  keep every feature.
- `strcmp(lamp.name, rope.name) == 0` as the whole test. That compares
  only the names; it is right if "same item" means "same name", but the
  function should then be called `same_name`.
- Fixing all errors in the list at once. Most of the first round's
  errors disappear with the first two fixes.

## Problem 4 — Sort the inventory

**Problem.** Sort an array of structs with `qsort`, by two different
orders.

**How to think about it.** One array, two compare functions. Each
starts like `compare_word_counts`: copy the two elements out of the
`const void *` pointers. `by_price` is two keys: price first, name
when the prices are equal. `by_value` computes `price * quantity` for
each side and compares the results, larger first.

**Worked solution.**

```c
// Homework 31, problem 4 -- solution.
//
// Two compare functions for the same array. Each copies the two
// elements out of the const void pointers, as compare_ints does with
// int in Chapter 27. by_price breaks ties with strcmp on the names;
// by_value computes price * quantity for both and puts the larger
// first.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct item {
    char name[20];
    int price;
    int quantity;
};

int by_price(const void *a, const void *b) {
    struct item left = *(const struct item *) a;
    struct item right = *(const struct item *) b;
    if (left.price < right.price) {
        return -1;
    }
    if (left.price > right.price) {
        return 1;
    }
    return strcmp(left.name, right.name);
}

int by_value(const void *a, const void *b) {
    struct item left = *(const struct item *) a;
    struct item right = *(const struct item *) b;
    int left_value = left.price * left.quantity;
    int right_value = right.price * right.quantity;
    if (left_value > right_value) {
        return -1;
    }
    if (left_value < right_value) {
        return 1;
    }
    return 0;
}

void print_items(const char *title, const struct item items[], size_t count) {
    printf("%s:\n", title);
    for (size_t i = 0; i < count; i++) {
        printf("  %-8s %4d x %2d = %5d\n", items[i].name, items[i].price, items[i].quantity,
               items[i].price * items[i].quantity);
    }
}

int main(void) {
    struct item items[5] = {
        {"Rope", 150, 4},
        {"Lamp", 900, 2},
        {"Torch", 150, 10},
        {"Map", 300, 1},
        {"Bread", 25, 30},
    };
    size_t count = sizeof(items) / sizeof(items[0]);

    qsort(items, count, sizeof(items[0]), by_price);
    print_items("By price", items, count);

    qsort(items, count, sizeof(items[0]), by_value);
    print_items("By stock value", items, count);
    return 0;
}
```

    By price:
      Bread      25 x 30 =   750
      Rope      150 x  4 =   600
      Torch     150 x 10 =  1500
      Map       300 x  1 =   300
      Lamp      900 x  2 =  1800
    By stock value:
      Lamp      900 x  2 =  1800
      Torch     150 x 10 =  1500
      Bread      25 x 30 =   750
      Rope      150 x  4 =   600
      Map       300 x  1 =   300

Rope and Torch cost the same, so `strcmp` puts Rope first. In the
second order no two values are equal, so `by_value` needs no second
key.

**Common mistakes.**

- `return left.price - right.price;`. It works for these prices, and
  fails when the subtraction overflows (Chapter 27). Compare with `<`
  and `>`.
- `sizeof(struct item *)` or `sizeof(items)` as the element size.
  `qsort` needs the size of one element, `sizeof(items[0])`.
- `(const int *) a` in the compare function, copied from
  `compare_ints`. The elements are `struct item`, so the pointer must
  be a `const struct item *`.

## Challenge — Dates

**Problem.** Add a number of days to a date.

**How to think about it.** Adding 40 days at once needs to know how
long each month on the way is. Adding one day is easy: the day goes up
by 1, and if it goes past the end of the month, it becomes 1 and the
month goes up; if the month goes past 12, it becomes 1 and the year
goes up. So `next_day` does one step, and `date_add` repeats it. Each
takes a `struct date` by value and returns the changed copy.

`days_in_month` needs the leap year rule: divisible by 4, except
centuries, except every 400 years. And before any of it runs, the
input must be a real date, so `valid_date` checks the month first and
the day against `days_in_month` second.

**Worked solution.**

```c
// Homework 31, challenge -- solution.
//
// next_day works on a copy and returns it: add one day, and when the
// day passes the end of the month, go to day 1 of the next month; when
// the month passes 12, go to January of the next year. date_add calls
// it days times. valid_date checks the parts before anything else uses
// them, so days_in_month never sees month 0 or 13.

#include <stdbool.h>
#include <stdio.h>

struct date {
    int year;
    int month;
    int day;
};

bool is_leap_year(int year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

int days_in_month(int year, int month) {
    const int DAYS[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && is_leap_year(year)) {
        return 29;
    }
    return DAYS[month - 1];
}

bool valid_date(struct date d) {
    if (d.year < 1 || d.month < 1 || d.month > 12 || d.day < 1) {
        return false;
    }
    return d.day <= days_in_month(d.year, d.month);
}

struct date next_day(struct date d) {
    d.day++;
    if (d.day > days_in_month(d.year, d.month)) {
        d.day = 1;
        d.month++;
        if (d.month > 12) {
            d.month = 1;
            d.year++;
        }
    }
    return d;
}

struct date date_add(struct date d, int days) {
    for (int i = 0; i < days; i++) {
        d = next_day(d);
    }
    return d;
}

void print_date(struct date d) {
    printf("%04d-%02d-%02d", d.year, d.month, d.day);
}

int main(void) {
    char line[50] = "";
    struct date start = {0};
    int days = 0;

    printf("Date (YYYY-MM-DD): ");
    if (fgets(line, sizeof line, stdin) == NULL) {
        printf("\n");
        return 1;
    }
    if (sscanf(line, "%d-%d-%d", &start.year, &start.month, &start.day) != 3 ||
        !valid_date(start)) {
        puts("Not a valid date.");
        return 1;
    }

    printf("Days to add: ");
    if (fgets(line, sizeof line, stdin) == NULL) {
        printf("\n");
        return 1;
    }
    if (sscanf(line, "%d", &days) != 1 || days < 0) {
        puts("Need a whole number of at least 0.");
        return 1;
    }

    print_date(start);
    printf(" + %d days = ", days);
    print_date(date_add(start, days));
    printf("\n");
    return 0;
}
```

Two runs, then a date that does not exist:

    Date (YYYY-MM-DD): 2024-02-27
    Days to add: 3
    2024-02-27 + 3 days = 2024-03-01

    Date (YYYY-MM-DD): 2023-12-30
    Days to add: 40
    2023-12-30 + 40 days = 2024-02-08

    Date (YYYY-MM-DD): 2023-02-29
    Not a valid date.

- **`sscanf(line, "%d-%d-%d", &start.year, &start.month, &start.day)`**
  writes straight into the members. `&start.year` is the address of the
  member `year` of `start`: `.` binds more tightly than `&`.
- **`DAYS[month - 1]`**: months are 1 to 12, the array indexes 0 to 11.
  `valid_date` makes sure this is never called with a month outside
  that range; `||` stops before `days_in_month` when the month is
  wrong.
- **`print_date(date_add(start, days))`**: the returned struct is
  passed straight to the next function, like any return value.
- **`%04d`** pads the year to four digits.

`date_add` takes one step per day, which is fast enough for any number
a person types. A version that skips whole months at a time is faster
but has more places for off-by-one mistakes.

**Common mistakes.**

- Checking `d.day > 31` instead of `days_in_month`. Then 2023-02-30 is
  accepted.
- Leap years as `year % 4 == 0` only. 1900 and 2100 are not leap
  years; 2000 is.
- `void next_day(struct date d)` that changes `d`. The caller's date
  never moves, and the loop runs without effect.

## Done?

You can now define struct types, initialise them with designated
initialisers, copy them with `=`, put them in arrays and inside each
other, pass them to functions and return them, compare them member by
member, and sort them with `qsort`. The next chapter, **Structs and
pointers**, passes structs by address, puts them on the heap, and
turns the growable list of Chapter 29 into one struct.
