# 14. Vectors

Ten scores in ten variables is not workable. A `std::vector` holds any
number of values of one type, in order, under one name.

## The basics

```cpp
std::vector<std::string> team = {"Keiko", "Arif"};
team.push_back("Budi");

std::cout << "size: " << team.size() << "\n";
std::cout << "first: " << team[0] << ", last: " << team.back() << "\n";

team[1] = "Sari";
for (const std::string& name : team) {
    std::cout << name << " ";
}
std::cout << "\n";

team.pop_back();
std::cout << "size: " << team.size() << "\n";
```

    size: 3
    first: Keiko, last: Budi
    Keiko Sari Budi
    size: 2

The type of the elements goes between `<` and `>`. The rest looks like a
string:

| Code | Meaning |
|---|---|
| `v.push_back(x)` | add at the end |
| `v.pop_back()` | remove the last |
| `v.size()`, `v.empty()` | how many, is it empty |
| `v[i]` | element at position `i`, from 0 |
| `v.front()`, `v.back()` | the first, the last |
| `v.clear()` | remove everything |

The vector takes care of its own memory. It grows when you add, and
everything is released when it goes out of scope.

## Looping

Use a range-based `for`, and decide between copy and reference just as
for parameters:

```cpp
for (int price : prices) {
    price *= 2;
}
print(prices);

for (int& price : prices) {
    price *= 2;
}
print(prices);
```

    100 250 80
    200 500 160

The first loop doubles copies, so nothing changes. The second has an `&`
and changes the elements.

- `for (int n : numbers)` to read small values
- `for (const std::string& s : names)` to read larger ones
- `for (int& n : numbers)` to change them

When you need the position, count:

```cpp
for (std::size_t i = 0; i < names.size(); ++i) {
    std::cout << i + 1 << ". " << names[i] << "\n";
}
```

`std::size_t` is an **unsigned** type, so it is never negative. Going
below 0 wraps around to a huge number. Be careful with loops that count
down.

## Vectors and functions

Pass them as `const std::vector<T>&` to read. Returning one by value is
fine and fast.

```cpp
double average(const std::vector<double>& values) {
    if (values.empty()) {
        return 0;
    }
    double sum = 0;
    for (double value : values) {
        sum += value;
    }
    return sum / static_cast<double>(values.size());
}
```

    30.5 32 29
    3 values, average 30.5

Always think of the empty vector. Here it would divide by zero.

## Outside the range

`exercises/14/05-out-of-range.cpp` reads position 3 of a vector with
three elements. The last position is 2.

    terminate called after throwing an instance of 'std::out_of_range'
      what():  vector::_M_range_check: __n (which is 3) >= this->size() (which is 3)

`at` always checks the position. `scores[3]` is undefined behaviour. It
might print a random number, or stop the program with an
`Assertion ... failed` message, as g++ 15 and later do in some cases.
Use `[]` in loops that cannot go wrong, and `at` when the position comes
from outside, such as from the user.

## Vectors of vectors, and arrays

```cpp
std::vector<std::vector<char>> board(3, std::vector<char>(3, '.'));
board[0][2] = 'X';
board[1][1] = 'O';
for (const auto& row : board) {
    for (char cell : row) {
        std::cout << cell << " ";
    }
    std::cout << "\n";
}

const std::array<std::string, 3> medals = {"gold", "silver", "bronze"};
for (std::size_t i = 0; i < medals.size(); ++i) {
    std::cout << i + 1 << ". " << medals[i] << "\n";
}
```

    . . X
    . O .
    . . .
    1. gold
    2. silver
    3. bronze

`std::vector<char>(3, '.')` creates three dots. The outer vector holds
three of those rows. `board[row][column]` reaches one cell.

`std::array<T, N>` from `<array>` has a fixed size that is part of the
type. Use it when the number never changes: three medals, eight
columns, twelve months. Otherwise, use a vector.

::: note
Older code has C arrays such as `int scores[10];`. They do not know
their own size, cannot grow, and cannot be returned from a function.
`std::array` and `std::vector` do the same job without those problems.
:::

::: try-this
In `exercises/14/04-grid.cpp`, change the board to 4 rows of 6 columns
and put an `X` in the last corner.
:::

## Homework

::: homework
### Problem 1 — Highest and lowest

Open `exercises/14/homework/01-highest.cpp`. Print the highest and the
lowest score, with one loop.

### Problem 2 — Words in reverse

Open `exercises/14/homework/02-reverse-words.cpp`. Read words until the
input ends and print them in reverse order.

### Problem 3 — No duplicates

Open `exercises/14/homework/03-no-duplicates.cpp`. Write
`without_duplicates`, which returns a new vector with each value once,
in the order of first appearance. A helper function `contains` makes it
easier.

### Challenge — Neighbours

Open `exercises/14/homework/04-life.cpp`. The field has mines, marked
`*`. Replace each dot with the number of mines in the eight squares
around it, as in Minesweeper:

    *11*
    2221
    1*10
:::

Stuck or finished? Open the
[homework solutions page](14-vectors-solutions.html).
