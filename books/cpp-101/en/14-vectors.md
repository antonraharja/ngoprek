# 14. Vectors

Ten scores in ten variables is not workable. A `std::vector` holds any
number of values of one type, in order, under one name.

With separate variables, the number of values is fixed when you write
the program. With a vector, it is decided while the program runs: the
user can type three scores or three hundred, and the same code handles
both. Every loop pattern from Chapter 11, counting, summing, finding the
largest, works on a vector without changes.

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

`std::vector<std::string>` is read as "a vector of strings". The part
in angle brackets is a type, so you can have a vector of `int`, of
`double`, of `bool`, of `std::string`, and, later, of your own types.
All elements of one vector have the same type. A vector cannot hold an
`int` and a `std::string` at the same time.

Positions start at 0, as in a string. A vector of three elements has
the positions 0, 1 and 2. `team[0]` is the first, and
`team[team.size() - 1]` is the last, which `team.back()` says more
clearly. `pop_back()`, `front()` and `back()` must not be used on an
empty vector: there is no last element to remove or read.

## Creating a vector

There are several ways to start a vector, and one of them is a trap:

```cpp
void print(const std::string& label, const std::vector<int>& numbers) {
    std::cout << label << " (" << numbers.size() << "):";
    for (int number : numbers) {
        std::cout << " " << number;
    }
    std::cout << "\n";
}

int main() {
    std::vector<int> empty;
    std::vector<int> listed = {4, 8, 15};
    std::vector<int> zeros(4);
    std::vector<int> sevens(3, 7);
    std::vector<int> braces{3, 7};

    print("empty", empty);
    print("listed", listed);
    print("zeros", zeros);
    print("sevens", sevens);
    print("braces", braces);
    return 0;
}
```

    empty (0):
    listed (3): 4 8 15
    zeros (4): 0 0 0 0
    sevens (3): 7 7 7
    braces (2): 3 7

| Code | Gives |
|---|---|
| `std::vector<int> v;` | empty |
| `std::vector<int> v = {4, 8, 15};` | those three values |
| `std::vector<int> v(4);` | four elements, each 0 |
| `std::vector<int> v(3, 7);` | three elements, each 7 |
| `std::vector<int> v{3, 7};` | two elements, 3 and 7 |

Round brackets give a count and, optionally, a value: `(3, 7)` is
"three sevens". Curly braces give a list of the elements: `{3, 7}` is
"a 3 and a 7". The two lines look almost the same, and the compiler
accepts both without a warning. When you mean a list, write `= {...}`,
which is clearer. When you mean a count, use round brackets.

A vector of `std::string` created with a count, `std::vector<std::string>
names(3);`, holds three empty strings. Each type has its own starting
value: 0 for numbers, `false` for `bool`, empty for strings.

## How a vector grows

The elements of a vector lie next to each other in memory, in one
block. That is what makes `v[i]` fast: the computer calculates where
element `i` is, without searching. But a block cannot simply get
longer, because the memory after it may already be in use.

So a vector reserves more room than it needs. `size()` is the number of
elements. `capacity()` is the number of elements that fit into the
block it has now. When `push_back` finds the block full, the vector
asks for a new, larger block, copies all elements into it, and gives
the old block back:

```cpp
std::vector<int> numbers;
std::size_t last_capacity = numbers.capacity();
std::cout << "size 0, capacity " << last_capacity << "\n";
for (int i = 1; i <= 20; ++i) {
    numbers.push_back(i);
    if (numbers.capacity() != last_capacity) {
        last_capacity = numbers.capacity();
        std::cout << "size " << numbers.size() << ", capacity " << last_capacity << "\n";
    }
}
```

    size 0, capacity 0
    size 1, capacity 1
    size 2, capacity 2
    size 3, capacity 4
    size 5, capacity 8
    size 9, capacity 16
    size 17, capacity 32

The numbers come from the library that comes with g++. It doubles the
capacity each time. Other libraries grow by other factors, but the idea
is the same. For 20 elements the capacity changed six times, and the
first change, from 0 to 1, had nothing to move: five moves in all. Most
`push_back` calls find room and only write one value.

You do not need to manage this. It explains two things, though. First,
`push_back` is fast on average even though it sometimes copies
everything. Second, after the vector moves, anything that pointed into
the old block points to memory that was given back. Chapter 21 explains
which references are affected, and Chapter 24 shows what happens when
one is used. For now: do not add to a vector while a loop is
going over it.

## Adding and removing in the middle

`push_back` and `pop_back` work at the end. `insert` and `erase` work at
any position, which you give as `v.begin()` plus a number:

