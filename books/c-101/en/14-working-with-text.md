# 14. Working with text

Chapter 13 showed what a string is: a char array with a `'\0'` at the
end of the text. Changing it one position at a time works, but copying a
whole name that way takes a line per letter. This chapter covers the
functions that work on whole strings: copying, joining and comparing
from **`<string.h>`**, building text with **`snprintf`**, and converting
between text and numbers.

Short examples show only the lines that go inside `main`. A complete
program still needs the `#include` lines, `int main(void)`, the braces
and `return 0;` around them.

## One rule for every function on this page

None of these functions knows how big your array is. A char array does
not carry its size with it; only you, through `sizeof`, know it. A
function that writes into an array keeps writing until its text is
done, whether the array has room or not. Writing past the end of an
array is called a **buffer overflow**: it overwrites other variables,
crashes the program, and is one of the most common security holes in C
programs.

So every time you write text into an array, ask: **is there room for
the text and the `'\0'`?** This chapter shows which functions let you
pass the size, and prefers those.

## Length: `strlen`

Chapter 13 introduced `strlen`. It counts the characters before the
`'\0'`:

```c
#include <string.h>
```

```c
char name[20] = "Keiko";
printf("%zu\n", strlen(name));   // 5
```

`strlen` walks the string from position 0 until it finds `'\0'`. If the
`'\0'` is missing, it keeps walking past the end of the array, which is
why Chapter 13 insisted on room for it.

## Copying: `strcpy`

`=` cannot put new text into an array. `strcpy(destination, source)`
copies the characters of `source` into `destination`, `'\0'` included:

```c
char name[20] = "Ana";
strcpy(name, "Keiko");
printf("%s (%zu letters)\n", name, strlen(name));
```

Output:

    Keiko (5 letters)

The destination comes first, the same order as `name = "Keiko"` would
have. `strcpy` is fine here: 5 letters and a `'\0'` fit in 20 `char`s.
It has no way to check that, though. Here is the same call with an
array that is too small:

```c
char tag[6];
strcpy(tag, "Christopher");
```

    overflow.c: In function 'main':
    overflow.c:6:5: warning: '__builtin_memcpy' writing 12 bytes into a region of size 6 overflows the destination [-Wstringop-overflow=]
        6 |     strcpy(tag, "Christopher");
          |     ^~~~~~~~~~~~~~~~~~~~~~~~~~
    overflow.c:5:10: note: destination object 'tag' of size 6
        5 |     char tag[6];
          |          ^~~

GCC caught it because both the text and the array size are written in
the code. (`__builtin_memcpy` is GCC's own name for the copy it turned
`strcpy` into.) Once the text comes from the user, as it will from
Chapter 15, GCC cannot know its length and says nothing. The program
then writes 12 `char`s into 6 places.

## Copying safely: `snprintf`

`snprintf` works like `printf`, but writes into an array instead of the
screen. It takes two extra arguments in front: the array and its size.

```c
snprintf(destination, size, format, values...);
```

It never writes more than `size` `char`s, and it always ends what it
wrote with a `'\0'`. If the text is too long, it is cut short to fit.
To copy one string, use the format `"%s"`:

```c
char long_name[] = "Christopher";
char tag[6];

int wanted = snprintf(tag, sizeof(tag), "%s", long_name);
printf("tag:    %s\n", tag);
printf("wanted %d characters, kept %zu\n", wanted, strlen(tag));
```

Output:

    tag:    Chris
    wanted 11 characters, kept 5

`tag` has 6 places, so it got 5 letters and the `'\0'`. Cut-off text is
still a bug, but a visible one: the program keeps running and the rest
of memory is untouched.

Pass the size as `sizeof(tag)`, not as a typed number. If you later make
`tag` bigger, `sizeof` follows and a typed `6` does not.

The result of `snprintf`, here stored in `wanted`, is the length the
whole text would have had. When it is equal to or larger than the size,
the text was cut. With `if` (Chapter 16) the program can check that and
react.

::: note
GCC warns when it can see that `snprintf` will cut text, for example
`snprintf(tag, sizeof(tag), "%s", "Christopher")` with the string
written directly in the call. The example keeps the long name in a
variable, the way real input arrives.
:::

::: try-this
Open `exercises/14/01-copy.c`. Compile and run it. Change `tag` to 12
`char`s and run it again. What is the smallest size that keeps the whole
name?
:::

## Building text with `snprintf`

Because `snprintf` takes a format string, everything from Chapter 09
works in it: `%s`, `%d`, `%f` and `%.2f`, `%c`, `%%`, widths and `-`.
That makes it the general tool for building text in an array, not only
for copying:

