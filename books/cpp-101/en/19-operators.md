# 19. Operators for your types

You can write `a + b` for numbers and strings, print them with `<<`, and
compare them with `==`. Your own types can do the same.

Without operators, a struct can still do everything, through functions
with names: `add(a, b)`, `equal(a, b)`, `print(point)`. That works, but
it reads less naturally, and the library cannot use your functions. A
`std::set` does not know a function named `less_than`. It uses `<`. Once
your type has the operators, it fits in everywhere a number or a string
fits.

## An operator is a function

`a + b` for your own type calls a function named `operator+`. Define it
and the operator works.

From `exercises/19/01-point.cpp`:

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

The other two functions are new too. You do not have to write them
yourself yet; each one gets its own section below:

- `bool operator==(const Point&) const = default;` is a member function
  inside the struct, as in Chapter 18, with `const` because it only
  reads. `= default` asks the compiler to write its body: two points are
  equal when all their members are. The parameter has no name, because
  you write no body that would use it. "Comparing" below says more.
- `operator<<` is what `std::cout << player` calls. `std::ostream&` is
  the type of `std::cout`, taken and returned as a reference. "Printing"
  below explains it line by line. Until then, copy it as a pattern.

When the compiler sees `player + step` and both are `Point`s, it looks
for a function `operator+` that accepts two `Point`s, and calls it. The
line means exactly the same as `operator+(player, step)`. Operators do
not add new abilities to the language. They are a shorter way to call a
function.

Some rules stay fixed whatever you define:

- You cannot invent new operators, such as `**` or `<>`.
- You cannot change the priority. `a + b * c` always computes `b * c`
  first, for your types too.
- At least one side must be your own type. You cannot redefine `+` for
  two `int`s.

## Compound assignment

`+=` changes the left side. Because it changes the object, it is
written as a member function, inside the struct. `+` can then be built
from it.

From `exercises/19/03-plus-equals.cpp`:

```cpp
struct Point {
    int x = 0;
    int y = 0;

    Point& operator+=(const Point& other) {
        x += other.x;
        y += other.y;
        return *this;
    }

    bool operator==(const Point&) const = default;
};
```

```cpp
Point operator+(Point a, const Point& b) {
    a += b;
    return a;
}

Point operator*(const Point& point, int factor) {
    return {point.x * factor, point.y * factor};
}
```

```cpp
Point player;
Point step{1, 2};
for (int i = 0; i < 3; ++i) {
    player += step;
    std::cout << player << "\n";
}

Point jump = step * 3;
std::cout << "step * 3 = " << jump << "\n";
std::cout << "operator+ by name: " << operator+(step, step) << "\n";
std::cout << std::boolalpha << (player == jump) << "\n";
```

    (1, 2)
    (2, 4)
    (3, 6)
    step * 3 = (3, 6)
    operator+ by name: (2, 4)
    true

- Inside the member `operator+=`, `x` and `y` are the members of the
  left side. `other` is the right side.
- `return *this;` returns the object itself, as a reference.
  `this` is a pointer to the object, and Chapter 21 explains the `*`.
  Returning it is the convention, because `int` works that way too:
  `(a += b) += c` is valid.
- `operator+` takes its first parameter `a` by value. That copy is
  exactly the new point it has to return, so it adds `b` to the copy and
  returns it. The rule for adding is now written once, in `+=`.
- `operator*` takes a point and an `int`, so `step * 3` works.
  `3 * step` does not, because the order of the parameters matters. It
  needs a second function, `operator*(int, const Point&)`, if you want
  it.
- The call `operator+(step, step)` shows the function behind the `+`.
  Nobody writes it like that, but it compiles.

## Comparing

`= default` asks the compiler to write the comparison: two points are
equal when all their members are. `!=` then works as well.

Without it, there is no `==` at all. C++ does not compare structs by
itself, because comparing every member is not always right. Two
accounts could be "the same" when the account number matches, even if
the balances differ. From `exercises/19/04-no-equals.cpp`:

    exercises/19/04-no-equals.cpp: In function ‘int main()’:
    exercises/19/04-no-equals.cpp:15:14: error: no match for ‘operator==’ (operand types are ‘Point’ and ‘Point’)
       15 |     return a == b;
          |            ~ ^~ ~
          |            |    |
          |            |    Point
          |            Point

"No match for `operator==`" is the same message as for `Day + 1` in
Chapter 17. Whenever you see "no match for operator", the compiler has
looked for a function with that name and those parameter types, and
found none.

