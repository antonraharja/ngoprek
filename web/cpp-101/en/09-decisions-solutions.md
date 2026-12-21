# 09. Decisions — Homework solutions

The solution files are in `exercises/09/homework/solutions/`.

## Problem 1 — Grade

**How to think about it.** Deal with invalid scores first. Then go from
the highest grade down. Each step only needs one comparison, because
higher scores are already gone.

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

**Common mistakes.**

- Starting with `score >= 70`. Then 95 is a C, because the first true
  condition wins.
- Separate `if`s without `else`. Then 95 prints A, B and C.
- `>` instead of `>=`. Test the edges: 70, 80 and 90.

## Problem 2 — Leap year

**How to think about it.** Write the rule as one sentence: divisible by
400, or divisible by 4 but not by 100. "Divisible" means the remainder
is 0.

```cpp
bool leap = year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
```

| Year | `% 400 == 0` | `% 4 == 0` | `% 100 != 0` | Leap |
|---|---|---|---|---|
| 2023 | no | no | yes | no |
| 2024 | no | yes | yes | yes |
| 1900 | no | yes | no | no |
| 2000 | yes | yes | no | yes |

## Problem 3 — Calculator

**How to think about it.** The operation is one `char` from a fixed
list, which suits `switch`. Division has a special case inside its own
case.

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

**Common mistakes.**

- A missing `break`. `7 + 2` then prints 9 and also 5.
- `case "+"` with double quotes, which is a string and not allowed.

## Challenge — Tic-tac-toe line

**How to think about it.** Check that the input is valid first. After
that, the remaining cases only have to deal with good data. When all
three are equal, the winner is simply `line[0]`.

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

**Common mistakes.**

- Testing for `.` before the winner is fine here, because a winning line
  has no `.` in it. But testing `line[0] == line[1] && line[1] ==
  line[2]` without excluding `...` makes `.` a winner.
