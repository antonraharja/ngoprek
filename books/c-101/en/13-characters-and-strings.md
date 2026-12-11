# 13. Characters and strings

Chapter 11 introduced `char`, a variable that holds one character, and
since Chapter 07 you have printed strings such as `"Hello, World!"`. This
chapter looks inside both. A character turns out to be a small number,
and a string turns out to be a row of characters with a marker at the
end. Knowing that explains most of what C does with text, including the
mistakes it lets you make.

Short examples show only the lines that go inside `main`. A complete
program still needs the `#include` lines, `int main(void)`, the braces
and `return 0;` around them.

## A `char` is a small number

Computers store numbers, not letters. To store text, every character is
given a number, its **character code**. The table used by C on every
common system starts with **ASCII**, which numbers 128 characters. A few
of them:

| Character | Code |
|---|---|
| `' '` (space) | 32 |
| `'0'` | 48 |
| `'7'` | 55 |
| `'A'` | 65 |
| `'B'` | 66 |
| `'Z'` | 90 |
| `'a'` | 97 |
| `'z'` | 122 |

A `char` variable holds that number. `%c` prints it as a character, `%d`
prints the same value as a number:

```c
char letter = 'A';
printf("%c is %d\n", letter, letter);
```

Output:

    A is 65

`'A'` in your code is just another way to write `65`. Because it is a
number, you can do arithmetic with it:

```c
printf("%c is %d\n", letter + 1, letter + 1);
```

Output:

    B is 66

This works because the table is in order: `'A'` to `'Z'` are 65 to 90
with no gaps, `'a'` to `'z'` are 97 to 122, and `'0'` to `'9'` are 48 to
57. Two facts follow from that:

- A lower-case letter is 32 more than its upper-case partner: `'a' - 'A'`
  is 32.
- The **character** `'7'` is not the **number** 7. Its code is 55. To get
  the value of a digit character, subtract the code of `'0'`:
  `'7' - '0'` is `55 - 48`, which is 7.

```c
char digit = '7';
printf("%c is %d\n", digit, digit);
printf("value of '7': %d\n", digit - '0');
```

Output:

    7 is 55
    value of '7': 7

::: note
Characters outside ASCII, such as `é` or `ü`, take more than one `char`
in a string and do not fit in a single `char` variable. This book sticks
to ASCII text.
:::

## Escape sequences as characters

Chapter 09 used escape sequences inside strings: `\n`, `\t`, `\"`, `\\`.
Each one is a single character, so each also works between single
quotes, and each has a code:

| Write | Character | Code |
|---|---|---|
| `'\n'` | new line | 10 |
| `'\t'` | tab | 9 |
| `'\''` | single quote | 39 |
| `'\\'` | backslash | 92 |
| `'\0'` | the **null character** | 0 |

A single quote between single quotes needs the backslash, `'\''`, the
same way a double quote inside a string needs `\"`. The last one,
`'\0'`, is the character with code 0. It prints nothing, and it has a
special job in strings, covered below.

```c
printf("tab %d, newline %d, end of string %d\n", '\t', '\n', '\0');
```

Output:

    tab 9, newline 10, end of string 0

::: try-this
Open `exercises/13/01-char-codes.c`. Compile and run it. Then change
`letter` to `'Y'` and run it again. What does `letter + 1` print now?
Try `'Z'` too: the character after `'Z'` in the table is not a letter.
:::

## Working with single characters: `<ctype.h>`

The header `<ctype.h>` has functions for single characters. Four of them
cover most needs:

| Function | Gives |
|---|---|
| `toupper(c)` | the upper-case version of `c`, or `c` unchanged if it is not a lower-case letter |
| `tolower(c)` | the lower-case version of `c`, or `c` unchanged if it is not an upper-case letter |
| `isalpha(c)` | "yes" if `c` is a letter |
| `isdigit(c)` | "yes" if `c` is one of `'0'` to `'9'` |

```c
#include <ctype.h>
```

```c
printf("%c %c\n", toupper('k'), tolower('K'));
printf("%c %c\n", toupper('7'), toupper('!'));
```

Output:

    K k
    7 !

`toupper` does not need to be told whether its character is a letter.
Anything that is not a lower-case letter comes back unchanged, so it is
safe to call on any character.

`isalpha` and `isdigit` answer a yes-or-no question, but they answer
with a number: 0 for "no" and some other number for "yes". Which other
number depends on the C library: on Linux, `isdigit('7')` gives 2048,
and other systems give other numbers. To get a clean answer, store it in a `bool`. Converting
any non-zero number to `bool` gives `true`, which prints as 1:

```c
bool seven_is_digit = isdigit('7');
bool k_is_digit = isdigit('k');
printf("isdigit('7'): %d\n", seven_is_digit);
printf("isdigit('k'): %d\n", k_is_digit);
```

Output:

    isdigit('7'): 1
    isdigit('k'): 0

These functions become more useful with `if` (Chapter 16), when the
program can act on the answer.

::: warn
`toupper` returns an `int`, not a `char`. `printf("%c", toupper('k'))`
is fine, because `%c` prints an `int` as a character. `%s` is not:
`toupper` gives one character, not a string.
:::

::: try-this
Open `exercises/13/02-ctype.c`. Compile and run it. Add lines that print
`toupper('z')`, `tolower('Q')` and `isalpha(' ')` (stored in a `bool`
first). Predict each output before you run it.
:::

## A string is a row of characters

C has no separate string type. A string is a row of `char` values, one
after the other in memory, ending with the null character `'\0'`. The
`'\0'` is how C knows where the text stops. The string `"Ana"` takes four
`char`s:

| Position | 0 | 1 | 2 | 3 |
|---|---|---|---|---|
| Character | `'A'` | `'n'` | `'a'` | `'\0'` |
| Code | 65 | 110 | 97 | 0 |

When you write `"Ana"` in your code, the compiler adds the `'\0'` for
you. You never type it in a string literal.

To keep a string in a variable, declare a **char array**: a variable
that holds a fixed number of `char`s.

```c
char name[20] = "Ana";
```

This reserves 20 `char`s named `name`. The first four get `'A'`, `'n'`,
`'a'` and `'\0'`. The rest are filled with `'\0'` too. The array can
later hold any text up to 19 characters long, because one place must
always stay free for the `'\0'`.

`printf` with `%s` and `puts` start at the first character and print
until they reach a `'\0'`:

```c
puts(name);    // Ana
```

You can leave the size out and let the compiler count:

```c
char name[] = "Ana";    // 4 chars: 3 letters and the '\0'
```

Then the array is exactly big enough for its first text, with no room to
grow.

::: note
A char array is one kind of **array**. Arrays of other types (`int`,
`double`, ...) come in Chapter 22, and how arrays relate to memory
addresses in Chapters 26 to 28. This chapter covers only what you need
to store and change text.
:::

## Leave room for the `'\0'`

The size in the brackets must count the `'\0'`. `"Ana"` needs 4 `char`s,
not 3. GCC warns when you forget:

```c
char name[3] = "Ana";
```

    name.c: In function 'main':
    name.c:4:20: warning: initializer-string for array of 'char' truncates NUL terminator but destination lacks 'nonstring' attribute (4 chars into 3 available) [-Wunterminated-string-initialization]
        4 |     char name[3] = "Ana";
          |                    ^~~~~

"NUL terminator" is the `'\0'`. `4 chars into 3 available` says the
text needs 4 and the array has 3. C allows this exact case, so it is a
warning, not an error: the array then holds `A`, `n`, `a` and no end
marker. `printf("%s", name)` keeps reading past the array into
whatever memory comes next, and prints garbage or stops the program.

::: note
GCC 14 and older say nothing about this exact case, where only the
`'\0'` is missing. If the text is longer still, every GCC version warns
with `initializer-string for array of 'char' is too long`.
:::

## `sizeof` and `strlen`

Two different questions:

- **`sizeof(name)`**: how many `char`s does the array hold? That is the
  size you declared, fixed when the program is compiled.
- **`strlen(name)`**: how long is the text in it now? `strlen` counts
  characters from the start until the `'\0'`, without counting the
  `'\0'` itself.

`strlen` comes from the header `<string.h>`, which Chapter 14 explores.
Both give a size, so both are printed with `%zu`.

```c
#include <string.h>
```

```c
char name[20] = "Ana";
printf("sizeof: %zu\n", sizeof(name));
printf("strlen: %zu\n", strlen(name));
```

Output:

    sizeof: 20
    strlen: 3

The 20 never changes. The 3 changes whenever the text does, which the
next sections do.

## Reading one position

`name[0]` is the `char` at position 0, the first one. Positions, also
called **indexes**, start at 0, so in a string of length 3 the letters
are at 0, 1 and 2, and the `'\0'` at 3.

```c
printf("name[0]: %c (%d)\n", name[0], name[0]);
printf("name[1]: %c (%d)\n", name[1], name[1]);
printf("name[2]: %c (%d)\n", name[2], name[2]);
printf("name[3]: %d\n", name[3]);
```

