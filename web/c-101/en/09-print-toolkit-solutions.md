# 09. The print toolkit — Homework solutions

The `.c` solution files are in `exercises/09/homework/solutions/`.

## Problem 1 — A polished line

**Problem.** Build one exact sentence with a single `printf` call.

**How to think about it.** Write the sentence as you want it to appear,
then replace each value with its placeholder: `Keiko` with `%s`, `95` and
`7` with `%d`. Everything else, spaces and words, stays in the format
string. Then list the values after it in the same order as the
placeholders.

**Worked solution.**

```c
// Homework 09, problem 1 -- solution.
//
// Each value replaces its placeholder in order: Keiko goes into %s,
// 95 and 7 into the two %d.

#include <stdio.h>

int main(void) {
    printf("%s has %d HP at level %d\n", "Keiko", 95, 7);
    return 0;
}
```

Output:

    Keiko has 95 HP at level 7

**Common mistakes.**

- Values in the wrong order. `printf` fills placeholders strictly left to
  right, so `"Keiko", 7, 95` prints `Keiko has 7 HP at level 95`.
- Forgetting the `\n`. The line prints, but the terminal's prompt that
  comes after it is stuck to its end.
- Quoting the numbers. `"95"` is a string, and `%d` needs a number. GCC
  warns, and the program prints a meaningless number.

## Problem 2 — A price tag

**Problem.** Print `Coffee: 3.50 (10% off)` with one `printf` call.

**How to think about it.** Three values, three placeholders: `%s` for the
name, `%.2f` for the price with two digits, `%d` for the discount. The
percent sign after the discount is literal text, so it is written `%%`.

**Worked solution.**

```c
// Homework 09, problem 2 -- solution.
//
// %.2f prints two digits after the point; %% prints the percent sign.

#include <stdio.h>

int main(void) {
    printf("%s: %.2f (%d%% off)\n", "Coffee", 3.5, 10);
    return 0;
}
```

Output:

    Coffee: 3.50 (10% off)

**Common mistakes.**

- Using `%f` instead of `%.2f`, which prints `3.500000`.
- Writing a single `%` before ` off`. `printf` reads `% o` as a
  placeholder and GCC warns: `format '%o' expects a matching 'unsigned
  int' argument`.
- Using `%d` for `3.5`. `%d` is only for whole numbers. GCC warns that
  the argument has type `double`.

## Problem 3 — Quotes and backslashes

**Problem.** Print a line containing double quotes and backslashes.

**How to think about it.** Go through the line character by character.
Each `"` that is part of the text becomes `\"`, and each `\` becomes
`\\`. The quotes that open and close the string stay as they are.
`puts` adds the new line, so no `\n` is needed.

**Worked solution.**

```c
// Homework 09, problem 3 -- solution.
//
// Each " that is part of the text is written \", and each backslash
// is written \\.

#include <stdio.h>

int main(void) {
    puts("Keiko said \"Windows reaches Ubuntu at \\\\wsl.localhost\\Ubuntu\"");
    puts("Done.");
    return 0;
}
```

Output:

    Keiko said "Windows reaches Ubuntu at \\wsl.localhost\Ubuntu"
    Done.

**Common mistakes.**

- Writing the path with single backslashes. `\w` and `\U` are not
  valid escape sequences; GCC reports `unknown escape sequence: '\w'` for
  the first and an error for `\U`, which starts a different kind of escape.
- Writing `\\` for the two backslashes at the start. That prints one.
  Each of the two needs its own `\\`, so the string has four.
- Forgetting to escape the last `"` before the closing quote. The string
  then ends early and the line does not compile.

## Problem 4 — A stat table

**Problem.** Print a header and three rows with aligned columns.

**How to think about it.** Write one format string for the data rows:
`%-8s` for the left-aligned name, then two `%7d` for the numbers, one
space between columns. The header row uses the same widths, with `%7s` in
place of `%7d` because the header cells are strings. `Defense` is 7
characters, which is why the width is 7.

**Worked solution.**

```c
// Homework 09, problem 4 -- solution.
//
// One format string for every row. The header uses %7s where the
// data rows use %7d, because the header cells are strings.

#include <stdio.h>

int main(void) {
    printf("%-8s %7s %7s\n", "Name", "Attack", "Defense");
    printf("%-8s %7d %7d\n", "Keiko", 12, 8);
    printf("%-8s %7d %7d\n", "Bo", 7, 15);
    printf("%-8s %7d %7d\n", "Amara", 20, 3);
    return 0;
}
```

Output:

    Name      Attack Defense
    Keiko         12       8
    Bo             7      15
    Amara         20       3

**Common mistakes.**

- Left-aligning the numbers with `%-7d`. It works, but the ones digits no
  longer line up, which makes columns of numbers harder to read.
- Using `%-8s` for the header and a different width for the rows. The
  header then drifts away from its column. Copy the widths exactly.
- Separating columns with `\t`. It looks right until a name is 8
  characters or longer.

## Challenge — Receipt

**Problem.** Print a small receipt: item lines, a line of dashes, then a
total.

**How to think about it.** Every line, total included, has the same
shape: a left-aligned name and a right-aligned price. So all four use
the same format string, `"%-10s %6.2f\n"`. Ten characters for the name
plus one space plus six for the price makes each line 17 characters, so
the dashes line is 17 dashes. The total is an expression, `3.50 + 2.25 +
4.00`, which C adds up before `printf` prints it.

**Worked solution.**

```c
// Homework 09, challenge -- solution.
//
// Every line uses the same format, so the prices line up. The total
// is computed from the three prices, not typed in.

#include <stdio.h>

int main(void) {
    printf("%-10s %6.2f\n", "apple", 3.50);
    printf("%-10s %6.2f\n", "bread", 2.25);
    printf("%-10s %6.2f\n", "milk", 4.00);
    puts("-----------------");
    printf("%-10s %6.2f\n", "Total", 3.50 + 2.25 + 4.00);
    return 0;
}
```

Output:

    apple        3.50
    bread        2.25
    milk         4.00
    -----------------
    Total        9.75

**Common mistakes.**

- Typing the total as `9.75` instead of computing it. A computed total
  shows what was added, and stays correct when you change a price; a
  typed one does not.
- Writing the prices as `3.50` but using `%d`. GCC warns that the
  argument has type `double`.

## Done?

You can now print values exactly how you want. The last chapter of this
part, **Reading compiler errors and warnings**, covers the text GCC
prints when something is wrong, including the warnings mentioned on this
page.
