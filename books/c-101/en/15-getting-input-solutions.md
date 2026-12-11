# 15. Getting input — Homework solutions

The `.c` solution files are in `exercises/15/homework/solutions/`.

## Problem 1 — Greet by name

**Problem.** Prompt, read a full name, greet with an exclamation mark.

**How to think about it.** A name can contain a space, so `scanf("%s")`
is out: it stops at the space. `fgets` reads the whole line. It keeps the
newline, so remove it before printing, or the `!` lands on the next line.
Declare the array large enough for any name you expect.

**Worked solution.**

```c
// Homework 15, problem 1 -- solution.
//
// fgets reads the whole line, spaces included, and keeps the newline
// at the end. strcspn finds where the newline is, and writing '\0'
// there ends the string one character earlier.

#include <stdio.h>
#include <string.h>

int main(void) {
    char name[50] = "";

    printf("Full name: ");
    fgets(name, sizeof name, stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("Hello, %s!\n", name);
    return 0;
}
```

Typing `Keiko Tanaka`, the output is:

    Full name: Keiko Tanaka
    Hello, Keiko Tanaka!

**Common mistakes.**

- Skipping the `strcspn` line. The newline stays in `name`, and the
  output is `Hello, Keiko Tanaka` with `!` alone on the line below.
- Writing `fgets(&name, ...)`. A `char` array takes no `&`. GCC stops
  with `passing argument 1 of 'fgets' from incompatible pointer type`.
- Writing `"\n"` as `'\n'` in `strcspn`. Its second argument is a string,
  in double quotes. GCC stops with `passing argument 2 of 'strcspn' makes
  pointer from integer without a cast`.
- Forgetting `#include <string.h>`. GCC stops with `implicit declaration
  of function 'strcspn'`.

## Problem 2 — Sum of two

**Problem.** Read two numbers on separate lines; print `a + b = c`.

**How to think about it.** Two prompts, two `fgets` calls, two `atoi`
calls. One `line` array is enough if each answer is converted before the
next `fgets` overwrites it. `atoi` stops at the newline, so the
`strcspn` step is not needed for numbers.

**Worked solution.**

```c
// Homework 15, problem 2 -- solution.
//
// One line buffer is enough: each number is converted with atoi
// before the next fgets overwrites the buffer. atoi stops at the
// newline, so it does not need to be removed first.

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";

    printf("First number:  ");
    fgets(line, sizeof line, stdin);
    int a = atoi(line);

    printf("Second number: ");
    fgets(line, sizeof line, stdin);
    int b = atoi(line);

    printf("%d + %d = %d\n", a, b, a + b);
    return 0;
}
```

Typing `3` and `4`, the output is:

    First number:  3
    Second number: 4
    3 + 4 = 7

**Common mistakes.**

- Reading both lines first and converting afterwards, with one array.
  The second `fgets` overwrites the first answer, so both numbers come
  out as the second one: `4 + 4 = 8`.
- Printing `line` with `%d`. `line` is text; `%d` needs the `int` that
  `atoi` gives back. GCC warns about the type.
- Forgetting `#include <stdlib.h>`. GCC stops with `implicit declaration
  of function 'atoi'`.
- Typing `3.7`. `atoi` stops at the point and gives `3`, without a
  message.

## Problem 3 — The skipped question

**Problem.** The name question never waits. Fix how the level is read.

**How to think about it.** Follow the queue. The user types `7` and
Enter, so the queue holds `7\n`. `scanf("%d")` takes `7` and leaves the
`\n`. The `fgets` for the name finds that `\n` at once and returns an
empty line, so the output starts with an empty name:

    Level: 7
    Name:   is level 7.

The fix is the pattern from the chapter: read the level with `fgets`
too, into a separate array, and convert it with `atoi`. `fgets` takes the
whole line including the `\n`, so the queue is empty when the name
question comes.

**Worked solution.**

```c
// Homework 15, problem 3 -- solution.
//
// scanf("%d") stopped before the newline, and fgets read that newline
// as an empty answer. Reading the level with fgets as well takes the
// whole line, newline included, so the name question waits.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    int level = 0;
    char name[50] = "";
    char line[50] = "";

    printf("Level: ");
    fgets(line, sizeof line, stdin);
    level = atoi(line);

    printf("Name:  ");
    fgets(name, sizeof name, stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("%s is level %d.\n", name, level);
    return 0;
}
```

