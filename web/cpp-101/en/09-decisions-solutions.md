# 09. Decisions — Homework solutions

The solution files are in `exercises/09/homework/solutions/`. The wrong
attempts shown on this page are in `exercises/09/`, numbered from 15, so
you can compile and run them yourself.

## Problem 1 — Grade

**How to think about it.** Deal with invalid scores first. Then go from
the highest grade down. Each step only needs one comparison, because
higher scores are already gone.

Before writing code, draw the score line from 0 to 100 and mark where
the answer changes: 70, 80, 90, and the two ends. Each mark is an edge,
and each region between two marks is one branch. An `else if` chain
that goes from one end of the line to the other matches that drawing.

```cpp
if (score < 0 || score > 100) {
    std::cout << "Not a valid score\n";
} else if (score >= 90) {
    std::cout << "A\n";
} else if (score >= 80) {
    std::cout << "B\n";
} else if (score >= 70) {
    std::cout << "C\n";
} else {
    std::cout << "D\n";
}
```

Input:

```text
90
```

Output:

    Score: 90
    A

Input:

```text
101
```

Output:

    Score: 101
    Not a valid score

When the program reaches `score >= 80`, it already knows the score is
from 0 to 89. So that line does not need `&& score < 90`. Writing it
anyway is not wrong, but it is one more place to make a typing mistake.

| Score | First true condition | Output |
|---|---|---|
| -1 | `score < 0` | Not a valid score |
| 95 | `score >= 90` | A |
| 85 | `score >= 80` | B |
| 70 | `score >= 70` | C |
| 69 | none, so `else` | D |
| 101 | `score > 100` | Not a valid score |

**A wrong attempt: the wrong order.** Here the chain starts at the low
end:

```cpp
if (score >= 70) {
    std::cout << "C\n";
} else if (score >= 80) {
    std::cout << "B\n";
} else if (score >= 90) {
    std::cout << "A\n";
} else {
    std::cout << "D\n";
}
```

Input:

```text
95
```

Output:

    Score: 95
    C

95 is at least 70, so the first condition is true, and the chain stops
there. The A and B branches can never run: every score that reaches
them was already caught by `score >= 70`. The compiler does not warn
about this. Only testing shows it.

**A wrong attempt: no else.** Separate `if`s are each checked on their
own:

```cpp
if (score >= 90) {
    std::cout << "A\n";
}
if (score >= 80) {
    std::cout << "B\n";
}
if (score >= 70) {
    std::cout << "C\n";
```

Input:

```text
95
```

Output:

    Score: 95
    A
    B
    C

All three conditions are true for 95, so all three letters print.

**Common mistakes.**

- Starting with `score >= 70`. Then 95 is a C, because the first true
  condition wins.
- Separate `if`s without `else`. Then 95 prints A, B and C.
- `>` instead of `>=`. Test the edges: 70, 80 and 90.
- `score < 0 && score > 100` for the invalid check. No number is both
  below 0 and above 100, so this is never true. The word "or" in "below
  0 or above 100" is `||`.

## Problem 2 — Leap year

**How to think about it.** Write the rule as one sentence: divisible by
400, or divisible by 4 but not by 100. "Divisible" means the remainder
is 0.

The problem text describes the rule as a rule with an exception and an
exception to the exception. Turning that into one sentence takes a
moment of thought. Start from the most specific case: a year divisible
by 400 is always a leap year. For the rest, it has to be divisible by 4,
and must not be divisible by 100.

```cpp
bool leap = year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
```

| Year | `% 400 == 0` | `% 4 == 0` | `% 100 != 0` | Leap |
|---|---|---|---|---|
| 2023 | no | no | yes | no |
| 2024 | no | yes | yes | yes |
| 1900 | no | yes | no | no |
| 2000 | yes | yes | no | yes |

Input:

```text
1900
```

Output:

    Year: 1900
    1900 is not a leap year

Input:

```text
2000
```

Output:

    Year: 2000
    2000 is a leap year

**Without parentheses.** Because `&&` is done before `||`, the same rule
also works without the parentheses, in another order:

```cpp
bool leap = year % 4 == 0 && year % 100 != 0 || year % 400 == 0;
```

This gives the right answer for every year. g++ still warns:

    exercises/09/17-leap-no-parentheses.cpp: In function ‘int main()’:
    exercises/09/17-leap-no-parentheses.cpp:14:31: warning: suggest parentheses around ‘&&’ within ‘||’ [-Wparentheses]
       14 |     bool leap = year % 4 == 0 && year % 100 != 0 || year % 400 == 0;
          |                 ~~~~~~~~~~~~~~^~~~~~~~~~~~~~~~~~

The warning does not say the code is wrong. It says a reader may not
know which operator goes first. Add the parentheses and the warning
goes away.

**Common mistakes.**

- Only `year % 4 == 0`. Then 1900 is a leap year, which it was not.
- `year / 4 == 0` instead of `year % 4 == 0`. `/` is the division, `%`
  is the remainder. `2024 / 4` is 506, not 0.

## Problem 3 — Calculator

**How to think about it.** The operation is one `char` from a fixed
list, which suits `switch`. Division has a special case inside its own
case.

`std::cin >> left >> operation >> right` reads three values in a row.
The spaces in `7 / 2` are skipped, and `7/2` without spaces works too,
because a `char` read takes exactly one character.

