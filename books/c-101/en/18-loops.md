# 18. Loops

Chapter 03 drew a loop as an arrow that goes back up the flowchart, and
Chapter 04 traced one by hand. This chapter writes them in C. C has three
loop keywords: `while`, `for` and `do ... while`. All three repeat a
block of code while a condition is true; they differ in where the
condition is checked and how much of the counting they do for you.

The chapter also finishes two jobs that Chapter 15 left open: reading
input until it ends, and throwing away the rest of a line that was too
long for its array.

## `while`: repeat as long as a condition is true

Here is `exercises/18/01-countdown.c`:

```c
// Chapter 18 example: a while loop that counts down.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o countdown exercises/18/01-countdown.c
// Run:     ./countdown

#include <stdio.h>

int main(void) {
    int count = 5;

    while (count > 0) {
        printf("%d\n", count);
        count--;
    }

    printf("Lift off!\n");
    return 0;
}
```

Output:

    5
    4
    3
    2
    1
    Lift off!

`while` looks like `if`: a condition in parentheses, then a block in
braces. The difference is what happens at the end of the block. `if`
carries on with the next line. `while` goes back up and checks the
condition again:

1. Check `count > 0`. `count` is 5, so it is true.
2. Run the block: print `5`, then `count--` makes it 4.
3. Back to step 1. Still true. Print `4`, `count` becomes 3.
4. And so on, until `count` is 0. Now `count > 0` is false, the block
   is skipped, and the program continues after the closing brace with
   `Lift off!`.

One trip through the block is called a **round** (or an *iteration*).
The condition is checked before every round, including the first. If
`count` started at 0, the block would not run at all, and the program
would print only `Lift off!`.

The four parts of a loop from Chapter 03 are all here: a start
(`int count = 5;`), a question (`count > 0`), the work (`printf`), and
a step towards the stop (`count--`).

::: try-this
Open `exercises/18/01-countdown.c`. Make it count down from 10. Then
change the condition to `count >= 0` and predict the last number before
you run it.
:::

## `for`: a counter in one line

Counting loops are so common that C has a form that puts the start, the
question and the step on one line. These two loops print the same
thing:

```c
int i = 1;
while (i <= 5) {
    printf("Push-up %d\n", i);
    i++;
}
```

```c
for (int i = 1; i <= 5; i++) {
    printf("Push-up %d\n", i);
}
```

Output, for either:

    Push-up 1
    Push-up 2
    Push-up 3
    Push-up 4
    Push-up 5

The parentheses after `for` hold three parts, separated by semicolons:

| Part | Example | When it runs |
|---|---|---|
| Start | `int i = 1` | Once, before the first round |
| Condition | `i <= 5` | Before every round; the loop ends when it is false |
| Step | `i++` | After every round |

Chapter 12 said this book writes `++` and `--` only as statements of
their own. The step part of a `for` counts as one: `i++` there runs on
its own after each round, so it is fine to write it that way, and almost
all C code does.

The names `i`, `j` and `k` are the usual names for a counter that only
counts. When the number means something, give it that name: `seat`,
`day`, `row`.

### The counter belongs to the loop

A variable declared in the start part, like `int i = 1`, exists only
inside the loop. Using it after the closing brace is an error:

```c
for (int i = 1; i <= 3; i++) {
    printf("%d\n", i);
}
printf("after: %d\n", i);
```

    scope.c:7:27: error: 'i' undeclared (first use in this function)

Chapter 24 covers where a variable can be used. For now: if you need the
counter after the loop, declare it before the loop and leave the start
part without a type, `for (i = 1; i <= 3; i++)`. Otherwise, declare it
in the `for`, so it cannot be mixed up with anything outside.

### Steps and counting down

The step can be anything that moves the counter towards the end. Here
is the rest of `exercises/18/02-for-loops.c`:

```c
for (int i = 0; i <= 100; i += 25) {
    printf("%d ", i);
}
printf("\n");

for (int i = 10; i > 0; i--) {
    printf("%d ", i);
}
printf("\n");
```

Output:

    0 25 50 75 100
    10 9 8 7 6 5 4 3 2 1

`printf("%d ", i)` prints a number and a space without a newline, so the
numbers end up on one line; the `printf("\n")` after the loop ends that
line. There is a space after the last number, which does not show.

The step has to match the condition. `for (int i = 10; i > 0; i++)`
starts above 0 and goes *up*, so `i > 0` stays true and the loop does
not end when you meant it to. GCC does not warn about that.

