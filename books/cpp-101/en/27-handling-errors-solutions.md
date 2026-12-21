# 27. Handling errors — Homework solutions

The solution files are in `exercises/27/homework/solutions/`.

## Problem 1 — Safe division

**How to think about it.** Division by 0 has no answer, and that is a
normal outcome for a function that is called with numbers somebody
typed. "Maybe no result" is what `std::optional` is for. Only the
return type and one `if` change. The caller then has to look before it
uses the result.

```cpp
std::optional<int> divide(int a, int b) {
    if (b == 0) {
        return std::nullopt;
    }
    return a / b;
}

int main() {
    for (int b : {3, 0}) {
        if (auto result = divide(10, b)) {
            std::cout << "10 / " << b << " = " << *result << "\n";
        } else {
            std::cout << "10 / " << b << " is not possible\n";
        }
    }
```

    10 / 3 = 3
    10 / 0 is not possible

`return a / b;` turns into an optional by itself.

`if (auto result = divide(10, b))` declares `result` and tests it in
one line. `result` only exists inside the `if` and its `else`, which is
where it is needed. In the `else` branch it is empty, so the code there
does not use `*result`.

The test asks whether there **is** a value, not what the value is. A
result of 0 is still a result. `exercises/27/homework/solutions/01-safe-divide-zero.cpp`:

```cpp
int main() {
    if (auto result = divide(0, 5)) {
        std::cout << "0 / 5 has a result: " << *result << "\n";
    }
    if (divide(0, 5) == 0) {
        std::cout << "compared with 0: equal\n";
    }
    if (divide(5, 0) != 0) {
        std::cout << "5 / 0 is not equal to 0\n";
    }
    return 0;
}
```

    0 / 5 has a result: 0
    compared with 0: equal
    5 / 0 is not equal to 0

`0 / 5` is 0, and the optional holds that 0, so the `if` is true. An
optional can also be compared with a value directly: `== 0` is true
only when it holds 0, and an empty optional is equal to no number at
all.

**Common mistakes.**

- Returning 0 or -1 for "not possible". `10 / 20` is 0 too, so the
  caller cannot tell the two apart, the problem from the start of the
  chapter.
- `std::cout << *divide(10, 0);`. It compiles, and it is undefined
  behaviour: `*` does not check. Test first, or use `value_or`.

## Problem 2 — Age

**How to think about it.** `std::stoi` can fail in two ways, and each
has its own exception type. Two `catch` blocks after one `try` give two
messages. Everything that needs the number goes inside the `try`,
because the number only exists after a successful conversion.

```cpp
try {
    int age = std::stoi(text);
    std::cout << "Next year: " << age + 1 << "\n";
} catch (const std::invalid_argument&) {
    std::cout << "That is not a number.\n";
} catch (const std::out_of_range&) {
    std::cout << "That number is too large.\n";
}
```

Three runs, each with one line of input:

Input:

```text
16
```

Output:

    Age: 16
    Next year: 17

Input:

```text
sixteen
```

Output:

    Age: sixteen
    That is not a number.

Input:

```text
99999999999
```

Output:

    Age: 99999999999
    That number is too large.

The `catch` blocks have no name after the type: `catch (const
std::invalid_argument&)`. The message does not use the exception, so
there is no need to name it. A name is only needed to call `what()`.

`std::stoi` is not strict, as the chapter showed. A run with a word
after the number:

Input:

```text
16 years
```

Output:

    Age: 16 years
    Next year: 17

For this program that is fine. If it must not be, use `parse_int` from
the chapter in place of `std::stoi`, and an optional in place of the
exceptions.

**Common mistakes.**

- Converting in the middle of the output, as the original does. Then
  `Next year: ` is already printed when the exception is thrown.
- Using `age` after the `try` block. It only exists inside. Everything
  that needs the result belongs in the `try` too.
- Catching only `std::invalid_argument`. Then a number that is too
  large ends the program with `terminate called`.

`exercises/27/homework/solutions/02-age-wrong.cpp` puts the `try` around
the original line:

```cpp
try {
    std::cout << "Next year: " << std::stoi(text) + 1 << "\n";
} catch (const std::invalid_argument&) {
    std::cout << "That is not a number.\n";
}
```

Input:

```text
sixteen
```

Output:

    Age: sixteen
    Next year: That is not a number.

`<<` runs from left to right. `"Next year: "` is sent to the output
first. Then `std::stoi` is called and throws, and the rest of the line
never happens. Half a line is left on the screen. Converting first, in
its own statement, avoids it.

## Problem 3 — Valid dates only

**How to think about it.** Check the month first. Otherwise
`days_in_month` would be asked about month 13. The number of days
depends on the month, and for February also on the year.

A class whose constructor checks its arguments, and private members
that nobody else can change, together guarantee that every object is
valid. A struct with public members cannot promise that: anyone can
write `date.day = 31` afterwards.

The leap year rule has three parts: every fourth year, except every
hundredth, except every four hundredth. `is_leap` puts the exceptions
first:

```cpp
bool is_leap(int year) {
    return year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
}
```

