# 18. Classes — Homework solutions

The solution files are in `exercises/18/homework/solutions/`.

## Problem 1 — Counter

**How to think about it.** One private number and three small functions.
Only `value` does not change anything, so only `value` is `const`.

Write the public part first, as the list of things a user may do:
count one more, start again from 0, and look at the number. Then ask
what the class must remember to do that. One `int` is enough. It is
private, so the three functions are the only way in.

```cpp
class Counter {
public:
    void increment() { ++value_; }
    void reset() { value_ = 0; }
    int value() const { return value_; }

private:
    int value_ = 0;
};
```

```cpp
Counter visitors;
visitors.increment();
visitors.increment();
std::cout << visitors.value() << "\n";
visitors.reset();
std::cout << visitors.value() << "\n";
```

    2
    0

There is no constructor. `value_` has the default 0, and the compiler
writes the constructor without arguments, so `Counter visitors;` works.

The invariant here is "the value only goes up by one, or back to 0". It
cannot be negative and cannot jump. Code that uses a `Counter` can rely
on that without reading the class.

**Common mistakes.**

- Adding `set_value`. Then the class protects nothing.
- Forgetting `const` on `value`. Everything still works in this file,
  but a function that takes a `const Counter&` cannot read the value.
  The chapter shows the error, from
  `exercises/18/05-const-error.cpp`.
- Returning `int&` from `value`. A reference to the private member
  would let the caller write `visitors.value() = 1000;`, and the member
  is no longer protected. Return a copy of the number.

## Problem 2 — Thermostat

**How to think about it.** The invariant is "between 10 and 30". The
default of 20 fulfils it, so the only function that changes the value
must fulfil it too. `std::clamp(x, low, high)` from `<algorithm>` does
exactly this.

```cpp
class Thermostat {
public:
    void set(double temperature) {
        temperature_ = std::clamp(temperature, lowest, highest);
    }
    double temperature() const { return temperature_; }

private:
    static constexpr double lowest = 10;
    static constexpr double highest = 30;
    double temperature_ = 20;
};
```

```cpp
Thermostat room;
room.set(24.5);
std::cout << room.temperature() << "\n";
room.set(500);
std::cout << room.temperature() << "\n";
```

    24.5
    30

`std::clamp` returns the value itself when it is in range, and the
nearest limit otherwise:

| `temperature` | `std::clamp(temperature, lowest, highest)` |
|---|---|
| 24.5 | 24.5 |
| 500 | 30 |
| −3 | 10 |
| 10 | 10 |

`static constexpr` members are constants that belong to the class, not
to each object. They are private, because the limits are a detail of
this thermostat. Code outside only needs `set` and `temperature`.

The limits are `double`, like the temperature, and that matters.
`std::clamp` wants all three arguments of the same type. With the
numbers written directly, the call does not compile. From
`exercises/18/10-clamp-types.cpp`:

```cpp
double temperature = 500;
std::cout << std::clamp(temperature, 10, 30) << "\n";
```

    exercises/18/10-clamp-types.cpp: In function ‘int main()’:
    exercises/18/10-clamp-types.cpp:12:28: error: no matching function for call to ‘clamp(double&, int, int)’
       12 |     std::cout << std::clamp(temperature, 10, 30) << "\n";
          |                  ~~~~~~~~~~^~~~~~~~~~~~~~~~~~~~~
    exercises/18/10-clamp-types.cpp:12:28: note: there are 2 candidates
    In file included from /usr/include/c++/15/algorithm:63,
                     from exercises/18/10-clamp-types.cpp:7:
    /usr/include/c++/15/bits/stl_algo.h:3636:5: note: candidate 1: ‘template<class _Tp> constexpr const _Tp& std::clamp(const _Tp&, const _Tp&, const _Tp&)’
     3636 |     clamp(const _Tp& __val, const _Tp& __lo, const _Tp& __hi)
          |     ^~~~~
    /usr/include/c++/15/bits/stl_algo.h:3636:5: note: template argument deduction/substitution failed:
    exercises/18/10-clamp-types.cpp:12:28: note:   deduced conflicting types for parameter ‘const _Tp’ (‘double’ and ‘int’)
       12 |     std::cout << std::clamp(temperature, 10, 30) << "\n";
          |                  ~~~~~~~~~~^~~~~~~~~~~~~~~~~~~~~
    /usr/include/c++/15/bits/stl_algo.h:3656:5: note: candidate 2: ‘template<class _Tp, class _Compare> constexpr const _Tp& std::clamp(const _Tp&, const _Tp&, const _Tp&, _Compare)’
     3656 |     clamp(const _Tp& __val, const _Tp& __lo, const _Tp& __hi, _Compare __comp)
          |     ^~~~~
    /usr/include/c++/15/bits/stl_algo.h:3656:5: note: candidate expects 4 arguments, 3 provided