```cpp
switch (operation) {
case '+':
    std::cout << left + right << "\n";
    break;
case '-':
    std::cout << left - right << "\n";
    break;
case '*':
    std::cout << left * right << "\n";
    break;
case '/':
    if (right == 0) {
        std::cout << "cannot divide by zero\n";
    } else {
        std::cout << left / right << "\n";
    }
    break;
default:
    std::cout << "unknown operation: " << operation << "\n";
    break;
}
```

Input:

```text
7 / 2
```

Output:

    Calculate: 7 / 2
    3.5

Input:

```text
7 / 0
```

Output:

    Calculate: 7 / 0
    cannot divide by zero

Input:

```text
7 % 2
```

Output:

    Calculate: 7 % 2
    unknown operation: %

The numbers are `double`, so `7 / 2` is 3.5, not 3. The test
`right == 0` compares a `double` with `==`, which Chapter 6 warned
against. Here it is fine: the user typed 0, and 0 is stored exactly. The
problem with `==` is for results of calculations, such as `0.1 + 0.2`.

**A wrong attempt: a missing break.**

```cpp
switch (operation) {
case '+':
    std::cout << left + right << "\n";
case '-':
    std::cout << left - right << "\n";
    break;
default:
    std::cout << "unknown operation: " << operation << "\n";
    break;
}
```

Input:

```text
7 + 2
```

Output:

    Calculate: 7 + 2
    9
    5

The `'+'` case printed 9, then fell through into the `'-'` case, which
printed 5, and stopped at its `break`. The compiler points at it:

    exercises/09/18-calculator-no-break.cpp: In function ‘int main()’:
    exercises/09/18-calculator-no-break.cpp:19:38: warning: this statement may fall through [-Wimplicit-fallthrough=]
       19 |         std::cout << left + right << "\n";
          |                                      ^~~~
    exercises/09/18-calculator-no-break.cpp:20:5: note: here
       20 |     case '-':
          |     ^~~~

**A wrong attempt: double quotes.** `'+'` is a `char`. `"+"` is text,
and a `case` cannot be text:

    exercises/09/19-case-double-quotes.cpp: In function ‘int main()’:
    exercises/09/19-case-double-quotes.cpp:13:10: error: conversion from ‘const char*’ to ‘int’ in a converted constant expression
       13 |     case "+":
          |          ^~~
    exercises/09/19-case-double-quotes.cpp:13:10: error: could not convert ‘"+"’ from ‘const char [2]’ to ‘int’
       13 |     case "+":
          |          ^~~
          |          |
          |          const char [2]

"converted constant expression" is the compiler's name for the value
after `case`. It must be a whole number known while compiling, and text
in double quotes is not one. The second error says the same thing in
other words: `"+"` is text, and text cannot become an `int`.

**Common mistakes.**

- A missing `break`. `7 + 2` then prints 9 and also 5.
- `case "+"` with double quotes, which is a string and not allowed.
- Dividing first and checking for zero afterwards. The check must come
  before the division.

## Challenge — Tic-tac-toe line

**How to think about it.** Check that the input is valid first. After
that, the remaining cases only have to deal with good data. When all
three are equal, the winner is simply `line[0]`.

The order of the remaining checks matters too. A winning line has no
`.`, so the winner check and the "still open" check never both match.
"nobody" is what is left: three marks, no dots, not all equal. That is
why it can be the `else`.

```cpp
if (line.size() != 3 || line.find_first_not_of("XO.") != std::string::npos) {
    std::cout << "not a valid line\n";
} else if (line == "XXX" || line == "OOO") {
    std::cout << line[0] << " wins\n";
} else if (line.find('.') != std::string::npos) {
    std::cout << "still open\n";
} else {
    std::cout << "nobody\n";
}
```

Input:

```text
OOO
```

Output:

    Three characters (X, O or .): OOO
    O wins

Input:

```text
XOX
```

Output:

    Three characters (X, O or .): XOX
    nobody

Input:

```text
X.Y
```

Output:

    Three characters (X, O or .): X.Y
    not a valid line

The first condition uses `||` and short-circuit evaluation. If the size
is wrong, the second part is not checked. Both parts are needed: `XY`
has the wrong size, and `X.Y` has the right size but a wrong character.

**A wrong attempt: three equal characters.** It is tempting to test
"all three are equal" instead of comparing with `"XXX"` and `"OOO"`:

```cpp
if (line[0] == line[1] && line[1] == line[2]) {
    std::cout << line[0] << " wins\n";
} else if (line.find('.') != std::string::npos) {
    std::cout << "still open\n";
} else {
    std::cout << "nobody\n";
}
```

Input:

```text
...
```

Output:

    Three characters (X, O or .): ...
    . wins

A line of three dots has three equal characters too, so `.` wins. This
version also skips the input check, so it trusts that `line` has at
least three characters. Shorter input gives a wrong answer:

Input:

```text
X
```

Output:

    Three characters (X, O or .): X
    nobody

For `X`, `line[1]` is the position right after the last character. A
`std::string` allows reading that one position, and it holds the
character with the number 0. That is not `X`, so `&&` stops there and
`line[2]` is never read. `line[2]` would lie past the end of the text,
and C++ does not define what happens then. Short-circuit evaluation
avoids it here by luck, not because the program checks the size.

**Common mistakes.**

- Testing for `.` before the winner is fine here, because a winning line
  has no `.` in it. But testing `line[0] == line[1] && line[1] ==
  line[2]` without excluding `...` makes `.` a winner.
- `line[0] == line[1] == line[2]`. Like `0 <= x <= 10`, this compares
  the `bool` result of the first `==` with the third character.