| Year | `% 400 == 0` | `% 4 == 0` | `% 100 != 0` | Leap year |
|---|---|---|---|---|
| 2026 | no | no | yes | no |
| 2028 | no | yes | yes | yes |
| 2100 | no | yes | no | no |
| 2000 | yes | yes | no | yes |

A version with only `year % 4 == 0` is right for every year you are
likely to test with, and wrong for 2100. Put 2100 and 2000 in the tests.

```cpp
int days_in_month(int year, int month) {
    constexpr std::array<int, 12> days = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && is_leap(year)) {
        return 29;
    }
    return days.at(month - 1);
}

class Date {
public:
    Date(int year, int month, int day) : year_(year), month_(month), day_(day) {
        if (month < 1 || month > 12) {
            throw std::invalid_argument(std::format("there is no month {}", month));
        }
        if (day < 1 || day > days_in_month(year, month)) {
            throw std::invalid_argument(std::format("month {} has no day {}", month, day));
        }
    }

    void print() const { std::cout << std::format("{:04}-{:02}-{:02}\n", year_, month_, day_); }

private:
    int year_;
    int month_;
    int day_;
};
```

    2028-02-29
    error: month 2 has no day 31

After this, every `Date` in the program is valid. No other function has
to check again.

`days.at(month - 1)` would throw `std::out_of_range` for month 13 by
itself. The constructor checks the month first anyway, because the
message "there is no month 13" is more useful than the general text
of `at`. The `at` stays as a safety net.

Notice that `main` prints the first date and then the error. The second
`Date` was never made. The `print()` after its constructor never runs.

**Common mistakes.**

- `days_in_month` with 12 `if`s. The array is shorter and easier to
  check against a calendar.
- Checking in a separate function `is_valid` that the caller must
  remember to call. The constructor is the one place that every `Date`
  passes through.

## Challenge — Calculator for whole lines

**How to think about it.** A line is a number, followed by any number of
pairs of operation and number. Each mistake throws, wherever it is
found. One `catch` in the loop turns all of them into messages.

```cpp
double read_number(std::istream& in) {
    double number = 0;
    if (!(in >> number)) {
        throw std::runtime_error("a number is missing");
    }
    return number;
}

double calculate(const std::string& line) {
    std::istringstream in(line);
    double result = read_number(in);
    char operation = ' ';
    while (in >> operation) {
        double number = read_number(in);
        switch (operation) {
        case '+':
            result += number;
            break;
        case '-':
            result -= number;
            break;
        case '*':
            result *= number;
            break;
        case '/':
            if (number == 0) {
                throw std::runtime_error("division by zero");
            }
            result /= number;
            break;
        default:
            throw std::runtime_error(std::string("unknown operation ") + operation);
        }
    }
    return result;
}
```

```cpp
while (std::cout << "> " && std::getline(std::cin, line)) {
    try {
        std::cout << calculate(line) << "\n";
    } catch (const std::runtime_error& error) {
        std::cout << "error: " << error.what() << "\n";
    }
}
```

Trace `3 + 4 * 2`:

| Step | Read | `result` |
|---|---|---|
| `read_number` | 3 | 3 |
| loop | `+`, 4 | 7 |
| loop | `*`, 2 | 14 |
| `in >> operation` fails | nothing left | 14 is returned |

The other lines of the example in the chapter:

- `8 / 0`: the `case '/'` throws `division by zero`.
- `5 +`: the loop reads `+`, then `read_number` finds nothing and
  throws `a number is missing`.
- `2 ? 3`: `?` is read as an operation, 3 as its number, and then the
  `default` of the `switch` throws.

`read_number` takes a `std::istream&`, the general type behind
`std::cin`, `std::istringstream` and the files of the next chapter. It
works with all of them.

Why check for 0 yourself? Dividing a `double` by 0 does not throw. It
gives a special value, as
`exercises/27/homework/solutions/04-divide-doubles.cpp` shows:

    inf
    -inf

`inf` is "infinity". Without the check, the calculator would print
`inf`, and any further step would go on with it. For whole numbers,
division by 0 is undefined behaviour. C++ throws nothing in either case,
so a program that wants a message must check.

The parser has limits. `>>` into a `double` stops at the first
character that cannot belong to a number, so spaces are optional, and
an empty line has no number:

Input:

```text
3+4*2

1 2
```

Output:

    > 3+4*2
    14
    >
    error: a number is missing
    > 1 2
    error: a number is missing
    >

`1 2` gives a confusing message: the `2` is read as a `char`
operation, and then the number after it is missing. A better message
would need a check that the operation is one of `+ - * /` before
reading the number. That is a good improvement to try.

**Common mistakes.**

- The `try` around the whole loop. Then the first mistake ends the
  program, although politely.
- Reading the operation into a `std::string` with `>>`. Then `3 + 4`
  works, but `3 +4` and `3+4` do not: `>>` into a string reads up to
  the next space, so the operation would be `+4`.
- Catching `std::exception` in `calculate` and returning 0. Then the
  caller prints 0 for every mistake, and the user cannot tell an error
  from a result.
