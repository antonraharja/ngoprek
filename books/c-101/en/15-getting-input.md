# 15. Getting input

So far every value in your programs was written into the code. This
chapter reads what the user types into the terminal, so the same program
can work with different values each time it runs.

C has two main tools for this. `scanf` reads values straight into
variables, and `fgets` reads a whole line of text. Both are in
`<stdio.h>`. This chapter starts with `scanf`, shows where it goes wrong,
and ends with the pattern the rest of the book uses.

## Reading a number with `scanf`

Here is the whole program, from `exercises/15/01-read-age.c`:

```c
// Chapter 15 example: read a whole number with scanf.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-age exercises/15/01-read-age.c
// Run:     .\read-age.exe

#include <stdio.h>

int main(void) {
    int age = 0;

    printf("How old are you? ");
    scanf("%d", &age);

    printf("Next year you will be %d.\n", age + 1);
    return 0;
}
```

Compile and run it. It prints the question and waits. Type `14` and press
**Enter**:

    How old are you? 14
    Next year you will be 15.

The `14` on the first line is what you typed. The program does not print
it; the terminal shows your typing as you type.

Three things are new:

- **The prompt has no `\n`.** `printf("How old are you? ")` leaves the
  cursor at the end of the question, so the answer is typed on the same
  line. The space before the closing quote keeps the answer away from the
  question mark.
- **`scanf("%d", &age)`** waits until the user presses Enter, then reads
  a whole number and stores it in `age`. The name stands for "scan
  formatted". Its format string uses the same placeholders as `printf`,
  but in the other direction: `%d` in `printf` prints a number, `%d` in
  `scanf` reads one.
- **The `&` before `age`.** `printf` only needs the value of `age`.
  `scanf` has to change `age`, so it needs to know *where* `age` is kept.
  `&age` tells `scanf` where to store the value. Chapter 26 explains what
  `&` really does; for now, write `&` before a number variable you pass to
  `scanf`.

Forgetting the `&` is a common mistake. GCC warns about it:

    exercises/15/01-read-age.c:11:13: warning: format '%d' expects argument of type 'int *', but argument 2 has type 'int' [-Wformat=]

`int *` is the type of "the place where an int is kept", which Chapter 26
covers. Do not run a program with this warning: `scanf` would store the
number in a random place in memory, and the program can crash.

For a `double`, `scanf` needs `%lf`, not the `%f` that `printf` uses.
With `%f` GCC warns `format '%f' expects argument of type 'float *', but
argument 2 has type 'double *'` and even suggests `%lf` under the code.

::: note
**Why the prompt appears before the program waits.** `printf` does not
always send text to the screen at once. It can collect it in a waiting
area, called a *buffer*, and send it later, usually at a `\n`. A prompt
has no `\n`. In the PowerShell terminal of VS Code, and in Linux
terminals, the prompt still appears before the program waits for input,
so this book writes prompts with a plain `printf` and nothing else. If
you run a program somewhere where the question appears only after you
have typed the answer (the MSYS2 terminal window can do this), put
`fflush(stdout);` on the line after the prompt. It sends whatever
`printf` is holding to the screen immediately.
:::

::: try-this
Run `exercises/15/01-read-age.c` again and type `abc` instead of a
number. Then run it and type `14 years`. Compare the two outputs with
the warning at the end of this chapter.
:::

## Reading a word with `%s`

`%s` reads text into a `char` array. Here is
`exercises/15/02-read-word.c`:

```c
// Chapter 15 example: read one word with scanf and a width.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-word exercises/15/02-read-word.c
// Run:     .\read-word.exe

#include <stdio.h>

int main(void) {
    char name[20] = "";

    printf("What is your name? ");
    scanf("%19s", name);

    printf("Hello, %s!\n", name);
    return 0;
}
```

    What is your name? Keiko
    Hello, Keiko!

Two details differ from `%d`:

