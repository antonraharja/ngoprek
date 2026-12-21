# 18. Classes — Homework solutions

The solution files are in `exercises/18/homework/solutions/`.

## Problem 1 — Counter

**How to think about it.** One private number and three small functions.
Only `value` does not change anything, so only `value` is `const`.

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

**Common mistakes.**

- Adding `set_value`. Then the class protects nothing.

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

`static constexpr` members are constants that belong to the class, not
to each object.

## Problem 3 — Playlist

**How to think about it.** The class needs the songs and the position of
the current one. The rule is that the position is always valid. Wrap
around with `%`. The empty list is the special case in both functions,
because `% 0` would crash.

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

    (empty)
    Intro
    Main theme
    Intro

## Challenge — Tic-tac-toe board

**How to think about it.** Nine squares fit in one string. Row and
column become a position with `row * 3 + column`. There are only eight
winning lines, so list them and check each.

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

    taken square: false
    X..
    OX.
    O.X
    winner: X

`char& cell` is a reference to the square, so the function can test it
and then change it without repeating the calculation.

**Common mistakes.**

- Forgetting to exclude empty squares in `winner`. Three dots in a row
  would win an empty board.