::: try-this
Open `exercises/18/02-for-loops.c`. Add a loop that prints `5 10 15 ...
50` on one line, and another that prints `50 45 40 ... 5`.
:::

## Off by one

The most common loop bug is a loop that runs one round too many or one
too few. Compare:

| Loop | Values of `i` | Rounds |
|---|---|---|
| `for (int i = 1; i <= 10; i++)` | 1 to 10 | 10 |
| `for (int i = 1; i < 10; i++)` | 1 to 9 | 9 |
| `for (int i = 0; i < 10; i++)` | 0 to 9 | 10 |
| `for (int i = 0; i <= 10; i++)` | 0 to 10 | 11 |

Two of these run ten rounds. Pick one of the two shapes and use it on
purpose:

- **Start at 1, use `<=`** when the numbers are for people: seat 1 to
  seat 10, day 1 to day 7.
- **Start at 0, use `<`** when the numbers are positions in a string or
  an array, which start at 0 (Chapter 13). `i < 10` then reads as "ten
  rounds".

When you are not sure, check the first and the last round by hand: what
is `i` the first time the block runs, and what is it the last time?

## Infinite loops

A loop whose condition never becomes false runs forever. This is called
an **infinite loop**. The program seems frozen, or fills the terminal
with output. Press **Ctrl + C** to stop it.

The usual causes:

- **The step is missing.** Delete `count--;` from
  `exercises/18/01-countdown.c`, and `count` stays 5: the program prints
  `5` without end.
- **The step goes the wrong way**, as in the `i++` with `i > 0` above.
- **A semicolon after the parentheses.**

  ```c
  for (int i = 1; i <= 5; i++); {
      printf("Push-up\n");
  }
  ```

  The `;` is an empty statement, and *that* is what the loop repeats.
  The block below is not part of the loop; it runs once afterwards, so
  this prints one `Push-up`. With `while (count > 0);` the empty loop
  never changes `count`, and the program hangs. GCC notices that the
  indentation does not match:

      pushups.c:4:5: warning: this 'for' clause does not guard... [-Wmisleading-indentation]

  The sentence is finished in the next line of the message: *...this
  statement, but the latter is misleadingly indented as if it were
  guarded by the 'for'*. In plain words: the block looks like it is
  inside the loop, but it is not.

Some loops are infinite on purpose, and end in another way. That is the
next section.

## `break`: leave the loop now

`break` jumps out of the loop at once, to the first line after its
closing brace. `exercises/18/03-break.c` looks for the first number
whose square is over 200:

```c
int n = 1;

while (true) {
    if (n * n > 200) {
        break;
    }
    n++;
}

printf("The first number whose square is over 200 is %d.\n", n);
```

    The first number whose square is over 200 is 15.

`while (true)` never ends by itself; `true` comes from `<stdbool.h>`
(Chapter 11). The `break` is the only way out. This shape is useful when
the test for stopping sits in the middle of the work, not at the top.
Here the test could also have gone into the condition,
`while (n * n <= 200)`, which is shorter. Use `while (true)` with
`break` when it makes the loop easier to read, not as a habit.

You will also see `for (;;)` in other people's code. A `for` with all
three parts empty has no condition, which counts as true: it is the same
as `while (true)`.

::: warn
`break` inside a `switch` (Chapter 16) leaves the `switch`, not the loop
around it:

```c
for (int i = 1; i <= 3; i++) {
    switch (i) {
    case 2:
        printf("break here\n");
        break;
    default:
        break;
    }
    printf("after the switch, i is %d\n", i);
}
```

    after the switch, i is 1
    break here
    after the switch, i is 2
    after the switch, i is 3

The loop carried on after `break here`. When a choice inside a loop
must end the loop, write that choice with `if`, or set a `bool` that
the loop condition checks.
:::

## `continue`: skip to the next round

`continue` ends the current round early and goes on with the next one.
This is `exercises/18/04-continue.c`:

```c
for (int i = 1; i <= 20; i++) {
    if (i % 3 == 0) {
        continue;           // skip multiples of 3
    }
    printf("%d ", i);
}
printf("\n");
```

    1 2 4 5 7 8 10 11 13 14 16 17 19 20

In a `for`, the step still runs after `continue`, so `i` keeps moving.
In a `while`, the step is an ordinary line in the block, and
`continue` jumps over it if it comes later. Make sure the variable has
changed before the `continue`, or the loop repeats the same round
forever.