For the order, there is `operator<=>`, nicknamed the **spaceship
operator**. With `= default`, one line gives you all six comparisons:
`<`, `<=`, `>` and `>=`, and also `==` and `!=`.

From `exercises/19/02-version.cpp`:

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

The return type is written `auto`: the compiler works it out, as it
does for a variable declared with `auto`. The type is a comparison
result, which "`a <=> b` itself" below shows.

How it decides between 1.2.5 and 1.10.0:

| Member | Left | Right | Result |
|---|---|---|---|
| `major_number` | 1 | 1 | equal, go on |
| `minor_number` | 2 | 10 | less: stop here |
| `patch` | 5 | 0 | not looked at |

That is the order of numbers, which is what versions need. Text sorts
differently, one character at a time.

From `exercises/19/05-version-strings.cpp`:

```cpp
std::vector<std::string> texts = {"1.10.0", "1.2.5", "1.9.0"};
std::ranges::sort(texts);
for (const std::string& text : texts) {
    std::cout << text << "  ";
}
std::cout << "(as text)\n";

std::vector<Version> versions = {{1, 10, 0}, {1, 2, 5}, {1, 9, 0}};
std::ranges::sort(versions);
for (const auto& [a, b, c] : versions) {
    std::cout << a << "." << b << "." << c << "  ";
}
std::cout << "(as Version)\n";
```

    1.10.0  1.2.5  1.9.0  (as text)
    1.2.5  1.9.0  1.10.0  (as Version)

As text, "1.10.0" comes first, because at the third character `'1'` is
smaller than `'2'` and `'9'`. The rest of the text is not looked at. As
a `Version`, 10 is compared with 2 and 9 as numbers. This is a common
bug in programs that store versions or dates as text.

`a <=> b` itself gives a value that says "less", "equal" or "greater".
You can compare it with 0:

```cpp
Version old_one{1, 2, 5};
Version new_one{1, 10, 0};
auto result = old_one <=> new_one;
std::cout << std::boolalpha;
std::cout << "less: " << (result < 0) << ", equal: " << (result == 0)
          << ", greater: " << (result > 0) << "\n";
```

    less: true, equal: false, greater: false

You rarely write
`<=>` yourself. The compiler uses it to answer `a < b`, `a >= b` and
the rest. You define it once and get `<`, `<=`, `>` and `>=` from it.
A defaulted `<=>` also gives `==` and `!=`, so `Version` needs no
`operator==` of its own.

## Sets and maps of your own type

With an order, your type can be sorted, and it can be the key of a
`std::map` or an element of a `std::set`. A map keeps its keys sorted,
so it must be able to compare two keys.

From `exercises/19/06-map-key.cpp`:

```cpp
struct Point {
    int x = 0;
    int y = 0;

    auto operator<=>(const Point&) const = default;
};

int main() {
    std::map<Point, std::string> pieces;
    pieces[{4, 0}] = "king";
    pieces[{0, 0}] = "rook";
    pieces[{3, 0}] = "queen";
    pieces[{0, 1}] = "pawn";

    for (const auto& [square, piece] : pieces) {
        std::cout << "(" << square.x << ", " << square.y << ") " << piece << "\n";
    }
    std::cout << std::boolalpha << pieces.contains({3, 0}) << "\n";
```

    (0, 0) rook
    (0, 1) pawn
    (3, 0) queen
    (4, 0) king
    true

The squares come out sorted by `x` first, then by `y`, because that is
the order of the members. `pieces[{4, 0}]` creates the `Point` from the
braces, just as `{"Emma", 474}` created a `Book`.