- **No `&` before `name`.** A `char` array is passed without `&`.
  Chapter 27 explains why. Write `&` for `int` and `double` variables, and
  leave it off for `char` arrays.
- **The `19` in `%19s`** is a maximum: read at most 19 characters. The
  array has room for 20, and one of them is needed for the `'\0'` that
  ends every string (Chapter 13). So the width is always one less than the
  size of the array.

Without the width, `scanf("%s", name)` copies everything the user types,
however long, into the array. A 30-character name writes 11 characters
past its end, over memory that belongs to something else. The program
may print garbage, crash, or seem fine and fail later. GCC does not warn
about this. Always give `%s` a width.

`%s` also stops at the first space:

    What is your name? Keiko Tanaka
    Hello, Keiko!

`Tanaka` is not lost. It is still waiting to be read, as the next section
explains.

## Where typed text waits

What the user types does not go straight into a variable. It goes into
a queue called **standard input**, or `stdin`. Pressing Enter adds the
newline character `'\n'` to the queue and lets the program read. Each
read takes characters from the front of the queue and leaves the rest
for the next read.

When you type `Keiko Tanaka` and press Enter, the queue holds:

    K e i k o ␣ T a n a k a \n

(`␣` marks the space.) `scanf("%19s", name)` takes `Keiko` and stops at
the space. ` Tanaka\n` stays in the queue. The program above ends without
reading it, so it does not matter there. In a longer program, the next
read gets it before the user can type anything.

`%d` works the same way: it skips spaces and newlines in front of the
number, reads the digits, and stops at the first character that is not a
digit. The Enter that ended the number stays in the queue.

## The leftover newline

That leftover `'\n'` causes the most common input bug in C. It shows up
when `scanf` is followed by `fgets`, which reads a whole line and is
covered in the next section. `exercises/15/03-leftover-newline.c` has the
bug on purpose:

```c
// Chapter 15 example: the newline that scanf leaves behind.
// This program has a bug on purpose: it never waits for the city.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o leftover exercises/15/03-leftover-newline.c
// Run:     .\leftover.exe

#include <stdio.h>
#include <string.h>

int main(void) {
    int age = 0;
    char city[50] = "";

    printf("Age: ");
    scanf("%d", &age);

    printf("City: ");
    fgets(city, sizeof city, stdin);
    city[strcspn(city, "\n")] = '\0';

    printf("Age %d, city [%s]\n", age, city);
    return 0;
}
```

Type `14` and press Enter. The program does not wait for the city:

    Age: 14
    City: Age 14, city []

The queue held `14\n`. `scanf` took `14` and left `\n`. `fgets` reads up
to and including the next newline, found one at the front of the queue,
and returned at once with an empty line. The square brackets in the last
`printf` make the empty string visible.

The fix is to not mix the two: read every answer with `fgets`. The rest
of this chapter shows how.

## Reading a whole line with `fgets`

`fgets` reads one whole line, spaces included. Here is
`exercises/15/04-read-line.c`:

```c
// Chapter 15 example: read a whole line with fgets and remove the newline.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-line exercises/15/04-read-line.c
// Run:     .\read-line.exe

#include <stdio.h>
#include <string.h>

int main(void) {
    char name[50] = "";

    printf("Full name: ");
    fgets(name, sizeof name, stdin);
    printf("Raw:   [%s]\n", name);

    name[strcspn(name, "\n")] = '\0';
    printf("Clean: [%s]\n", name);

    printf("Hello, %s!\n", name);
    return 0;
}
```

    Full name: Keiko Tanaka
    Raw:   [Keiko Tanaka
    ]
    Clean: [Keiko Tanaka]
    Hello, Keiko Tanaka!

`fgets(name, sizeof name, stdin)` takes three arguments:

- **`name`**: the array to fill. No `&`, as with `%s`.
- **`sizeof name`**: the size of the array, 50 here. `fgets` reads at
  most 49 characters and always adds the `'\0'`, so it cannot write past
  the end. `sizeof` (Chapter 11) gives the number, so it stays correct if
  you change the array size later.
