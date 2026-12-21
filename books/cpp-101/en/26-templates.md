# 26. Templates

`std::vector<int>` and `std::vector<std::string>` are different types
made from one piece of code. That code is a **template**. You can write
your own.

## Function templates

```cpp
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o template exercises/26/01-template.cpp
// Run:     ./template

#include <iostream>
#include <string>
#include <vector>

template <typename T>
bool contains(const std::vector<T>& values, const T& wanted) {
    for (const T& value : values) {
        if (value == wanted) {
            return true;
        }
    }
    return false;
}
```

```cpp
std::vector<int> numbers = {3, 1, 4};
std::vector<std::string> names = {"Keiko", "Arif"};

std::cout << std::boolalpha;
std::cout << contains(numbers, 4) << "\n";
std::cout << contains(names, std::string("Budi")) << "\n";
```

    true
    false

`template <typename T>` means: `T` stands for some type. When you call
`contains(numbers, 4)`, the compiler sees that `T` must be `int` and
writes that version for you. For strings it writes another.

You rarely have to name the type. If you want to, put it in angle
brackets: `contains<int>(numbers, 4)`.

Templates are worked out while compiling. They cost nothing while the
program runs.

## Concepts

A template works for every type that supports what its body does.
`contains` needs `==`. What if a type does not fit? Before C++20, the
error message came from deep inside the template and was hard to read.

A **concept** states what a type must be able to do:

```cpp
template <typename T>
concept Number = std::integral<T> || std::floating_point<T>;

template <Number T>
T sum(const std::vector<T>& values) {
    T total = 0;
    for (T value : values) {
        total += value;
    }
    return total;
}
```

    6
    3.75

`Number` is true for all whole and floating point types.
`template <Number T>` accepts only those. Calling `sum` with strings
gives:

    exercises/26/03-concept-error.cpp: In function ‘int main()’:
    exercises/26/03-concept-error.cpp:25:8: error: no matching function for call to ‘sum(std::vector<std::__cxx11::basic_string<char> >&)’
       25 |     sum(names);
          |     ~~~^~~~~~~

More lines follow, and one of them says that the constraint `Number` was
not satisfied.

Many concepts are ready to use: `std::integral` and
`std::floating_point` from `<concepts>`, `std::ranges::range` for
anything you can loop over.

There is a short form with `auto`:

```cpp
void print_all(const std::ranges::range auto& values);
```

This is a template too. The lambdas with `auto` parameters that you
wrote in Chapter 16 work the same way.

## Class templates

```cpp
// Chapter 26 example: a class template.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o stack exercises/26/04-stack.cpp
// Run:     ./stack

#include <iostream>
#include <string>
#include <utility>
#include <vector>

template <typename T>
class Stack {
public:
    void push(T value) { values_.push_back(std::move(value)); }

    // The stack must not be empty.
    T pop() {
        T top = std::move(values_.back());
        values_.pop_back();
        return top;
    }

    bool empty() const { return values_.empty(); }

private:
    std::vector<T> values_;
};
```

```cpp
Stack<std::string> plates;
plates.push("red");
plates.push("blue");
while (!plates.empty()) {
    std::cout << plates.pop() << "\n";
}

Stack<int> numbers;
numbers.push(5);
std::cout << numbers.pop() + 1 << "\n";
```

    blue
    red
    6

For a class you normally write the type: `Stack<int>`.

## Two things to know

- **Templates go in headers.** The compiler needs the whole body to
  write a version for a new type. A template in a `.cpp` file can only
  be used in that file.
- **Start without one.** Write the function for the type you need. Turn
  it into a template when a second type appears.

::: try-this
Call `contains(names, "Budi")`, without `std::string`, in
`exercises/26/01-template.cpp`. Read the message: the compiler finds two
different answers for `T`.
:::

## Homework

::: homework
### Problem 1 — Largest

Open `exercises/26/homework/01-largest.cpp`. Turn `largest` into a
template, and try it with `int`, `double` and `std::string`.

### Problem 2 — Print all

Open `exercises/26/homework/02-print-all.cpp`. Write `print_all`, which
prints any range in the form `[1, 2, 3]`. Use the short form with
`std::ranges::range auto`.

### Problem 3 — Queue

Open `exercises/26/homework/03-queue.cpp`. Write a class template
`Queue` with `push`, `pop`, `size` and `empty`. The first one in is the
first one out. `std::deque` from `<deque>` is like a vector that can
also remove at the front, with `front()` and `pop_front()`.

### Challenge — Grid

Open `exercises/26/homework/04-grid.cpp`. Write a class template
`Grid<T>` with a number of rows and columns and `at(row, column)`, for
reading and for changing. Store the cells in one vector. Define `<<` as
well.
:::

Stuck or finished? Open the
[homework solutions page](26-templates-solutions.html).