```c
char name[] = "Keiko";
int level = 7;
double hp = 95.5;
char grade = 'A';
int progress = 80;

char line[64];
snprintf(line, sizeof(line), "%-6s lvl %2d | %.1f HP | grade %c | %d%%",
         name, level, hp, grade, progress);
puts(line);
printf("(%zu characters)\n", strlen(line));
```

Output:

    Keiko  lvl  7 | 95.5 HP | grade A | 80%
    (39 characters)

One more marker is useful for codes and times: a `0` before the width
pads a number with zeros instead of spaces.

```c
char code[16];
snprintf(code, sizeof(code), "ID-%04d", 42);
puts(code);   // ID-0042
```

The line is built once and kept in `line`. It can be printed, measured
with `strlen`, or later written to a file (Chapter 36).

::: try-this
Open `exercises/14/02-build-line.c`. Compile and run it. Change `line`
to 20 `char`s and compile again. GCC now warns `directive output
truncated`, because it can work out that the text needs at least 39
`char`s. Run it anyway: the line is cut at 19 characters, and nothing
else breaks. Then set `line` back to 64 and change `%04d` to `%06d`.
:::

## Joining: `strcat` and `strncat`

`strcat(destination, source)` appends `source` to the end of the text
already in `destination`:

```c
char greeting[32] = "Hello, ";
strcat(greeting, "Keiko");
puts(greeting);   // Hello, Keiko
```

`strcat` finds the `'\0'` of `greeting`, writes `Keiko` from there, and
adds a new `'\0'`. It has the same problem as `strcpy`: it does not know
the size of `greeting`. The array must already have room for both texts
and the `'\0'`.

`strncat(destination, source, n)` adds a limit, but the limit is easy to
get wrong. `n` is the most characters taken from `source`, **not** the
size of `destination`. `strncat` always adds a `'\0'` after them, and
the text already in the array counts too. The correct limit is the free
room left:

```c
char word[10] = "fire";
strncat(word, "fighter", sizeof(word) - strlen(word) - 1);
printf("%s (%zu letters)\n", word, strlen(word));
```

Output:

    firefight (9 letters)

`sizeof(word)` is 10, `strlen(word)` is 4, and one place is kept for the
`'\0'`, so at most 5 characters are added. Passing `sizeof(word)` as the
limit is the classic mistake, and GCC warns about it:

    join.c: In function 'main':
    join.c:6:5: warning: 'strncat' specified bound 10 equals destination size [-Wstringop-overflow=]
        6 |     strncat(word, "fighter", sizeof(word));
          |     ^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

### The simpler way: `snprintf`

To join strings, `snprintf` is usually clearer: write the whole result
as one format string, and pass the size once.

```c
char first[] = "Keiko";
char last[] = "Tanaka";
char full[32];
snprintf(full, sizeof(full), "%s %s", first, last);
puts(full);   // Keiko Tanaka
```

There is no free-room arithmetic, the space between the names is in the
format, and the result cannot overflow `full`. In this book, text is
copied and joined with `snprintf`. `strcpy` and `strcat` appear in a lot
of existing C code, so you need to recognise them and check the sizes
around them.

::: try-this
Open `exercises/14/03-join.c`. Compile and run it. Add a middle name to
the `snprintf` line: a new array `middle` holding `"Mei"`, and the format
`"%s %s %s"`. Then shrink `full` to 10 `char`s and see where the name is
cut.
:::

## Comparing: `strcmp`

`strcmp(a, b)` compares two strings character by character, using the
character codes, and gives an `int`:

- **0** if the strings are equal,
- a **negative** number if `a` comes first,
- a **positive** number if `a` comes after `b`.

```c
char ana[] = "Ana";
char bo[] = "Bo";
char also_ana[] = "Ana";

printf("Ana vs Ana: %d\n", strcmp(ana, also_ana));
printf("Ana vs Bo:  %d\n", strcmp(ana, bo));
printf("Bo vs Ana:  %d\n", strcmp(bo, ana));
```

Output:

    Ana vs Ana: 0
    Ana vs Bo:  -1
    Bo vs Ana:  1

Only the sign is promised, not the exact number. These three examples
print 0, -1 and 1 everywhere, because `'A'` and `'B'` are one code
apart. `strcmp("Ana", "Anabel")` gives a negative number, but on Linux
that number is -98 and on other systems it can be -1. Treat any negative
result as "before" and any positive one as "after".

"Comes first" means by character code, not by dictionary order. All
upper-case letters (65 to 90) come before all lower-case letters (97 to
122), so `strcmp("Zoe", "ana")` is negative: `Zoe` sorts before `ana`.
And `"Ana"` and `"ana"` are not equal.

`strcmp` is how C checks whether two strings are the same. With `if`
(Chapter 16), a result of 0 is what the program tests for.