- **`stdin`**: where to read from, the keyboard queue.

`fgets` stops after the newline and **keeps it** in the string. The
`Raw` line shows it: the closing `]` lands on the next line, because
`name` ends with `'\n'`. On Windows, Enter produces two characters,
`\r\n`, but C reads the keyboard in *text mode* and turns them into a
single `'\n'` before your program sees them. So `'\n'` is the only
character to remove, on Windows and on Linux.

### Removing the newline

This line removes it:

```c
name[strcspn(name, "\n")] = '\0';
```

Read it from the inside out:

1. `strcspn(name, "\n")` comes from `<string.h>`. It counts the characters
   at the start of `name` that are **not** in the second string. Here the
   second string holds only `'\n'`, so it counts the characters before the
   newline. For `"Keiko Tanaka\n"` that is 12, which is also the index of
   the `'\n'`.
2. `name[12] = '\0'` puts the end-of-string marker where the newline was.
   The string now ends one character earlier: `"Keiko Tanaka"`.

If there is no newline, `strcspn` counts to the end of the string and
returns its length, which is the index of the `'\0'` that is already
there. Writing `'\0'` over `'\0'` changes nothing. So the line is safe in
both cases. There is no newline when the input ends without Enter, or
when the line was too long for the array.

A line that is too long is cut: with `name[50]`, `fgets` takes the first
49 characters and leaves the rest in the queue, where the next read finds
it. Throwing the rest away needs a loop, which comes in Chapter 18. For
now, make text arrays larger than any answer you expect.

The arrays in this chapter start as `""`. If the input ends before the
user types anything, `fgets` leaves the array as it was, so the program
works with an empty string instead of whatever was in that memory.

::: try-this
Change the size of `name` in `exercises/15/04-read-line.c` to `8`, then
compile, run it and type `Keiko Tanaka`. Count the characters in the
`Raw` line, and note where the newline went.
:::

## Numbers from a line: `atoi` and `atof`

`fgets` always gives text, even when the user types digits. To get a
number, convert the text with `atoi` or `atof` from `<stdlib.h>`
(Chapter 14). This is `exercises/15/05-line-to-number.c`:

```c
// Chapter 15 example: read lines with fgets, convert with atoi and atof.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o line-number exercises/15/05-line-to-number.c
// Run:     .\line-number.exe

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";

    printf("Quantity: ");
    fgets(line, sizeof line, stdin);
    int quantity = atoi(line);

    printf("Price:    ");
    fgets(line, sizeof line, stdin);
    double price = atof(line);

    printf("%d x %.2f = %.2f\n", quantity, price, quantity * price);
    return 0;
}
```

    Quantity: 3
    Price:    2.5
    3 x 2.50 = 7.50

Two things make this short:

- `atoi` and `atof` stop at the first character that cannot be part of
  the number, so the `'\n'` at the end of `line` does no harm. A line that
  only feeds a number does not need the `strcspn` step.
- One `line` array serves both questions. Each answer is converted into
  its own variable before the next `fgets` overwrites `line`.

The extra spaces in `"Price:    "` line the answers up under each other.

## Several values on one line: `sscanf`

Sometimes one line holds several values, such as `4 5` for a width and a
height. `sscanf` works like `scanf`, but reads from a string instead of
the keyboard. The extra `s` at the front stands for "string". Read the
line with `fgets`, then take the values out of it with `sscanf`. This is
`exercises/15/06-sscanf.c`:

```c
// Chapter 15 example: read one line, then take two numbers from it with sscanf.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-size exercises/15/06-sscanf.c
// Run:     .\read-size.exe

#include <stdio.h>

int main(void) {
    char line[50] = "";
    int width = 0;
    int height = 0;

    printf("Width and height: ");
    fgets(line, sizeof line, stdin);
    sscanf(line, "%d %d", &width, &height);

    printf("A %d by %d room has an area of %d.\n", width, height, width * height);
    return 0;
}
```

    Width and height: 4 5
    A 4 by 5 room has an area of 20.

