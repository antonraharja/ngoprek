# 26. Templates — Homework solutions

The solution files are in `exercises/26/homework/solutions/`.

## Problem 1 — Largest

**How to think about it.** Replace `int` with `T` where it means the
element. Elements may now be large, so the loop uses a reference.

Go through the original line by line and ask, for each `int`: is this
the type of an element? In `largest`, all three are: the result, the
type inside the vector, and `best`. The loop variable is one too, and
it becomes `const T&`, because copying every string of a long vector
just to compare it would be wasted work. For `int` the reference costs
nothing extra, so one version suits both.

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

For strings, `>` compares letter by letter, like a dictionary for
words in lower case. `"plum"` comes after `"pear"`, because the second
letters differ and `l` comes after `e`.
The template does not know anything about strings. It only uses `>`,
and each type brings its own meaning of `>`.

The template still has the rule of the original: the vector must not be
empty. `values.at(0)` on an empty vector stops the program with an
error instead of reading memory that does not exist.

**Common mistakes.**

- `largest({4, 9, 2})`. With a template, the compiler cannot guess the
  type from bare braces. Write `std::vector<int>{4, 9, 2}`.
- Forgetting to change the return type. `int largest(const
  std::vector<T>&)` compiles for `int` and `double`, but for `double`
  the result is cut to a whole number, and for strings it does not
  compile at all.