The same result can always be written with an `if` around the work
instead. Use `continue` when it makes the "skip this one" case stand
out at the top of the block.

## Going through a string

A string is a row of `char`s with a `'\0'` at the end (Chapter 13).
Positions start at 0, so a loop can visit them in turn. This is
`exercises/18/05-letters.c`:

```c
// Chapter 18 example: go through a string one character at a time.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o letters exercises/18/05-letters.c
// Run:     ./letters

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char word[50] = "";

    printf("Word: ");
    fgets(word, sizeof word, stdin);
    word[strcspn(word, "\n")] = '\0';

    // Stop at the '\0' that ends the string.
    for (size_t i = 0; word[i] != '\0'; i++) {
        printf("%zu: %c\n", i, word[i]);
    }

    // The same positions, with strlen worked out once before the loop.
    size_t length = strlen(word);
    for (size_t i = 0; i < length; i++) {
        word[i] = toupper(word[i]);
    }
    printf("%s\n", word);
    return 0;
}
```

    Word: Keiko
    0: K
    1: e
    2: i
    3: k
    4: o
    KEIKO

Two ways to know where to stop:

- **`word[i] != '\0'`**: keep going until the character at position `i`
  is the end marker. This needs nothing but the string itself.
- **`i < length`**, with `length` from `strlen` (Chapter 14). Work out
  the length once, before the loop. Writing `i < strlen(word)` in the
  condition also works, but then `strlen` walks the whole string again
  before every round.

The counter is a `size_t`, the type `strlen` and `sizeof` give back
(Chapter 13), printed with `%zu`. With an `int` counter, GCC warns when
it is compared with `strlen`:

```c
for (int i = 0; i < strlen(word); i++) {
```

    spell.c:6:23: warning: comparison of integer expressions of different signedness: 'int' and 'size_t' {aka 'long unsigned int'} [-Wsign-compare]

*Signedness* is whether a type can hold negative numbers. `int` can;
`size_t` cannot, because a size is never negative. The part in braces
is the type `size_t` stands for on this system. The warning is there because comparing the two can give wrong answers when
the `int` is negative. A `size_t` counter avoids the question.

::: warn
`size_t` cannot go below 0. Counting down to 0 with `i >= 0` therefore
never stops:

```c
for (size_t i = strlen(word) - 1; i >= 0; i--) {
```

    reverse.c:6:41: warning: comparison of unsigned expression in '>= 0' is always true [-Wtype-limits]

When `i` is 0, `i--` does not give -1; it wraps around to the largest
`size_t` value, and the loop reads far outside the array. To go
backwards, stop *before* 0 and read one position lower:

```c
for (size_t i = length; i > 0; i--) {
    printf("%c", word[i - 1]);
}
```
:::

::: try-this
Add the backwards loop above to `exercises/18/05-letters.c`, after the
upper-case loop, followed by `printf("\n");`. Typing `Keiko` should end
with `OKIEK`.
:::

## Reading input until it ends

So far every program read a fixed number of answers. A loop can read
lines until there are none left. When there is no more input, `fgets`
does not fill the array; it gives back a special value, `NULL`, instead.
Chapter 26 explains what `NULL` is. For now, read
`fgets(...) != NULL` as "a line was read". This is
`exercises/18/06-read-lines.c`:

```c
// Chapter 18 example: read lines until the input ends.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-lines exercises/18/06-read-lines.c
// Run:     ./read-lines
// End the input with Ctrl+D on a new line.

#include <stdio.h>
#include <string.h>

int main(void) {
    char line[50] = "";
    int number = 0;

    printf("Type some lines. End with Ctrl+D on a new line.\n");

    while (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        number++;
        printf("%d: %s (%zu characters)\n", number, line, strlen(line));
    }

    printf("End of input after %d lines.\n", number);
    return 0;
}
```

The `fgets` call sits inside the condition. Each check reads the next
line and tests whether that worked, so reading and checking happen in
one place.

How does the user say "no more input"? Not with an empty line: that is
a line too, with nothing in it but the newline. The keyboard has a key
combination for it, called **end of file**, or **EOF**: press
**Ctrl + D** at the start of a new line. The terminal shows nothing for
it, but the program sees the input end.

A session:

    Type some lines. End with Ctrl+D on a new line.
    hello
    1: hello (5 characters)
    Keiko Tanaka
    2: Keiko Tanaka (12 characters)

    3:  (0 characters)
    last one
    4: last one (8 characters)
    End of input after 4 lines.