```cpp
std::vector<std::string> queue = {"Keiko", "Arif", "Budi"};
queue.insert(queue.begin(), "Sari");
print(queue);
queue.insert(queue.begin() + 2, "Dewi");
print(queue);
queue.erase(queue.begin() + 1);
print(queue);
std::erase(queue, "Budi");
print(queue);
```

    Sari Keiko Arif Budi
    Sari Keiko Dewi Arif Budi
    Sari Dewi Arif Budi
    Sari Dewi Arif

`queue.begin()` is the position of the first element, and
`queue.begin() + 2` is the position two further. Chapter 16 explains
what `begin()` really is. `std::erase(queue, "Budi")` removes every
element equal to `"Budi"`, wherever it is. It is new in C++20.

Because the elements lie next to each other, inserting at the front
means moving every other element one place to the right. For a few
hundred elements, you will not notice. For millions, it is slow. If
your program mostly adds at the end and reads by position, a vector is
the right container. If it mostly adds and removes at the front, the
standard library has other containers for that, such as `std::deque`,
which this book does not cover.

## Looping

Use a range-based `for`, and decide between copy and reference just as
for parameters:

```cpp
std::vector<int> prices = {100, 250, 80};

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

The loop variable works exactly like a parameter in Chapter 13. In the
first loop, `price` is a new `int` in each round, with a copy of the
element. In the second, `price` is another name for the element itself.
For a vector of strings, `for (std::string s : names)` would copy each
string, which is the same waste as a string parameter without `&`.

When you need the position, count:

```cpp
for (std::size_t i = 0; i < names.size(); ++i) {
    std::cout << i + 1 << ". " << names[i] << "\n";
}
```

`std::size_t` is an **unsigned** type, so it is never negative. Going
below 0 wraps around to a huge number. Be careful with loops that count
down.

This loop tries to print the numbers backwards:

```cpp
std::vector<int> numbers = {1, 2, 3};
for (std::size_t i = numbers.size() - 1; i >= 0; --i) {
    std::cout << numbers[i] << " ";
}
```

    exercises/14/09-count-down.cpp: In function ‘int main()’:
    exercises/14/09-count-down.cpp:12:48: warning: comparison of unsigned expression in ‘>= 0’ is always true [-Wtype-limits]
       12 |     for (std::size_t i = numbers.size() - 1; i >= 0; --i) {
          |                                              ~~^~~~

`i >= 0` is always true for an unsigned number. After `i` = 0, `--i`
does not give -1. It gives the largest value a `std::size_t` can hold,
about 18 billion billion, and `numbers[i]` reads outside the vector.
What happens then depends on the compiler. g++ 15 checks `[]` in a
build without optimisation, as Chapter 24 explains, and stops the
program at once:

```bash
./count-down
```

Output:

    /usr/include/c++/15/bits/stl_vector.h:1263: ... Assertion '__n < this->size()' failed.
    Aborted (core dumped)

Not even `3 2 1` appears: as in Chapter 12, the output was still
waiting in a buffer when the program stopped. g++ 13 does not check. On
Ubuntu 24.04 with g++ 13, the same program printed `3 2 1`, then
`0 33 0 0 0` and a long run of other values from the memory next to the
vector, and then stopped with `Segmentation fault (core dumped)`. The
warning catches the mistake before either happens. One correct way is
to count from `size()` down to 1 and use `i - 1` as the position:

```cpp
for (std::size_t i = numbers.size(); i > 0; --i) {
    std::cout << numbers[i - 1] << " ";
}
```

Chapter 16 shows a shorter way, `std::views::reverse`.

## Vectors and functions

Pass them as `const std::vector<T>&` to read, where `T` stands for the
type of the elements: `const std::vector<int>&` for a vector of `int`s,
`const std::vector<std::string>&` for a vector of strings. Returning one
by value is fine and fast.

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

int main() {
    std::vector<double> temperatures;
    double value = 0;
    while (std::cin >> value) {
        temperatures.push_back(value);
    }
    std::cout << std::format("{} values, average {:.1f}\n",
                             temperatures.size(), average(temperatures));
    return 0;
}
```

Type the values, then press Ctrl + D on an empty line to end the input,
as in Chapter 10.

Input:

```text
30.5 32 29
```

Output:

    30.5 32 29
    3 values, average 30.5

Always think of the empty vector. Here it would divide by zero.

The loop in `main` reads until `std::cin >> value` fails. That happens
at the end of the input, but also at the first thing that is not a
number. Both stop the loop, and the values read so far are kept.

Input:

```text
30 31 x
```

Output:

    30 31 x
    2 values, average 30.5

With no values at all, `average` returns 0 instead of dividing by zero.
Press Ctrl + D at once, without typing a value.

Output:

    0 values, average 0.0

