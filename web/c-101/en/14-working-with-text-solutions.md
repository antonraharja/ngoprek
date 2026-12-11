# 14. Working with text — Homework solutions

The `.c` solution files are in `exercises/14/homework/solutions/`.

## Problem 1 — Full name

**Problem.** Join two names into one array with `snprintf`, then print
it with its length.

**How to think about it.** Write the result as a format string: first
name, a space, last name, so `"%s %s"`. The array comes first, then its
size as `sizeof(full)`, then the format and the two names. `strlen`
counts the result, space included.

**Worked solution.**

```c
// Homework 14, problem 1 -- solution.
//
// One snprintf call joins the two names with a space between them,
// and never writes past the end of full.

#include <stdio.h>
#include <string.h>

int main(void) {
    char first[] = "Keiko";
    char last[] = "Tanaka";
    char full[32] = "";

    snprintf(full, sizeof(full), "%s %s", first, last);
    printf("%s (%zu characters)\n", full, strlen(full));
    return 0;
}
```

Output:

    Keiko Tanaka (12 characters)

**Common mistakes.**

- Forgetting the space in the format: `"%s%s"` gives `KeikoTanaka`.
- Using `strcpy` and `strcat`. It works here, but it takes three calls
  (copy, add the space, add the last name), and none of them checks the
  size of `full`.
- Passing `sizeof(first)` as the size. That is the size of the wrong
  array, 6, and the name is cut to `Keiko`.

## Problem 2 — Name tag

**Problem.** Copy a long name into a small array and report how much
was kept.

**How to think about it.** Room for 7 letters means 8 `char`s, because
of the `'\0'`; the starter declares `tag[8]`. `snprintf` with `"%s"`
copies what fits. Its result is the length of the full text, 11, and
`strlen(tag)` is the length of what was kept, 7.

**Worked solution.**

```c
// Homework 14, problem 2 -- solution.
//
// tag holds 8 chars: 7 letters and the '\0'. snprintf keeps what fits
// and returns the length the whole text would have had.

#include <stdio.h>
#include <string.h>

int main(void) {
    char long_name[] = "Christopher";
    char tag[8] = "";

    int wanted = snprintf(tag, sizeof(tag), "%s", long_name);
    puts(tag);
    printf("wanted %d, kept %zu\n", wanted, strlen(tag));
    return 0;
}
```

Output:

    Christo
    wanted 11, kept 7

**Common mistakes.**

- Printing `sizeof(tag)` as the kept length. That is 8, the size of the
  array, not the length of the text in it.
- Printing `wanted` with `%zu`. `snprintf` returns an `int`, so it is
  `%d`; `strlen` returns a size, so it is `%zu`.
- Using `strcpy(tag, long_name)`. It writes 12 `char`s into 8 places.
  GCC does not warn here, because the name is in a variable.

## Problem 3 — Before or after

**Problem.** Predict, then print, three `strcmp` results.

**How to think about it.** `strcmp` looks at the first position where
the strings differ. `cat` and `cat` never differ, so 0. `bat` and `cat`
differ at position 0: `'b'` (98) is less than `'c'` (99), so `bat` comes
first and the result is negative. `dog` and `cat` differ at position 0
too, `'d'` is more than `'c'`, so the result is positive.

**Worked solution.**

```c
// Homework 14, problem 3 -- solution.
//
// Predictions:
//   cat vs cat: zero, the strings are equal.
//   bat vs cat: negative, 'b' comes before 'c'.
//   dog vs cat: positive, 'd' comes after 'c'.

#include <stdio.h>
#include <string.h>

int main(void) {
    char cat[] = "cat";
    char cat2[] = "cat";
    char bat[] = "bat";
    char dog[] = "dog";

    printf("cat vs cat: %d\n", strcmp(cat, cat2));
    printf("bat vs cat: %d\n", strcmp(bat, cat));
    printf("dog vs cat: %d\n", strcmp(dog, cat));
    return 0;
}
```

Output:

    cat vs cat: 0
    bat vs cat: -1
    dog vs cat: 1

**Common mistakes.**

- Reading the result as "true or false". 0 means *equal*, the opposite
  of what many expect from a 0.
- Expecting always -1 or 1. Here the differing letters are one code
  apart, so that is what prints, but only the sign is promised. With
  `"ant"` in place of `"bat"`, Linux prints -2.
- Swapping the arguments. `strcmp(cat, bat)` is positive: the sign
  describes the first argument relative to the second.

## Problem 4 — Price from text

**Problem.** Convert two pieces of text to numbers and compute with them.

**How to think about it.** The quantity is a whole number, so `atoi`
into an `int`. The price has a decimal point, so `atof` into a
`double`. After that they are ordinary numbers. `qty * price` mixes an
`int` and a `double`, and the result is a `double` (Chapter 12), printed
with `%.2f`.

**Worked solution.**

```c
// Homework 14, problem 4 -- solution.
//
// atoi turns "4" into the int 4, atof turns "3.50" into the double
// 3.5. After that they are ordinary numbers.

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char qty_text[] = "4";
    char price_text[] = "3.50";

    int qty = atoi(qty_text);
    double price = atof(price_text);

    printf("%d x %.2f = %.2f\n", qty, price, qty * price);
    return 0;
}
```

Output:

    4 x 3.50 = 14.00

**Common mistakes.**

- Using `atoi` for the price. It stops at the `.` and gives 3, so the
  line reads `4 x 3.00 = 12.00`.
- Forgetting `#include <stdlib.h>`. GCC reports `implicit declaration of
  function 'atoi'`, the message from Chapter 10.
- Multiplying the text: `qty_text * 4` is not a number calculation, and
  GCC stops with an error.

## Challenge — Badge code

**Problem.** Build `KEI-042` from `"keiko"` and 42 with one `snprintf`
call.

**How to think about it.** Split the result into its parts: three
letters, a dash, three digits. The letters are positions 0, 1 and 2 of
`first`, each passed through `toupper` and printed with `%c`. The dash
is plain text in the format. The number needs a width of 3 padded with
zeros, `%03d`. So the format is `"%c%c%c-%03d"` with four values.

**Worked solution.**

```c
// Homework 14, challenge -- solution.
//
// toupper on positions 0, 1 and 2 gives the three letters; %c prints
// each one. %03d pads the number with zeros to three digits.

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char first[] = "keiko";
    int number = 42;
    char badge[16] = "";

    snprintf(badge, sizeof(badge), "%c%c%c-%03d",
             toupper(first[0]), toupper(first[1]), toupper(first[2]), number);
    printf("%s (%zu characters)\n", badge, strlen(badge));
    return 0;
}
```

Output:

    KEI-042 (7 characters)

With `"amara"` and 7 it prints `AMA-007 (7 characters)`.

**Common mistakes.**

- Using `%3d` instead of `%03d`. The number is padded with spaces:
  `KEI- 42`.
- Using `%s` for `toupper(...)`. `toupper` gives one character, so the
  placeholder is `%c`; GCC warns about the mismatch.
- Upper-casing `first` first, position by position, and then printing
  `%s`. That prints the whole name, `KEIKO-042`, not three letters.

## Done?

You can now copy, join, compare and build text, and move between text
and numbers. The next chapter, **Getting input**, reads text typed by
the user, which is where the size checks from this chapter start to
matter.