::: try-this
Open `exercises/14/04-compare.c`. Compile and run it. Add a line that
compares `"Ana"` with `"ana"`. Predict the sign before you run it.
:::

## Searching: later

`<string.h>` also has functions that search: `strchr` finds a character
in a string, and `strstr` finds a string inside another. Both give back
a **pointer**, the place in memory where the match is. Pointers come in
Chapter 26, and these two functions in Chapter 28, where their results
make sense.

## Text to numbers: `atoi` and `atof`

The text `"42"` is two characters, `'4'` and `'2'`, not the number 42.
To compute with it, convert it. `<stdlib.h>` has two simple functions:

- `atoi(text)` gives an `int` ("ASCII to integer").
- `atof(text)` gives a `double` ("ASCII to floating point").

```c
#include <stdlib.h>
```

```c
char age_text[] = "42";
char price_text[] = "3.75";

int age = atoi(age_text);
double price = atof(price_text);
printf("next year: %d\n", age + 1);
printf("two of them: %.2f\n", price * 2);
```

Output:

    next year: 43
    two of them: 7.50

Text arrives this way when the program reads input (Chapter 15) or a
file (Chapter 36), so this conversion comes up often.

`atoi` has a weakness. It reads digits until it meets a character that
does not belong to a number, and when there are no digits at all, it
gives 0:

```c
printf("%d %d %d\n", atoi("12abc"), atoi("abc"), atoi("0"));
```

Output:

    12 0 0

`atoi("abc")` and `atoi("0")` both give 0, so the program cannot tell
bad text from a real zero. Chapter 38 replaces `atoi` with `strtol`,
which reports what went wrong. Until then, use `atoi` and `atof` on text
that you know holds a number.

## Numbers to text: `snprintf`

The other direction is `snprintf` again, with a number placeholder:

```c
char year_text[8];
snprintf(year_text, sizeof(year_text), "%d", 2026);
printf("\"%s\" has %zu digits\n", year_text, strlen(year_text));
```

Output:

    "2026" has 4 digits

Now the number is text: its digits can be counted with `strlen`, read
one by one with `year_text[0]`, or joined with other text.

::: try-this
Open `exercises/14/05-text-and-numbers.c`. Compile and run it. Change
`price_text` to `"3,75"`, with a comma. What does `atof` give, and why?
:::

## Which tool for which job

| Job | Use |
|---|---|
| Length of the text | `strlen(s)` |
| Copy text into an array | `snprintf(dst, sizeof(dst), "%s", src)` |
| Join texts | `snprintf(dst, sizeof(dst), "%s %s", a, b)` |
| Build text with numbers | `snprintf(dst, sizeof(dst), format, ...)` |
| Compare two strings | `strcmp(a, b)`: 0 means equal |
| Text to `int` / `double` | `atoi(s)` / `atof(s)`, `strtol` from Chapter 38 |
| Number to text | `snprintf(dst, sizeof(dst), "%d", n)` |
| One character | `toupper`, `tolower`, `isalpha`, `isdigit` (Chapter 13) |

## Homework

Homework files are in `exercises/14/homework/`. Each starter compiles
and runs as it is and prints a placeholder line. Replace that line with
your own code.

::: homework
### Problem 1 — Full name

Open `exercises/14/homework/01-full-name.c`. Build `"Keiko Tanaka"` in
the array `full` with one `snprintf` call, from `first` and `last`. Then
print exactly:

    Keiko Tanaka (12 characters)

using `strlen` for the number.

### Problem 2 — Name tag

Open `exercises/14/homework/02-name-tag.c`. A name tag has room for 7
letters. Copy `long_name` into `tag` with `snprintf`, keep its result in
an `int`, and print exactly:

    Christo
    wanted 11, kept 7

### Problem 3 — Before or after

Open `exercises/14/homework/03-compare.c`. Before running anything,
write in a comment whether each of `strcmp(cat, cat2)`, `strcmp(bat,
cat)` and `strcmp(dog, cat)` gives a negative number, zero or a positive
number. Then print the three results, one per line, in the form
`cat vs cat: 0`, and check your predictions.

### Problem 4 — Price from text

Open `exercises/14/homework/04-price-from-text.c`. The quantity `"4"` and
the price `"3.50"` arrive as text. Convert them, multiply, and print
exactly:

    4 x 3.50 = 14.00

### Challenge — Badge code

Open `exercises/14/homework/05-badge.c`. From `first` (`"keiko"`) and
`number` (42), build in `badge` the first three letters of the name in
upper case, a dash, and the number padded with zeros to three digits,
with one `snprintf` call. Print exactly:

    KEI-042 (7 characters)

Then change `first` to `"amara"` and `number` to 7: the code must read
`AMA-007`.
:::

Stuck or finished? Open the
[homework solutions page](14-working-with-text-solutions.html).