Line 3 was an empty line: Enter on its own. The loop carried on, and only
Ctrl + D ended it. The name "end of file" comes from reading files, where
the input really does end; Chapter 36 reads files with the same loop.

### Reading one character: `getchar` and `EOF`

`getchar()` from `<stdio.h>` reads a single character from the input
queue. When the input has ended, it gives back `EOF`, a constant from
`<stdio.h>` that is a negative number and not any character. Because of
that extra value, the result of `getchar` is stored in an `int`, not a
`char`: a `char` has room for the characters only, and `EOF` might not
fit or might be mistaken for one of them.

```c
int c = getchar();
while (c != EOF) {
    printf("[%c]", c);
    c = getchar();
}
```

This prints every character typed, newlines included, each in brackets,
until Ctrl + D. The next two sections use `getchar` for one small job.

## Ask again until the answer is valid: `do ... while`

A question has to be asked before its answer can be checked. A `while`
checks first, so the code would need the question twice: once before the
loop and once inside it. `do ... while` runs the block first and checks
at the end:

```c
do {
    // the block runs at least once
} while (condition);
```

Mind the semicolon after the closing parenthesis. Without it, GCC stops
with `expected ';' before 'return'` (or before whatever the next line
starts with).

This is `exercises/18/07-ask-until-valid.c`:

```c
// Chapter 18 example: ask again until the answer is valid, with
// do ... while.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o ask exercises/18/07-ask-until-valid.c
// Run:     ./ask

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    char line[50] = "";
    int number = 0;
    bool valid = false;

    do {
        printf("Pick a number from 1 to 10: ");
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\nNo more input.\n");
            return 1;
        }
        valid = sscanf(line, "%d", &number) == 1 && number >= 1 && number <= 10;
        if (!valid) {
            printf("That is not a whole number from 1 to 10.\n");
        }
    } while (!valid);

    printf("You picked %d.\n", number);
    return 0;
}
```

    Pick a number from 1 to 10: abc
    That is not a whole number from 1 to 10.
    Pick a number from 1 to 10: 12
    That is not a whole number from 1 to 10.
    Pick a number from 1 to 10: 7
    You picked 7.

The pieces:

- **`valid`** is a named condition, as in Chapter 17. `sscanf` returns
  `1` when it found a number (Chapter 16), and the range check uses
  `&&`. Thanks to short-circuiting, the range is only checked when a
  number was found.
- **`while (!valid)`**: go round again as long as the answer is not
  valid.
- **The `NULL` check.** Without it, pressing Ctrl + D makes `fgets` fail
  on every round. `line` keeps its old, invalid text, `valid` stays
  false, and the loop prints the question and the error message
  forever. A loop that reads input must also stop when the input ends.
- **`return 1;`** ends `main`, and with it the program, right there.
  The `printf` after the loop does not run. Returning something other
  than 0 tells whoever started the program that it did not finish its
  job; Chapter 38 makes use of that.

Ending the input at the first question looks like this:

    Pick a number from 1 to 10:
    No more input.

Ctrl + D does not move the cursor to a new line, so the `\n` at the
start of the message does that; without it, the message would be printed
right after the question.

`do ... while` is the least used of the three loops. Asking until the
answer is valid is the one job it is made for.

## Lines that are too long

Chapter 15 warned that `fgets` cuts a line that does not fit in the
array, and leaves the rest of it in the queue. Here is what that does,
with a 6-char array for a code of up to 5 characters, followed by a
question for a name. The user types `ABCDEFGH`:

    Code (up to 5 characters): ABCDEFGH
    Name: Code [ABCDE], name [FGH]

`fgets` took `ABCDE` and left `FGH\n` waiting. The second `fgets` found
it, so the name question never waited for an answer.

The fix: after reading, look for the newline. If it is there, the whole
line fit; remove it as usual. If it is not there, the line was cut, and
the rest has to be read and thrown away, character by character, up to
and including the newline. This is `exercises/18/08-discard-rest.c`:

```c
// Chapter 18 example: throw away the rest of a line that was too long
// for the array.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o discard exercises/18/08-discard-rest.c
// Run:     ./discard

#include <stdio.h>
#include <string.h>

int main(void) {
    char code[6] = "";
    char name[50] = "";

    printf("Code (up to 5 characters): ");
    fgets(code, sizeof code, stdin);

    size_t end = strcspn(code, "\n");
    if (code[end] == '\n') {
        code[end] = '\0';               // the whole line fit
    } else {
        int c = getchar();              // no newline: the line was cut
        while (c != '\n' && c != EOF) {
            c = getchar();
        }
    }

    printf("Name: ");
    fgets(name, sizeof name, stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("Code [%s], name [%s]\n", code, name);
    return 0;
}
```

    Code (up to 5 characters): ABCDEFGH
    Name: Keiko
    Code [ABCDE], name [Keiko]

`strcspn` gives the position of the newline, or of the `'\0'` when
there is none (Chapter 15). Looking at the character in that position
tells the two cases apart.

The inner `while` reads one character at a time. It stops at the
newline, which ends the line the user typed, and also at `EOF`, in case
the input ends without a newline; without the `EOF` test the loop would
never end in that case, because `getchar` gives `EOF` on every call
after the end.

If exactly 5 characters are typed, they fill the array and only the
newline is left over. The `else` branch runs, `getchar` reads that one
newline, and the loop stops at once. Nothing is lost.

::: note
Other C code often writes the throw-away loop on one line:

```c
while ((c = getchar()) != '\n' && c != EOF) {}
```

It is the same loop: the assignment inside the parentheses reads a
character, and its value is then compared. The longer form above shows
each step on its own line.
:::

::: try-this
Run `exercises/18/08-discard-rest.c` and type a code of exactly 5
characters, then one of 6. Then change `code[6]` to `code[3]` and
change the prompt to match. What is the longest code that is kept whole
now?
:::

## Which loop to use

| Loop | Checks | Use it when |
|---|---|---|
| `for` | Before each round | You count: a known number of rounds, or positions in a string |
| `while` | Before each round | You repeat until something happens: input ends, a value is found |
| `do ... while` | After each round | The block must run once before the check: ask, then validate |

Any of them can be rewritten as either of the others, so this is about
reading, not about what is possible. Chapter 19 puts loops inside
loops, and Chapter 20 collects the common jobs a loop does: counting,
adding up, finding the largest value, and searching.

## Homework

Homework files are in `exercises/18/homework/`. Each starter compiles
and runs as it is. Problems 1, 3, 4 and the Challenge print a
placeholder line, which you replace with your own code. Problem 2 is a
working program with a bug to fix.

::: homework
### Problem 1 — Up and down

Open `exercises/18/homework/01-up-and-down.c`. Print the even numbers
from 2 to 20 on one line with a `for` loop that adds 2 each round. Then
print them from 20 down to 2 on the next line, with a `while` loop:

    2 4 6 8 10 12 14 16 18 20
    20 18 16 14 12 10 8 6 4 2

### Problem 2 — Off by one

Open `exercises/18/homework/02-off-by-one.c`. It should print the table
of 7 from `7 x 1 = 7` to `7 x 10 = 70`. It compiles without a warning,
but the output is wrong. Compare the first and the last line with the
ones it should print, and fix the `for` line.

### Problem 3 — Spaced letters

Open `exercises/18/homework/03-spaced-letters.c`. It reads a word. Print
the word in capital letters, with one space between the letters and no
space after the last one. Typing `Keiko` prints:

    K E I K O

### Problem 4 — Pick a level

Open `exercises/18/homework/04-pick-a-level.c`. With `do ... while`, ask
for a level from 1 to 5 until the answer is valid. After an invalid
answer, print `Levels go from 1 to 5.` and ask again. Then print
`Starting level 3.` with the level that was picked. When the input ends
before a valid answer, print `No more input.` and end with `return 1;`.

    Level (1-5): 9
    Levels go from 1 to 5.
    Level (1-5): two
    Levels go from 1 to 5.
    Level (1-5): 3
    Starting level 3.

### Challenge — Line lengths

Open `exercises/18/homework/05-line-lengths.c`. Read lines until the
input ends, into an array of 11 chars, so at most 10 characters fit.
For each line print its number, the text and its length. When a line is
too long, print what was kept followed by `(cut)`, and throw the rest
of the line away so it does not show up as the next line. A line of
exactly 10 characters is not cut. At the end, print the number of
lines:

    hello
    1: hello (5)
    Keiko Tanaka
    2: Keiko Tana (cut)
    2 lines
:::

Stuck or finished? Open the
[homework solutions page](18-loops-solutions.html).
