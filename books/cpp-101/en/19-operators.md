# 19. Operators for your types

You can write `a + b` for numbers and strings, print them with `<<`, and
compare them with `==`. Your own types can do the same.

## An operator is a function

`a + b` for your own type calls a function named `operator+`. Define it
and the operator works:

```cpp
struct Point {
    int x = 0;
    int y = 0;

    bool operator==(const Point&) const = default;
};

Point operator+(const Point& a, const Point& b) {
    return {a.x + b.x, a.y + b.y};
}

std::ostream& operator<<(std::ostream& out, const Point& point) {
    return out << "(" << point.x << ", " << point.y << ")";
}
```

```cpp
Point player{2, 3};
Point step{1, 0};

Point target = player + step;
std::cout << player << " + " << step << " = " << target << "\n";
std::cout << std::boolalpha << (target == Point{3, 3}) << "\n";
```

    (2, 3) + (1, 0) = (3, 3)
    true

`operator+` takes two points and returns a new one. It changes neither.

## Comparing

`= default` asks the compiler to write the comparison: two points are
equal when all their members are. `!=` then works as well.

For the order, there is `operator<=>`, nicknamed the **spaceship
operator**. One line gives you all six comparisons:

```cpp
struct Version {
    int major_number = 0;
    int minor_number = 0;
    int patch = 0;

    auto operator<=>(const Version&) const = default;
};
```

```cpp
std::vector<Version> versions = {{1, 10, 0}, {1, 2, 5}, {1, 2, 0}};
std::ranges::sort(versions);
for (const auto& [a, b, c] : versions) {
    std::cout << a << "." << b << "." << c << "\n";
}
std::cout << std::boolalpha << (versions[0] < versions[1]) << "\n";
```

    1.2.0
    1.2.5
    1.10.0
    true

It compares the members **in the order in which they are written**. The
first difference decides. So put the most important member first. It is
new in C++20 and needs `#include <compare>`.

With an order, your type can be sorted, and it can be the key of a
`std::map` or an element of a `std::set`.

## Printing

`std::cout << point` calls `operator<<` with two arguments: the output
and the point.

```cpp
std::ostream& operator<<(std::ostream& out, const Point& point) {
    return out << "(" << point.x << ", " << point.y << ")";
}
```

`std::ostream` is the type of `std::cout`. The parameter is a reference,
because an output cannot be copied. The function returns the same
output, which is what makes `std::cout << a << b` possible. This
function always looks the same, so use it as a pattern.

Because files are outputs too, the same function will write points to a
file in Chapter 28.

## When to define operators

Only when everyone would guess correctly what they do. Adding two
amounts of money is clear. Adding two players is not. In that case, a
function with a name is better.

::: try-this
Add `operator-` for `Point`, and print the distance in x and y between
`target` and `player`.
:::

## Homework

::: homework
### Problem 1 — Money

Open `exercises/19/homework/01-money.cpp`. An amount is stored in cents.
Define `+`, `*` with a whole number, and `<<`, so that 1250 prints as
`12.50` and 305 as `3.05`.

### Problem 2 — Dates in order

Open `exercises/19/homework/02-date.cpp`. Define a struct `Date` that
can be sorted, and print three dates in order, in the form
`2026-03-09`.

### Problem 3 — Visited squares

Open `exercises/19/homework/03-set-of-points.cpp`. A robot starts at
(0, 0) and follows moves: `R`, `L`, `U`, `D`. How many different squares
does it visit, including the first?

### Challenge — Fraction

Open `exercises/19/homework/04-fraction.cpp`. Write a class `Fraction`
that always stays reduced: `Fraction(2, 4)` equals `Fraction(1, 2)`.
Define `+`, `*`, `==` and `<<`. `std::gcd(a, b)` from `<numeric>` gives
the greatest common divisor.
:::

Stuck or finished? Open the
[homework solutions page](19-operators-solutions.html).