`exercises/26/homework/solutions/01-largest-wrong.cpp` keeps the braces
of the original `main`:

    exercises/26/homework/solutions/01-largest-wrong.cpp: In function ‘int main()’:
    exercises/26/homework/solutions/01-largest-wrong.cpp:22:25: error: no matching function for call to ‘largest(<brace-enclosed initializer list>)’
       22 |     std::cout << largest({4, 9, 2}) << "\n";
          |                  ~~~~~~~^~~~~~~~~~~
    exercises/26/homework/solutions/01-largest-wrong.cpp:22:25: note: there is 1 candidate
    exercises/26/homework/solutions/01-largest-wrong.cpp:11:3: note: candidate 1: ‘template<class T> T largest(const std::vector<T>&)’
       11 | T largest(const std::vector<T>& values) {
          |   ^~~~~~~
    exercises/26/homework/solutions/01-largest-wrong.cpp:11:3: note: template argument deduction/substitution failed:
    exercises/26/homework/solutions/01-largest-wrong.cpp:22:25: note:   couldn’t deduce template parameter ‘T’
       22 |     std::cout << largest({4, 9, 2}) << "\n";
          |                  ~~~~~~~^~~~~~~~~~~

"Couldn't deduce template parameter `T`": the braces are not a vector
yet. They could become a vector, but only once `T` is known, and `T`
is what the compiler was trying to find out. With a normal function
that takes `std::vector<int>`, there is nothing to find out, which is
why the original compiled.

## Problem 2 — Print all

**How to think about it.** A comma belongs between two elements, so
before every element except the first.

There are two ways to say "between". Print a comma after every element
except the last, or before every element except the first. In a range
of any kind, you cannot easily tell whether an element is the last
one, but you can always remember whether you have printed one before.
So a `bool` called `first` starts as `true` and becomes `false` after
the first element.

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

A string is a range of characters, so it works too. A `std::set` keeps
its elements sorted, which is why `apple` is printed before `pear`,
although the code lists them the other way round.

Trace `print_all` for `{1, 2, 3}`:

| Element | `first` before | Printed | `first` after |
|---|---|---|---|
| | | `[` | `true` |
| 1 | `true` | `1` | `false` |
| 2 | `false` | `, 2` | `false` |
| 3 | `false` | `, 3` | `false` |
| | | `]` | |

**Common mistakes.**

- A comma after every element. That is the first idea most people
  write, in `exercises/26/homework/solutions/02-print-all-wrong.cpp`:

  ```cpp
  for (const auto& value : values) {
      std::cout << value << ", ";
  }
  ```

      [1, 2, 3, ]
      []

  The empty vector is right by luck. The other one has a comma too many.

- Calling it with a `std::map`. A map is a range, so the concept lets it
  through, but its elements are pairs of key and value, and `<<` cannot
  print a pair. `exercises/26/homework/solutions/02-print-all-map-wrong.cpp`
  shows how long such a message is. It is counted here, not printed.
  The number depends on the version of g++:

  ```bash
  g++ -std=c++20 -Wall -Wextra -pedantic -o print-all-map-wrong exercises/26/homework/solutions/02-print-all-map-wrong.cpp 2>&1 | wc -l
  ```

  Output:

  ```text
  352
  ```

  The first lines are all you need:

      exercises/26/homework/solutions/02-print-all-map-wrong.cpp: In instantiation of ‘void print_all(const auto:10&) [with auto:10 = std::map<std::__cxx11::basic_string<char>, int>]’:
      exercises/26/homework/solutions/02-print-all-map-wrong.cpp:28:14:   required from here
         28 |     print_all(ages);
            |     ~~~~~~~~~^~~~~~
      exercises/26/homework/solutions/02-print-all-map-wrong.cpp:20:19: error: no match for ‘operator<<’ (operand types are ‘std::ostream’ {aka ‘std::basic_ostream<char>’} and ‘const std::pair<const std::__cxx11::basic_string<char>, int>’)
         20 |         std::cout << value;

  "In instantiation of" with `auto:10 = std::map<...>` says which type
  was filled in. "Required from here" is your call. The error is "no
  match for `operator<<`" with a `std::pair` on the right. The remaining
  lines list every `<<` that the compiler tried, and none of them is
  useful. To print a map, loop over it with `const auto& [key, value]`
  as in Chapter 15, or write a separate `print_all` for maps.

## Problem 3 — Queue

**How to think about it.** Start from `Stack` and ask what changes. A
stack takes from the end where it puts. A queue puts at the back and
takes from the front. So `push` stays the same, and `pop` must look at
the front.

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

    2 waiting
    Keiko
    Arif

Compared with the stack, `pop` uses `front` and `pop_front` in place of
`back` and `pop_back`, the elements are in a `std::deque` in place of a
vector, and `size` is new. Removing the first element of a vector would
move all the others. `std::deque` does not have that problem.

How large is the difference? A vector keeps its elements side by side,
starting at the first place. `values_.erase(values_.begin())` must move
every remaining element one place forward. For a queue with 10,000
people, every `pop` moves 9,999 strings. A `std::deque` stores its
elements in blocks and remembers where the first one is, so
`pop_front` only moves that mark.

| | `std::vector` | `std::deque` |
|---|---|---|
| add or remove at the back | fast | fast |
| add or remove at the front | slow: moves all elements | fast |
| elements side by side in memory | yes | in blocks |
| use for | almost everything | queues, and lists that grow at both ends |

`size` returns `std::size_t`, the type that `size()` of every standard
container returns. Returning `int` would compile, with a conversion
that `-Wall` does not mention, but it would not match the rest of the
library.

The library has `std::queue` and `std::stack`, in `<queue>` and
`<stack>`. They are class templates built in the same way: a small
class around a `std::deque`.

**Common mistakes.**

- Calling `pop` on an empty queue. `front()` of an empty deque is
  undefined behaviour, as `back()` is for the stack. The loop in `main`
  asks `empty()` before every `pop`.
- `T front = values_.front();` without `std::move`. It works, but it
  copies a string that is removed right after.

## Challenge — Grid

**How to think about it.** The position in the vector is
`row * columns + column`, as `row * 3 + column` on the tic-tac-toe board
of the Chapter 18 solutions. Put it in one private function. `at` exists twice: the
`const` version is for a grid that may only be read, which `operator<<`
needs.

Picture a grid of 2 rows and 4 columns, stored row after row in one
vector of 8 cells:

| | column 0 | column 1 | column 2 | column 3 |
|---|---|---|---|---|
| row 0 | 0 | 1 | 2 | 3 |
| row 1 | 4 | 5 | 6 | 7 |

Each number is the position in the vector. A row is `columns` cells
long, so row 1 starts at position 4, and `map.at(1, 2)` is position
`1 * 4 + 2 = 6`.

```cpp
template <typename T>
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

template <typename T>
std::ostream& operator<<(std::ostream& out, const Grid<T>& grid) {
    for (int row = 0; row < grid.rows(); ++row) {
        for (int column = 0; column < grid.columns(); ++column) {
            out << grid.at(row, column) << " ";
        }
        out << "\n";
    }
    return out;
}

int main() {
    Grid<char> map(2, 4, '.');
    map.at(1, 2) = '#';
    std::cout << map;

    Grid<int> counts(2, 2, 0);
    counts.at(0, 1) += 5;
    std::cout << counts;
    return 0;
}
```

    . . . .
    . . # .
    0 5
    0 0

Why two versions of `at`? `operator<<` receives `const Grid<T>&`, and
on a `const` object only `const` functions may be called. That version
returns `const T&`, so nobody can change a cell through it. The other
version, for a grid that may be changed, returns `T&`, which makes
`map.at(1, 2) = '#'` and `counts.at(0, 1) += 5` work. The compiler
picks the version by looking at whether the grid is `const`.

`operator<<` is a template too, written outside the class. It works for
every `Grid<T>` whose `T` can be printed with `<<`. A `Grid<char>` and
a `Grid<int>` use it in the same way.

**Common mistakes.**

- Trusting `cells_.at` alone. On a grid of 4 columns, column 5 of row 0
  would silently be column 1 of row 1.
- `row * rows_ + column`. On a square grid, this is right by accident,
  so test with one that is not square, such as 2 by 4.
- Only one `at`, without `const`. Then `operator<<` with its
  `const Grid<T>&` does not compile, because it may not call a function
  that could change the grid.