Output:

    name[0]: A (65)
    name[1]: n (110)
    name[2]: a (97)
    name[3]: 0

The last line prints the `'\0'` with `%d`, as a number, since as a
character it would print nothing visible.

::: try-this
Open `exercises/13/03-string-layout.c`. Compile and run it. Change the
text to `"Bo"` and run it again. Which lines change, and why does the
`name[2]` line now print `0`?
:::

## Changing one position

A position can also be assigned, like any variable:

```c
char word[10] = "planet";
word[5] = '\0';                 // plane
word[0] = 'c';
word[1] = 'r';                  // crane
word[0] = toupper(word[0]);     // Crane
```

Each change is one `char`. Writing `'\0'` at position 5 ends the text
there: the `t` is still in the array, but `puts` and `strlen` stop
before it. The full example prints the word and its length after each
step:

    planet (6)
    plane (5)
    crane (5)
    Crane (5)

::: warn
C does not check positions. `word` has positions 0 to 9; `word[10] =
'x';` writes outside the array, into memory that belongs to something
else, and GCC compiles it without a word. The program may print wrong
values, crash, or seem fine until later. Chapter 30 shows tools that
catch this. For now: every position you use must be less than the size
in the brackets.
:::

## A string cannot be assigned with `=`

`char name[20] = "Ana";` looks like an assignment, but it is an
**initializer**: it fills the array once, when it is created. Afterwards
`=` does not work on the whole array:

```c
char name[20] = "Ana";
puts(name);
name = "Bo";
```

    exercises/13/05-no-assign.c: In function 'main':
    exercises/13/05-no-assign.c:17:10: error: assignment to expression with array type
       17 |     name = "Bo";    // WRONG: a char array cannot be assigned with =
          |          ^

"Expression with array type" is `name`. In C an array as a whole cannot
be the left side of `=`. To put new text in it, the characters have to
be copied in one by one, ending with a `'\0'`. With what you know now,
that means one line per position. Chapter 14 shows `strcpy` and
`snprintf`, which do the copying for you.

::: try-this
Open `exercises/13/05-no-assign.c`. Compile it and read the error. Then
replace the wrong line with three lines that set `name[0]`, `name[1]`
and `name[2]` so the second `puts` prints `Bo`. Which character must
`name[2]` get?
:::

## `'A'` and `"A"` are different

Single quotes make one character. Double quotes make a string, even
when it holds a single letter:

- `'A'` is the number 65.
- `"A"` is two `char`s: `'A'` and `'\0'`.

`printf("%c", "A")` and `printf("%s", 'A')` are both mistakes, and GCC
warns about both. Match the quotes to the placeholder: `%c` with single
quotes, `%s` with double quotes.

## Homework

Homework files are in `exercises/13/homework/`. Each starter compiles
and runs as it is and prints a placeholder line. Replace that line with
your own code.

::: homework
### Problem 1 — Neighbours

Open `exercises/13/homework/01-neighbours.c`. The variable `letter` holds
`'G'`. Using only `letter`, `+` and `-`, print exactly:

    F G H
    G is 71

Then change `letter` to `'p'` and check that both lines follow it.

### Problem 2 — The value of a digit

Open `exercises/13/homework/02-digit-value.c`. The variable `digit` holds
the character `'7'`. Print exactly:

    '7' has code 55 and value 7
    7 x 3 = 21

computing every number from `digit`. Change `digit` to `'4'` and check
that both lines follow it.

### Problem 3 — Capital letter

Open `exercises/13/homework/03-capitalize.c`. The array `name` holds
`"keiko"`. Upper-case its first letter with `toupper`, then print
exactly:

    Keiko
    5 letters in an array of 20

using `strlen` and `sizeof` for the two numbers.

### Problem 4 — Room for the end

Open `exercises/13/homework/04-room-for-the-end.c`. It compiles with two
warnings. Fix the array sizes, without changing the text in quotes, so
that it compiles with no warnings and prints exactly:

    Jakarta (JKT)

### Challenge — Initials

Open `exercises/13/homework/05-initials.c`. `first` holds `"keiko"` and
`last` holds `"tanaka"`. Upper-case the first letter of each, and fill
the array `initials` position by position so that it holds the string
`"KT"`. Print exactly:

    Keiko Tanaka (KT)

Then change the names to `"bo"` and `"lee"` and check that the line
becomes `Bo Lee (BL)`.
:::

Stuck or finished? Open the
[homework solutions page](13-characters-and-strings-solutions.html).
