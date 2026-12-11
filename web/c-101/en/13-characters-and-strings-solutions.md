# 13. Characters and strings — Homework solutions

The `.c` solution files are in `exercises/13/homework/solutions/`.

## Problem 1 — Neighbours

**Problem.** Print the letters before and after `letter`, and its code.

**How to think about it.** A `char` is a number, and the letters are in
order in the table. So `letter - 1` is the code of the letter before it
and `letter + 1` the code of the letter after it. `%c` prints a code as
a character, `%d` as a number. The same value goes to both placeholders
in the second line.

**Worked solution.**

```c
// Homework 13, problem 1 -- solution.
//
// A char is a number, so letter - 1 and letter + 1 are the codes of
// the letters before and after it. %c shows a code as a character,
// %d as a number.

#include <stdio.h>

int main(void) {
    char letter = 'G';

    printf("%c %c %c\n", letter - 1, letter, letter + 1);
    printf("%c is %d\n", letter, letter);
    return 0;
}
```

Output:

    F G H
    G is 71

With `letter` set to `'p'` it prints `o p q` and `p is 112`.

**Common mistakes.**

- Typing `'F'` and `'H'` instead of computing them. The output is right
  for `'G'` and wrong for every other letter.
- Printing `letter + 1` with `%d`. That prints `72`, the code, not the
  letter.
- Writing `letter++` to get the next letter. That changes `letter`
  itself, so the next line prints `H is 72`.

## Problem 2 — The value of a digit

**Problem.** Print the code and the value of a digit character, then use
the value in a calculation.

**How to think about it.** The code of `'7'` is 55, which is what `%d`
prints for `digit`. The value 7 is how far `'7'` is from `'0'` in the
table, so it is `digit - '0'`. Store that in an `int` once and use it in
both lines. The single quotes around `%c` in the first line are ordinary
text in the format string.

**Worked solution.**

```c
// Homework 13, problem 2 -- solution.
//
// The digit characters '0' to '9' have the codes 48 to 57, in order,
// so digit - '0' is the value of the digit.

#include <stdio.h>

int main(void) {
    char digit = '7';
    int value = digit - '0';

    printf("'%c' has code %d and value %d\n", digit, digit, value);
    printf("%d x 3 = %d\n", value, value * 3);
    return 0;
}
```

Output:

    '7' has code 55 and value 7
    7 x 3 = 21

**Common mistakes.**

- Computing `digit * 3`. That multiplies the code: 55 times 3 is 165.
- Subtracting `0` instead of `'0'`. `digit - 0` is still 55; the quotes
  make the difference.
- Subtracting `48`. It gives the right answer, but `'0'` says why, and
  a reader does not have to know the table to follow it.

## Problem 3 — Capital letter

**Problem.** Upper-case the first letter of a string, then print its
length and the size of the array.

**How to think about it.** The first letter is `name[0]`. `toupper`
gives the upper-case version but does not change anything by itself, so
the result has to be stored back into `name[0]`. After that, `strlen`
counts the 5 letters and `sizeof` gives the 20 from the declaration.

**Worked solution.**

```c
// Homework 13, problem 3 -- solution.
//
// name[0] is the first letter. toupper gives its upper-case version,
// which is stored back in the same position. strlen counts the text,
// sizeof the whole array.

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char name[20] = "keiko";

    name[0] = toupper(name[0]);
    printf("%s\n", name);
    printf("%zu letters in an array of %zu\n", strlen(name), sizeof(name));
    return 0;
}
```

Output:

    Keiko
    5 letters in an array of 20

**Common mistakes.**

- Calling `toupper(name[0]);` on its own line. It returns the capital
  letter, nothing stores it, and the name stays `keiko`.
- Using `name[1]` for the first letter. Positions start at 0.
- Printing the sizes with `%d`. GCC warns that the argument has type
  `size_t`, the type of sizes; `%zu` is the matching placeholder.

## Problem 4 — Room for the end

**Problem.** Fix two arrays that are too small for their text.

**How to think about it.** Count the characters and add one for the
`'\0'`. `"Jakarta"` is 7 letters, so it needs 8. `"JKT"` is 3, so it
needs 4. Read the warnings: `8 chars into 4 available` and `4 chars into
3 available` give the numbers directly. Leaving the brackets empty,
`char city[] = "Jakarta";`, also works, because the compiler then counts
for you.

**Worked solution.**

```c
// Homework 13, problem 4 -- solution.
//
// "Jakarta" is 7 characters plus the '\0', so it needs 8 chars;
// "JKT" needs 4.

#include <stdio.h>

int main(void) {
    char city[8] = "Jakarta";
    char code[4] = "JKT";

    printf("%s (%s)\n", city, code);
    return 0;
}
```

Output:

    Jakarta (JKT)

**Common mistakes.**

- Setting the size to the number of letters, 7 and 3. The second
  warning, the one about the `NUL terminator`, stays, and the output can
  still contain garbage after `JKT`.
- Running the program before fixing it and trusting the output. With the
  warnings, the strings have no `'\0'` and `%s` reads past them; on one
  run the line came out as `Jaka (JKTJaka)`.

## Challenge — Initials

**Problem.** Capitalise two names and build a two-letter string from
their first letters.

**How to think about it.** Do it in three steps. First, `toupper` on
position 0 of each name, stored back. Second, copy those two letters
into `initials[0]` and `initials[1]`. Third, the step that is easy to
forget: a string needs its end marker, so `initials[2]` gets `'\0'`.
That is why `initials` has 3 places for 2 letters.

**Worked solution.**

```c
// Homework 13, challenge -- solution.
//
// Each name's first letter is at position 0. After upper-casing,
// those two letters go into initials[0] and initials[1], and
// initials[2] gets the '\0' that ends the string.

#include <ctype.h>
#include <stdio.h>

int main(void) {
    char first[20] = "keiko";
    char last[20] = "tanaka";
    char initials[3];

    first[0] = toupper(first[0]);
    last[0] = toupper(last[0]);

    initials[0] = first[0];
    initials[1] = last[0];
    initials[2] = '\0';

    printf("%s %s (%s)\n", first, last, initials);
    return 0;
}
```

Output:

    Keiko Tanaka (KT)

**Common mistakes.**

- Leaving out `initials[2] = '\0';`. The array then has no end marker,
  and `%s` prints whatever follows it in memory.
- Writing `initials = "KT";`. Arrays cannot be assigned with `=`; this
  is the error from the chapter.
- Filling `initials` before capitalising the names. The initials then
  come out as `kt`.

## Done?

You now know what a string is made of. The next chapter, **Working with
text**, uses `<string.h>` and `snprintf` to copy, join, compare and
build strings without doing it one character at a time.