The notes under candidate 1 give the reason: "deduced
conflicting types ... (`double` and `int`)". Candidate 2 fails only
because it takes four arguments. `std::clamp` is a template, a function written
once for any type, as Chapter 26 shows. The compiler works out the type
from the arguments, and here it finds two different ones. Write `10.0`
and `30.0`, or use constants of the right type, as the solution does.

**Common mistakes.**

- Keeping `temperature` public and adding `set`. Then `set` is only a
  suggestion, as in the struct at the start of the chapter.
- Checking with `if` and doing nothing when the value is outside the
  range. The problem says that a value outside becomes the nearest
  limit, so 500 must give 30, not leave the old value.
- Writing the check twice, in a constructor and in `set`. If you add a
  constructor, let it call `set`, so the rule exists in one place.

## Problem 3 — Playlist

**How to think about it.** The class needs the songs and the position of
the current one. The rule is that the position is always valid. Wrap
around with `%`. The empty list is the special case in both functions.
In `next`, `% 0` would crash. In `current`, `songs_[0]` would read an
element that does not exist, so it returns `(empty)`, as the problem
asks.

```cpp
class Playlist {
public:
    void add(const std::string& song) { songs_.push_back(song); }

    void next() {
        if (!songs_.empty()) {
            position_ = (position_ + 1) % songs_.size();
        }
    }

    std::string current() const {
        return songs_.empty() ? "(empty)" : songs_[position_];
    }

private:
    std::vector<std::string> songs_;
    std::size_t position_ = 0;
};
```

```cpp
Playlist list;
std::cout << list.current() << "\n";
list.add("Intro");
list.add("Main theme");
for (int i = 0; i < 3; ++i) {
    std::cout << list.current() << "\n";
    list.next();
}
```

    (empty)
    Intro
    Main theme
    Intro

The position during the loop, with two songs:

| Step | `position_` before | `current()` | `position_` after `next()` |
|---|---|---|---|
| 1 | 0 | Intro | (0 + 1) % 2 = 1 |
| 2 | 1 | Main theme | (1 + 1) % 2 = 0 |
| 3 | 0 | Intro | 1 |

`current()` on an empty playlist returns the text `(empty)` in place of
reading `songs_[0]`, which does not exist. Indexing an empty vector is
undefined behaviour: it may crash, or it may return garbage. Returning
a fixed text is one way to keep the class safe. Chapter 27 shows how a
function can report an error instead.

`position_` is a `std::size_t`, the type of `songs_.size()`. Using
`int` would mix signed and unsigned types. It works here, but g++ warns
as soon as two such values are compared, for example
`position_ < songs_.size()`.

**Common mistakes.**

- `position_ = position_ + 1;` without the wrap. After the last song,
  `current()` reads past the end of the vector.
- Wrapping in `current()` in place of `next()`. Then `position_` keeps
  growing, and the invariant "the position is always valid" only holds
  sometimes.
- Forgetting the empty case in `next()`. `% 0` is a division by zero,
  which is undefined behaviour. On Linux the program usually stops with
  `Floating point exception`.

## Challenge — Tic-tac-toe board

**How to think about it.** Nine squares fit in one string. Row and
column become a position with `row * 3 + column`. There are only eight
winning lines, so list them and check each.

