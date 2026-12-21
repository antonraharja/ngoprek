# 19. Operators for your types — Homework solutions

The solution files are in `exercises/19/homework/solutions/`.

## Problem 1 — Money

**How to think about it.** Calculate in cents and split only when
printing: `/ 100` and `% 100`, with two digits for the cents.

Why cents, and not a `double` with 12.5? A `double` stores most
decimal fractions only approximately, as Chapter 6 showed, and with
money the small errors add up and show in the last digit. Whole cents
are exact. The struct makes the unit part of the type: a `Money` is
always cents, so nobody has to remember it.

Then decide which operators make sense for money:

| Expression | Meaning | Defined |
|---|---|---|
| `price + delivery` | two amounts together | yes |
| `price * 3` | three of the same | yes |
| `price * delivery` | money times money | no, it means nothing |
| `std::cout << price` | print as 12.50 | yes |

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

```cpp
Money price{1250};
Money delivery{305};
std::cout << price << "\n";
std::cout << price * 3 + delivery << "\n";
```

    12.50
    40.55

There is no operator for money times money, because that has no meaning.
Leaving it out makes the mistake a compile error.

The parameters are `Money` by value, not `const Money&`. A `Money` is
one `long long`, 8 bytes, the same size as a `double`, so copying it
costs nothing. Both forms are correct.

`price * 3 + delivery` uses the normal priority: first `price * 3`,
which is 3750 cents, then `+ delivery`, which gives 4055, printed as
40.55.

**Common mistakes.**

- `{}.{}` without `:02`. Then 305 cents print as `3.5`. The example
  after this list shows it.
- Storing the amount as `double`. It seems simpler, but 0.1 + 0.2 is
  not exactly 0.3 in a `double`.
- Negative amounts. With −305 cents, `/ 100` gives −3 and `% 100`
  gives −5, and the format prints `-3.-5`. The homework does not need
  them, but a real program would print the sign once and then the
  digits of the positive amount.

`exercises/19/09-cents-format.cpp` prints three amounts both ways:

     1250 cents: 12.50  or  12.50
      305 cents: 3.5  or  3.05
        7 cents: 0.7  or  0.07

`305 % 100` is the number 5. The format `{}` prints it as `5`, and
`{:02}` pads it to two digits with a leading zero. The mistake only
shows for amounts whose cents are below 10, so test with such an
amount.

## Problem 2 — Dates in order

**How to think about it.** A default `<=>` compares the members from top
to bottom. For dates the order must be year, month, day.

Think about how you compare two dates by hand. You look at the years
first. Only when they are the same do the months matter, and the days
only when the months are the same too. That is exactly what a default
`<=>` does, if the members are written in that order.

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

```cpp
std::vector<Date> dates = {{2026, 11, 2}, {2025, 12, 31}, {2026, 3, 9}};
std::ranges::sort(dates);
for (const Date& date : dates) {
    std::cout << date << "\n";
}
```

    2025-12-31
    2026-03-09
    2026-11-02

`{:04}-{:02}-{:02}` prints the year with four digits and the month and
day with two, so March becomes `03`. This form, year first, has the
useful property that sorting the text gives the same order as sorting
the dates.

**Common mistakes.**

- Day first, as dates are often written. The 2nd of November would then
  come before the 9th of March. From
  `exercises/19/10-date-day-first.cpp`, with the same three dates:

  ```cpp
  struct Date {
      int day = 1;  // wrong: the day decides first
      int month = 1;
      int year = 0;

      auto operator<=>(const Date&) const = default;
  };
  ```

      2026-11-02
      2026-03-09
      2025-12-31

  The 2nd sorts before the 9th, and the 9th before the 31st, whatever
  the months and years are. The code compiles and looks reasonable,
  which is what makes this mistake dangerous. Test with dates that
  differ in more than one member.
- Forgetting `#include <compare>`. With g++ 15 this file compiles
  anyway, because another header happens to include it, but a different
  compiler or version may refuse. Include what you use.

## Problem 3 — Visited squares

**How to think about it.** "How many different" means a set. A set needs
an order for its elements, and the default `<=>` gives one.

The robot's position is two numbers that belong together, so it is a
`Point`. A set keeps each value once: inserting a square that is
already there changes nothing. So insert every square the robot stands
on, and the size of the set is the answer.

```cpp
std::string moves = "RRULLDR";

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

    6 squares

The robot's path for `RRULLDR`:

| Move | Position | New square? | Set size |
|---|---|---|---|
| start | (0, 0) | yes | 1 |
| R | (1, 0) | yes | 2 |
| R | (2, 0) | yes | 3 |
| U | (2, 1) | yes | 4 |
| L | (1, 1) | yes | 5 |
| L | (0, 1) | yes | 6 |
| D | (0, 0) | no | 6 |
| R | (1, 0) | no | 6 |

It visits 6 squares in 7 moves.

The `switch` has no `default`. Any other character is ignored: the
robot stays where it is, and inserting its square again changes
nothing.

**Common mistakes.**

- Forgetting the start square. The set then starts empty, and the
  answer is 5.
- Using a `std::vector<Point>` and counting its size. A vector keeps
  duplicates, so the answer is 8, one per position in the table.
- Writing `operator<` by hand with only `x`. Then (2, 0) and (2, 1)
  count as the same square, because neither is less than the other.
  The default `<=>` compares all members, which is what you want.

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

```cpp
Fraction half(1, 2);
Fraction third(1, 3);
std::cout << half + third << "\n";
std::cout << half * Fraction(2, -3) << "\n";
std::cout << std::boolalpha << (Fraction(2, 4) == half) << "\n";
```

    5/6
    -1/3
    true

The constructor for the second line, `half * Fraction(2, -3)`, runs
twice:

| Call | `std::gcd` | `bottom < 0`? | `divisor` | Result |
|---|---|---|---|---|
| `Fraction(2, -3)` | 1 | yes | −1 | −2/3 |
| `Fraction(1 * -2, 2 * 3)` | 2 | no | 2 | −1/3 |

`std::gcd` never gives a negative number, even for negative arguments.
Making the divisor negative when the bottom is negative moves the sign
to the top. So −1/3 and 1/−3 both end up as −1/3, and `==` sees them as
equal.

`operator+` uses the rule from school: a/b + c/d = (ad + cb) / bd. It
does not reduce. It passes the unreduced numbers to the constructor,
which does. For 1/2 + 1/3, that is (3 + 2) / 6 = 5/6, already reduced.

The defaulted `==` works only because of the invariant. Without reducing,
2/4 and 1/2 would have different members, and the default `==` would
say they differ.

**Common mistakes.**

- Reducing in `operator+` and `operator*`. It works until someone adds
  `operator-` and forgets.
- Forgetting the sign rule. Then `Fraction(1, -2)` and `Fraction(-1, 2)`
  have different members and do not compare as equal, although they
  are the same number.
- Making `top_` and `bottom_` public. Then anyone can write
  `half.bottom_ = 4;`, and the fraction is no longer reduced. The
  invariant needs a class.

`Fraction(1, 0)` is not a valid fraction, and nothing stops it. Chapter
27 shows how a constructor can refuse such values.