`static_cast<double>(values.size())` turns the count into a `double`
before dividing. `size()` returns a `std::size_t`, and mixing it with a
`double` gives a warning with `-Wconversion`.

The three ways to pass a vector behave like the three ways to pass a
string:

```cpp
void add_copy(std::vector<int> numbers) {
    numbers.push_back(99);
    std::cout << "inside add_copy: " << numbers.size() << " elements\n";
}

void add(std::vector<int>& numbers) {
    numbers.push_back(99);
}

int total(const std::vector<int>& numbers) {
    int sum = 0;
    for (int number : numbers) {
        sum += number;
    }
    return sum;
}

std::vector<int> squares(int count) {
    std::vector<int> result;
    for (int i = 1; i <= count; ++i) {
        result.push_back(i * i);
    }
    return result;
}

int main() {
    std::vector<int> numbers = {1, 2, 3};
    add_copy(numbers);
    std::cout << "after add_copy: " << numbers.size() << " elements\n";
    add(numbers);
    std::cout << "after add: " << numbers.size() << " elements, total " << total(numbers) << "\n";

    for (int square : squares(5)) {
        std::cout << square << " ";
    }
    std::cout << "\n";
    return 0;
}
```

    inside add_copy: 4 elements
    after add_copy: 3 elements
    after add: 4 elements, total 105
    1 4 9 16 25

`add_copy` gets a full copy of all elements. It adds 99 to the copy,
which has four elements while the function runs, and is destroyed at
the end. `add` gets a reference and changes the vector of `main`.
`total` only reads, so it takes a `const` reference.

`squares` builds a new vector and returns it. That looks expensive, but
it is not. The vector does not copy its elements on the way out. It
hands its block of memory over to the caller. Chapter 23 explains how.
Returning a vector is the normal way for a function to produce many
values.

## Outside the range

`exercises/14/05-out-of-range.cpp` reads position 3 of a vector with
three elements. The last position is 2.

    terminate called after throwing an instance of 'std::out_of_range'
      what():  vector::_M_range_check: __n (which is 3) >= this->size() (which is 3)
    Aborted (core dumped)

`at` always checks the position. `scores[3]` is undefined behaviour. It
might print a random number, or stop the program with an
`Assertion ... failed` message, as g++ 15 and later do in some cases.
Use `[]` in loops that cannot go wrong, and `at` when the position comes
from outside, such as from the user.

The message from `at` names the problem: `__n`, the position you asked
for, is 3, and it is not smaller than `this->size()`, which is 3. The
word `terminate` means the program was stopped. Chapter 27 shows how to
catch such an error and keep the program running.

Why does `[]` not always check? Checking costs a comparison for every
access. In a loop from 0 to `size()`, the position is correct by
construction, and the check would be wasted. C++ lets you choose:
`[]` when you know, `at` when you do not.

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

Read `board[1][2]` from left to right: `board[1]` is the second row, a
`std::vector<char>`, and `[2]` takes its third element. The outer loop
in the example goes over the rows, and `const auto& row` avoids copying
each row. The inner loop goes over the cells of one row.

`std::array<T, N>` from `<array>` has a fixed size that is part of the
type. Use it when the number never changes: three medals, eight
columns, twelve months. Otherwise, use a vector.

```cpp
std::array<int, 12> days = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
int total = 0;
for (int count : days) {
    total += count;
}
std::cout << days.size() << " months, " << total << " days\n";

std::array<int, 5> scores{};
scores[0] = 70;
for (int score : scores) {
    std::cout << score << " ";
}
std::cout << "\n";
```

    12 months, 365 days
    70 0 0 0 0

The `12` in `std::array<int, 12>` is part of the type. An array of 12
`int`s and an array of 13 `int`s are different types. It has no
`push_back`, because its size cannot change. `std::array<int, 5>
scores{};` with empty braces sets all five to 0. Without the braces, the
elements of an array of `int` have no defined starting value, just like
an `int` variable without one.

| | `std::vector` | `std::array` |
|---|---|---|
| Size | changes while running | fixed when compiling |
| Add and remove | `push_back`, `insert`, `erase` | not possible |
| Starting values | always set | set with `{}` |
| Use it for | most lists | a fixed number of things |

::: note
Older code has C arrays such as `int scores[10];`. They do not know
their own size, cannot grow, and cannot be returned from a function.
`std::array` and `std::vector` do the same job without those problems.
:::

::: try-this
In `exercises/14/04-grid.cpp`, change the board to 4 rows of 6 columns
and put an `X` in the last corner.
:::

::: try-this
In `exercises/14/07-capacity.cpp`, add `numbers.reserve(20);` right
after the vector is created. `reserve` asks for room in advance. How
many times does the capacity change now?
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