The positions in the string, laid out as the board:

| | column 0 | column 1 | column 2 |
|---|---|---|---|
| row 0 | 0 | 1 | 2 |
| row 1 | 3 | 4 | 5 |
| row 2 | 6 | 7 | 8 |

Each row starts 3 further than the one above, so row 1, column 2 is
1 × 3 + 2 = 5. The winning lines are then three rows (0 1 2, 3 4 5,
6 7 8), three columns (0 3 6, 1 4 7, 2 5 8) and two diagonals (0 4 8,
2 4 6).

```cpp
class Board {
public:
    bool place(int row, int column, char mark) {
        if (row < 0 || row > 2 || column < 0 || column > 2) {
            return false;
        }
        char& cell = cells_[row * 3 + column];
        if (cell != empty) {
            return false;
        }
        cell = mark;
        return true;
    }

    // 'X' or 'O', or '.' when nobody has won.
    char winner() const {
        constexpr std::array<std::array<int, 3>, 8> lines = {{
            {0, 1, 2}, {3, 4, 5}, {6, 7, 8},  // rows
            {0, 3, 6}, {1, 4, 7}, {2, 5, 8},  // columns
            {0, 4, 8}, {2, 4, 6},             // diagonals
        }};
        for (const auto& [a, b, c] : lines) {
            if (cells_[a] != empty && cells_[a] == cells_[b] && cells_[b] == cells_[c]) {
                return cells_[a];
            }
        }
        return empty;
    }

    void print() const {
        for (int row = 0; row < 3; ++row) {
            std::cout << cells_.substr(row * 3, 3) << "\n";
        }
    }

private:
    static constexpr char empty = '.';
    std::string cells_ = std::string(9, empty);
};
```

```cpp
Board board;
board.place(0, 0, 'X');
board.place(1, 0, 'O');
board.place(1, 1, 'X');
std::cout << std::boolalpha << "taken square: " << board.place(1, 1, 'O') << "\n";
board.place(2, 0, 'O');
board.place(2, 2, 'X');
board.print();
std::cout << "winner: " << board.winner() << "\n";
```

    taken square: false
    X..
    OX.
    O.X
    winner: X

`char& cell` is a reference to the square, so the function can test it
and then change it without repeating the calculation.

`place` checks the range before it calculates the position. With
`row = 5`, the position would be 15, past the end of the string. The
order of the two checks is what keeps `cells_[...]` safe.

In `winner`, `const auto& [a, b, c]` takes each line apart into its
three positions. For the board above, the line `{0, 4, 8}` holds `X`,
`X` and `X`, so `winner` returns `'X'`.

`lines` is a `std::array` of eight `std::array<int, 3>`, and it starts
with two braces. A `std::array` is a struct with a plain array inside,
so the outer pair of braces is for the `std::array` and the second pair
for the array inside it. Each `{0, 1, 2}` is then one line. With only
one pair, the compiler takes `{0, 1, 2}` as the whole array inside, and
the next line does not fit. This is the error with one pair in
`exercises/18/homework/solutions/04-tic-tac-toe.cpp`:

    exercises/18/homework/solutions/04-tic-tac-toe.cpp: In member function ‘char Board::winner() const’:
    exercises/18/homework/solutions/04-tic-tac-toe.cpp:30:9: error: too many initializers for ‘const std::array<std::array<int, 3>, 8>’
       30 |         };
          |         ^

The class keeps two rules: the board always has nine squares, and a
square that is taken stays taken. `place` is the only function that
changes `cells_`, and it refuses both kinds of bad move.

**Common mistakes.**

- Forgetting to exclude empty squares in `winner`. Three dots in a row
  would win an empty board.
- `char cell = cells_[...]` without the `&`. Then `cell` is a copy, the
  mark goes into the copy, and the board stays empty. `place` still
  returns `true`, so nothing points at the bug except the printed
  board.
- `column * 3 + row`. The winner is still found, because the list of
  lines looks the same with rows and columns swapped, but `print` shows
  the board mirrored along the diagonal.
