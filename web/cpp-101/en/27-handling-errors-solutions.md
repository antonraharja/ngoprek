# 27. Handling errors — Homework solutions

The solution files are in `exercises/27/homework/solutions/`.

## Problem 1 — Safe division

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

`return a / b;` turns into an optional by itself.

## Problem 2 — Age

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

Output for three runs:

    Age: 16
    Next year: 17

    Age: sixteen
    That is not a number.

    Age: 99999999999
    That number is too large.

**Common mistakes.**

- Converting in the middle of the output, as the original does. Then
  `Next year: ` is already printed when the exception is thrown.
- Using `age` after the `try` block. It only exists inside. Everything
  that needs the result belongs in the `try` too.

## Problem 3 — Valid dates only

**How to think about it.** Check the month first. Otherwise
`days_in_month` would be asked about month 13. The number of days
depends on the month, and for February also on the year.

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

`read_number` takes a `std::istream&`, the general type behind
`std::cin`, `std::istringstream` and the files of the next chapter. It
works with all of them.

**Common mistakes.**

- The `try` around the whole loop. Then the first mistake ends the
  program, although politely.