Typing `7` and `Keiko Tanaka`, the output is:

    Level: 7
    Name:  Keiko Tanaka
    Keiko Tanaka is level 7.

**Common mistakes.**

- Reading the level into `name` and converting from there. It works, but
  only because the name is read after the conversion. A separate `line`
  array keeps the two jobs apart.
- Changing the name to `scanf("%49s", name)` instead. The question then
  waits, but `Keiko Tanaka` becomes `Keiko`.

## Problem 4 — Rectangle

**Problem.** Read width and height from one line; print area and
perimeter.

**How to think about it.** One line, two values: `fgets` reads the line,
then `sscanf` takes two `%d` out of it. Each variable gets a `&`, as with
`scanf`. The perimeter is the four sides: `2 * (width + height)`. The
parentheses make the addition happen first.

**Worked solution.**

```c
// Homework 15, problem 4 -- solution.
//
// sscanf works like scanf, but reads from a string instead of the
// keyboard. "%d %d" takes two whole numbers separated by spaces.

#include <stdio.h>

int main(void) {
    char line[50] = "";
    int width = 0;
    int height = 0;

    printf("Width and height: ");
    fgets(line, sizeof line, stdin);
    sscanf(line, "%d %d", &width, &height);

    printf("Area: %d\n", width * height);
    printf("Perimeter: %d\n", 2 * (width + height));
    return 0;
}
```

Typing `4 5`, the output is:

    Width and height: 4 5
    Area: 20
    Perimeter: 18

**Common mistakes.**

- Forgetting `&` before `width` or `height`. GCC warns `format '%d'
  expects argument of type 'int *'`, as in the chapter.
- Typing `4,5`. The format string has a space between the two `%d`, not a
  comma, so `sscanf` stops at the comma. `width` is `4`, `height` keeps
  its `0`, and the program prints `Area: 0` and `Perimeter: 8`.
- Writing `2 * width + height`. Multiplication goes first, so this is
  `8 + 5 = 13`.

## Challenge — BMI

**Problem.** Read a name, a height and a weight; print the BMI to one
decimal place.

**How to think about it.** Three answers, each on its own line. The name
is text, so it needs the `strcspn` step. Height and weight have decimal
points, so they go through `atof` into `double` variables. `%.1f` prints
one digit after the point. The prompts are padded with spaces so the
answers line up.

**Worked solution.**

```c
// Homework 15, challenge -- solution.
//
// The name is read as text and cleaned with strcspn. Height and weight
// are decimals, so they are converted with atof into doubles.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    char name[50] = "";
    char line[50] = "";

    printf("Name:             ");
    fgets(name, sizeof name, stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("Height in metres: ");
    fgets(line, sizeof line, stdin);
    double height = atof(line);

    printf("Weight in kg:     ");
    fgets(line, sizeof line, stdin);
    double weight = atof(line);

    double bmi = weight / (height * height);
    printf("%s, your BMI is %.1f\n", name, bmi);
    return 0;
}
```

Typing `Keiko Tanaka`, `1.78` and `72.5`, the output is:

    Name:             Keiko Tanaka
    Height in metres: 1.78
    Weight in kg:     72.5
    Keiko Tanaka, your BMI is 22.9

**Common mistakes.**

- Using `atoi` for the height. `1.78` becomes `1`, and the BMI comes out
  as `72.5`.
- Typing letters for the height. `atof` gives `0.0`, the division is by
  zero, and the BMI prints as `inf` ("infinity"). Dividing a `double` by
  zero does not stop the program; dividing an `int` by zero does
  (Chapter 12).
- Entering the height in centimetres (`178`). The BMI prints as `0.0`.
- Forgetting the parentheses: `weight / height * height` divides by the
  height and then multiplies by it again, which gives the weight back.

## Done?

Every Part 3 chapter is done. The mini-project, the
[Character Sheet](project-02-character-sheet.html), uses everything from
chapters 11 to 15.
