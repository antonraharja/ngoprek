# 19. Operators for your types — Homework solutions

The solution files are in `exercises/19/homework/solutions/`.

## Problem 1 — Money

**How to think about it.** Calculate in cents and split only when
printing: `/ 100` and `% 100`, with two digits for the cents.

```cpp
Money operator+(Money a, Money b) {
    return {a.cents + b.cents};
}

Money operator*(Money money, int count) {
    return {money.cents * count};
}

std::ostream& operator<<(std::ostream& out, Money money) {
    return out << std::format("{}.{:02}", money.cents / 100, money.cents % 100);
}
```

    12.50
    40.55

There is no operator for money times money, because that has no meaning.
Leaving it out makes the mistake a compile error.

**Common mistakes.**

- `{}.{}` without `:02`. Then 305 cents print as `3.5`.

## Problem 2 — Dates in order

**How to think about it.** A default `<=>` compares the members from top
to bottom. For dates the order must be year, month, day.

```cpp
struct Date {
    int year = 0;
    int month = 1;
    int day = 1;

    auto operator<=>(const Date&) const = default;
};

std::ostream& operator<<(std::ostream& out, const Date& date) {
    return out << std::format("{:04}-{:02}-{:02}", date.year, date.month, date.day);
}
```

    2025-12-31
    2026-03-09
    2026-11-02

**Common mistakes.**

- Day first, as dates are often written. The 2nd of November would then
  come before the 9th of March.

## Problem 3 — Visited squares

**How to think about it.** "How many different" means a set. A set needs
an order for its elements, and the default `<=>` gives one.

```cpp
Point robot;
std::set<Point> visited = {robot};
for (char move : moves) {
    switch (move) {
    case 'R':
        ++robot.x;
        break;
    case 'L':
        --robot.x;
        break;
    case 'U':
        ++robot.y;
        break;
    case 'D':
        --robot.y;
        break;
    }
    visited.insert(robot);
}
std::cout << visited.size() << " squares\n";
```

It visits 6 squares in 7 moves.

**Common mistakes.**

- Forgetting the start square.

## Challenge — Fraction

**How to think about it.** The invariant is "reduced, with a positive
bottom". Establish it in the constructor. Every result is created by the
constructor, so every fraction obeys it, and comparing becomes simple:
equal fractions have equal members.

```cpp
class Fraction {
public:
    // The bottom must not be 0.
    Fraction(int top, int bottom) {
        int divisor = std::gcd(top, bottom);
        if (bottom < 0) {
            divisor = -divisor;
        }
        top_ = top / divisor;
        bottom_ = bottom / divisor;
    }

    int top() const { return top_; }
    int bottom() const { return bottom_; }

    bool operator==(const Fraction&) const = default;

private:
    int top_ = 0;
    int bottom_ = 1;
};

Fraction operator+(const Fraction& a, const Fraction& b) {
    return {a.top() * b.bottom() + b.top() * a.bottom(), a.bottom() * b.bottom()};
}

Fraction operator*(const Fraction& a, const Fraction& b) {
    return {a.top() * b.top(), a.bottom() * b.bottom()};
}

std::ostream& operator<<(std::ostream& out, const Fraction& value) {
    return out << value.top() << "/" << value.bottom();
}
```

    5/6
    -1/3
    true

**Common mistakes.**

- Reducing in `operator+` and `operator*`. It works until someone adds
  `operator-` and forgets.

`Fraction(1, 0)` is not a valid fraction, and nothing stops it. Chapter 27 shows how a
constructor can refuse such values.