The first argument is the string to read from. The rest is the same as
`scanf`: a format string, then `&` before each number variable. The space
in `"%d %d"` matches any number of spaces between the two values.

Because `sscanf` reads from `line` and not from the queue, nothing is
left behind for the next read: `fgets` already took the whole line,
newline included.

If the user types only `4`, `sscanf` fills `width` and leaves `height`
as it was:

    Width and height: 4
    A 4 by 0 room has an area of 0.

`height` prints `0` only because it was set to `0` when it was declared.
Without `= 0`, it would hold whatever value was in that memory.

## The pattern this book uses

From here on, every program in this book reads input the same way:

1. Print a prompt with `printf`, without `\n`.
2. Read the whole line with `fgets(line, sizeof line, stdin)`.
3. Then, depending on the answer:
    - text: remove the newline with `line[strcspn(line, "\n")] = '\0';`
    - one number: `atoi(line)` or `atof(line)`
    - several values on one line: `sscanf(line, ...)`

`scanf` on its own is fine for a quick test program that only reads
numbers. Do not mix it with `fgets`.

::: warn
None of these tools stop the program when the input is wrong. `atoi("abc")`
gives `0`, and `atoi("14 years")` gives `14`, because it stops at the
space. `scanf("%d", &age)` with `abc` stores nothing, so `age` keeps the
value it was declared with, and `01-read-age.c` prints `Next year you
will be 1.` The program carries on without a message.

`scanf` and `sscanf` do report it: they return the number of values they
filled. `sscanf(line, "%d %d", &width, &height)` returns `2` when it
found both numbers, `1` when it found only the width, and `0` when it
found none. Checking that number needs `if`, which comes in Chapter 16,
and that chapter uses it. For now, type what the program asks for, and
when a result looks wrong, look at what you typed.
:::

## Homework

Homework files are in `exercises/15/homework/`. Each starter compiles
and runs as it is. Problems 1, 2, 4 and the Challenge print a placeholder
line, which you replace with your own code. Problem 3 is a working
program with a bug to fix.

To try a program, run it and type the answers. To check the exact output
lines, compare with the examples in each problem.

::: homework
### Problem 1 — Greet by name

Open `exercises/15/homework/01-greet-by-name.c`. Prompt for a full name
on the same line as the question, read it with `fgets`, remove the
newline, then print `Hello, <name>!`. A name with a space, such as
`Keiko Tanaka`, must come out whole.

### Problem 2 — Sum of two

Open `exercises/15/homework/02-sum-of-two.c`. Prompt for two whole
numbers, each with its own prompt. Read each line with `fgets`, convert
it with `atoi`, then print the sum like this:

    a + b = c

where `a`, `b` and `c` are the actual values.

### Problem 3 — The skipped question

Open `exercises/15/homework/03-skipped-question.c`. It asks for a level
and then a name, but never waits for the name. Run it to see the bug.
Change how the **level** is read so that both questions wait for an
answer. Typing `7` and `Keiko Tanaka` must end with:

    Keiko Tanaka is level 7.

### Problem 4 — Rectangle

Open `exercises/15/homework/04-rectangle.c`. Ask for the width and the
height of a rectangle on one line, such as `4 5`. Read the line with
`fgets`, take the two whole numbers out of it with `sscanf`, then print:

    Area: 20
    Perimeter: 18

### Challenge — BMI

Open `exercises/15/homework/05-bmi.c`. Ask for a name, a height in
metres (such as `1.78`) and a weight in kilograms (such as `72.5`), each
on its own line. Compute the Body Mass Index:

    bmi = weight / (height * height)

and print one line with the BMI to one decimal place:

    Keiko Tanaka, your BMI is 22.9
:::

Stuck or finished? Open the
[homework solutions page](15-getting-input-solutions.html).
