# 26. Templates — Homework solutions

The solution files are in `exercises/26/homework/solutions/`.

## Problem 1 — Largest

**How to think about it.** Replace `int` with `T` where it means the
element. Elements may now be large, so the loop uses a reference.

```cpp
template <typename T>
T largest(const std::vector<T>& values) {
    T best = values.at(0);
    for (const T& value : values) {
        if (value > best) {
            best = value;
        }
    }
    return best;
}
```

    9
    1.5
    plum

**Common mistakes.**

- `largest({4, 9, 2})`. With a template, the compiler cannot guess the
  type from bare braces. Write `std::vector<int>{4, 9, 2}`.

## Problem 2 — Print all

**How to think about it.** A comma belongs between two elements, so
before every element except the first.

```cpp
void print_all(const std::ranges::range auto& values) {
    std::cout << "[";
    bool first = true;
    for (const auto& value : values) {
        if (!first) {
            std::cout << ", ";
        }
        std::cout << value;
        first = false;
    }
    std::cout << "]\n";
}
```

    [1, 2, 3]
    [apple, pear]
    [a, b, c]

A string is a range of characters, so it works too.

## Problem 3 — Queue

```cpp
template <typename T>
class Queue {
public:
    void push(T value) { values_.push_back(std::move(value)); }

    // The queue must not be empty.
    T pop() {
        T front = std::move(values_.front());
        values_.pop_front();
        return front;
    }

    std::size_t size() const { return values_.size(); }
    bool empty() const { return values_.empty(); }

private:
    std::deque<T> values_;
};
```

The difference with the stack is one word: `front` in place of `back`.
Removing the first element of a vector would move all the others.
`std::deque` does not have that problem.

The library has `std::queue` and `std::stack`.

## Challenge — Grid

**How to think about it.** The position in the vector is
`row * columns + column`, as on the tic-tac-toe board. Put it in one
private function. `at` exists twice: the `const` version is for a grid
that may only be read, which `operator<<` needs.

```cpp
class Grid {
public:
    Grid(int rows, int columns, const T& start)
        : rows_(rows), columns_(columns), cells_(rows * columns, start) {}

    T& at(int row, int column) { return cells_.at(index(row, column)); }
    const T& at(int row, int column) const { return cells_.at(index(row, column)); }

    int rows() const { return rows_; }
    int columns() const { return columns_; }

private:
    std::size_t index(int row, int column) const {
        if (column < 0 || column >= columns_) {
            return cells_.size();  // outside, so at() stops the program
        }
        return row * columns_ + column;
    }

    int rows_;
    int columns_;
    std::vector<T> cells_;
};
```

    . . . .
    . . # .
    0 5
    0 0

**Common mistakes.**

- Trusting `cells_.at` alone. On a grid of 4 columns, column 5 of row 0
  would silently be column 1 of row 1.