Without `<=>`, the map cannot work, and the error is long. From
`exercises/19/07-no-order.cpp` (shortened: lines that end in `...` are
cut, and the notes after the error are left out):

    In file included from /usr/include/c++/15/bits/stl_tree.h:67,
                     from /usr/include/c++/15/map:64,
                     from exercises/19/07-no-order.cpp:7:
    /usr/include/c++/15/bits/stl_function.h: In instantiation of ‘constexpr bool std::less<_Tp>::operator()(const _Tp&, const _Tp&) co...
    /usr/include/c++/15/bits/stl_map.h:554:32:   required from ‘std::map<_Key, _Tp, _Compare, _Alloc>::mapped_type& std::map<_Key, _Tp...
      554 |         if (__i == end() || key_comp()(__k, (*__i).first))
          |                             ~~~~~~~~~~^~~~~~~~~~~~~~~~~~~
    exercises/19/07-no-order.cpp:17:18:   required from here
       17 |     pieces[{4, 0}] = "king";
          |                  ^
    /usr/include/c++/15/bits/stl_function.h:408:20: error: no match for ‘operator<’ (operand types are ‘const Point’ and ‘const Point’...
      408 |       { return __x < __y; }
          |                ~~~~^~~~~

Most of it is inside the library. Two lines matter:

- `required from here` points at your line, `pieces[{4, 0}] = "king";`.
  That is what started the problem.
- `error: no match for 'operator<'` says what was missing. The map
  compares keys with `<`, and `Point` has none.

This is the way to read any long message about library code: find the
`error:` line for the reason, and the line in your own file for the
place. The file names under `/usr/include` belong to the library. The
mistake is almost never there.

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

`std::cout << player << " + " << step` is read from left to right, one
`<<` at a time:

1. `std::cout << player` calls your function, which returns `std::cout`.
2. That result `<< " + "` prints the text and returns `std::cout` again.
3. That result `<< step` calls your function once more.

Each step needs the output from the step before, which is why the
function must return it.

`operator<<` cannot be a member function of `Point`. A member operator
always has your type on the left side, and here the left side is the
output. So it is written outside the struct, with the output first.

Here is what happens without the two `&`. From
`exercises/19/08-ostream-copy.cpp`:

```cpp
std::ostream operator<<(std::ostream out, const Point& point) {
    return out << "(" << point.x << ", " << point.y << ")";
}
```

The first lines of the message (shortened: the line that ends in `...`
is cut, and the notes after it are left out):

    exercises/19/08-ostream-copy.cpp: In function ‘std::ostream operator<<(std::ostream, const Point&)’:
    exercises/19/08-ostream-copy.cpp:15:53: error: use of deleted function ‘std::basic_ostream<_CharT, _Traits>::b...

A "deleted function" is one that the type forbids. `std::ostream`
forbids copying, because a copy of the terminal output would make no
sense. Two copies writing to the same screen, each with its own
settings, would interfere. Taking `out` by value, or returning by
value, is a copy, so the compiler refuses.

Because a file is an output too, the same function also works with the
file streams of Chapter 28: `file << point` writes a point to a file.

::: note
`std::format("{}", point)` does not use `operator<<`. The library has to
be told separately how to format your type, and without that the call
does not compile ("std::formatter must be specialized"). Until then,
print your types with `<<`, or write a function `to_string` that returns
the text.
:::

## When to define operators

Only when everyone would guess correctly what they do. Adding two
amounts of money is clear. Adding two players is not. In that case, a
function with a name is better.

| Type | Operator | Good idea? |
|---|---|---|
| `Point` | `a + b`, `a == b` | yes, as in mathematics |
| `Money` | `a + b`, `a * 3` | yes; `a * b` no, money times money means nothing |
| `Date` | `a < b` | yes, earlier or later |
| `Player` | `a + b` | no; write `merge_teams(a, b)` or similar |
| `Playlist` | `list + "song"` | no; `list.add("song")` says more |

When you define one operator of a family, define the others that
belong with it. A type with `+` should have `+=`. A type with `==` gets
`!=` for free. A type with `<=>` gets all four of `<`, `<=`, `>`, `>=`,
and a defaulted `<=>` gives `==` and `!=` as well.

An operator should also behave like the built-in one. `+` should not
change its arguments, and `==` should give the same answer when you
swap the two sides. Readers rely on that without checking.

::: try-this
In `exercises/19/01-point.cpp`, add `operator-` for `Point`, and print
the distance in x and y between `target` and `player`.
:::

::: try-this
In `exercises/19/06-map-key.cpp`, swap the order of `x` and `y` in the
struct. Careful: braces fill the members in order, so after the swap
`{4, 0}` sets `y` to 4 and `x` to 0, and every piece moves to another
square. To keep the squares, also write each key with names, in the new
order of the members: `pieces[{.y = 0, .x = 4}]`, and the same in the
`contains` call. Run it again and look at the order of the pieces. Then
think about which order a chess program would want.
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
Keep the sign in the top number, so that the bottom is always positive:
`Fraction(1, -2)` is stored as −1/2 and equals `Fraction(-1, 2)`.
Define `+`, `*`, `==` and `<<`. `std::gcd(a, b)` from `<numeric>` gives
the greatest common divisor.
:::

Stuck or finished? Open the
[homework solutions page](19-operators-solutions.html).
