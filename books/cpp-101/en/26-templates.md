# 26. Templates

`std::vector<int>` and `std::vector<std::string>` are different types
made from one piece of code. That code is a **template**. You can write
your own.

The problem templates solve: you write a function that searches a
vector of `int`, and next week you need the same function for a vector
of strings. Copying it and replacing `int` with `std::string` works,
but then a bug fixed in one copy stays in the other. A template is the
function written once, with the type left open.

The chapter has four ideas you need for the rest of the book: a
function template with `template <typename T>`, a concept that says
which types a template accepts, the short form with `auto` in a
parameter list, and a class template such as `Stack<T>`. Two parts
only add detail: the section "A concept of your own" and the section
"Letting the compiler find T for a class". Both are marked; skip them
on a first reading if the chapter feels like a lot. The homework does
not need them.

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

You can picture it like this. The template is a form with a blank. For
each type that appears in a call, the compiler fills in the blank and
compiles the result as if you had typed it:

| Call | `T` | The function the compiler writes |
|---|---|---|
| `contains(numbers, 4)` | `int` | `bool contains(const std::vector<int>&, const int&)` |
| `contains(names, std::string("Budi"))` | `std::string` | `bool contains(const std::vector<std::string>&, const std::string&)` |

Writing a version for a type is called **instantiating** the template.
A template that is never called is never instantiated, and the compiler
only checks its general shape.

### How the compiler finds T

The compiler looks at the arguments and asks: which `T` makes the
parameter types match? This is called **deduction**.
`exercises/26/05-deduction.cpp` uses a template with two parameters of
the same type:

```cpp
#include <iostream>
#include <string>

template <typename T>
T larger(const T& a, const T& b) {
    return a > b ? a : b;
}

int main() {
    std::cout << larger(3, 8) << "\n";                  // T is int
    std::cout << larger(2.5, 1.5) << "\n";              // T is double
    std::cout << larger(std::string("pear"), std::string("apple")) << "\n";
    std::cout << larger<double>(3, 2.5) << "\n";        // T named: double
    return 0;
}
```

    8
    2.5
    pear
    3

You rarely have to name the type. If you want to, put it in angle
brackets: `contains<int>(numbers, 4)`. The last line of `main` does
that. With `larger<double>`, `T` is fixed before the arguments are
looked at, and the `int` 3 is converted to a `double` like in any
normal call.

Without `<double>`, the call `larger(3, 2.5)` has no answer. The first
argument says `T` is `int`, the second says `double`, and the compiler
does not pick one for you. `exercises/26/06-deduction-error.cpp`:

    exercises/26/06-deduction-error.cpp: In function ‘int main()’:
    exercises/26/06-deduction-error.cpp:15:24: error: no matching function for call to ‘larger(int, double)’
       15 |     std::cout << larger(3, 2.5) << "\n";
          |                  ~~~~~~^~~~~~~~
    exercises/26/06-deduction-error.cpp:15:24: note: there is 1 candidate
    exercises/26/06-deduction-error.cpp:10:3: note: candidate 1: ‘template<class T> T larger(const T&, const T&)’
       10 | T larger(const T& a, const T& b) {
          |   ^~~~~~
    exercises/26/06-deduction-error.cpp:10:3: note: template argument deduction/substitution failed:
    exercises/26/06-deduction-error.cpp:15:24: note:   deduced conflicting types for parameter ‘const T’ (‘int’ and ‘double’)
       15 |     std::cout << larger(3, 2.5) << "\n";
          |                  ~~~~~~^~~~~~~~

Read it from the top. "No matching function" names the call. The
candidate is your template. The last note gives the reason: conflicting
types, `int` and `double`. The fix is to make the arguments agree,
`larger(3.0, 2.5)`, or to name `T`. Older versions of g++, such as 13,
lay out the notes a little differently, but the reason in the last note
is the same.

Templates are worked out while compiling. They cost nothing while the
program runs: the version for `int` is exactly as fast as a function you
had written for `int` yourself. The price is paid while compiling. Each
type means one more function to compile, and the program file grows a
little.

## Concepts

A template works for every type that supports what its body does.
`contains` needs `==`. What if a type does not fit? Before C++20, the
error message came from deep inside the template and was hard to read.

`exercises/26/07-no-equals-error.cpp` calls `contains` with a struct
`Point`, which has no `==`:

    exercises/26/07-no-equals-error.cpp: In instantiation of ‘bool contains(const std::vector<T>&, const T&) [with T = Point]’:
    exercises/26/07-no-equals-error.cpp:26:20:   required from here
       26 |     return contains(points, Point{3, 4}) ? 0 : 1;
          |            ~~~~~~~~^~~~~~~~~~~~~~~~~~~~~
    exercises/26/07-no-equals-error.cpp:17:19: error: no match for ‘operator==’ (operand types are ‘const Point’ and ‘const Point’)
       17 |         if (value == wanted) {
          |             ~~~~~~^~~~~~~~~

The message starts with "In instantiation of": the compiler was filling
in `T = Point`. "Required from here" is the line in `main` that caused
it. Only then comes the error itself, inside the template, at `==`.
Here that is readable because the template is short. Inside a large
library template, the line with the error can be hundreds of lines
away from your own code, and the message can be a screen long.

Worse is a type that fits by accident. `exercises/26/11-no-concept.cpp`
calls `sum` without any check on `T`, with strings:

```cpp
template <typename T>
T sum(const std::vector<T>& values) {
    T total = 0;
    for (const T& value : values) {
        total += value;
    }
    return total;
}

int main() {
    std::vector<std::string> names = {"Keiko", "Arif"};
    std::cout << sum(names) << "\n";
```

    terminate called after throwing an instance of 'std::logic_error'
      what():  basic_string: construction from null is not valid
    Aborted (core dumped)

It compiles without a warning. `T total = 0;` becomes
`std::string total = 0;`, and C++20 allows that line, because `0` can
also mean "a pointer to nothing", and a string can be made from a
pointer to characters. While running, the string notices that there are
no characters and stops the program. Chapter 27 explains the message.

A **concept** states what a type must be able to do:

```cpp
template <typename T>
concept Number = std::integral<T> || std::floating_point<T>;

template <Number T>
T sum(const std::vector<T>& values) {
    T total = 0;
    for (const T& value : values) {
        total += value;
    }
    return total;
}

int main() {
    std::cout << sum(std::vector<int>{1, 2, 3}) << "\n";
    std::cout << sum(std::vector<double>{1.5, 2.25}) << "\n";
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
not satisfied. The error is now at the call in `main`, the place where
the mistake is, and not somewhere inside `sum`. And strings no longer
get through by accident.

A concept is a test on a type, answered while compiling. You can read
`concept Number = std::integral<T> || std::floating_point<T>;` as: "a
type is a `Number` if it is a whole number type or a floating point
type". `||` and `&&` combine concepts like conditions.

### Ready-made concepts

Many concepts are ready to use:

| Concept | Header | True for types that |
|---|---|---|
| `std::integral` | `<concepts>` | are whole numbers: `int`, `long long`, `char`, `bool` |
| `std::floating_point` | `<concepts>` | are `float`, `double` or `long double` |
| `std::equality_comparable` | `<concepts>` | can be compared with `==` and `!=` |
| `std::totally_ordered` | `<concepts>` | can also be compared with `<`, `>`, `<=` and `>=` |
| `std::ranges::range` | `<ranges>` | you can loop over: vectors, strings, sets, maps |

`contains` needs exactly what `std::equality_comparable` describes.
`exercises/26/08-standard-concepts.cpp` uses it, and gives `Point` a
`==`:

```cpp
struct Point {
    int x = 0;
    int y = 0;
    bool operator==(const Point&) const = default;
};

template <std::equality_comparable T>
bool contains(const std::vector<T>& values, const T& wanted) {
    for (const T& value : values) {
        if (value == wanted) {
            return true;
        }
    }
    return false;
}

int main() {
    std::vector<Point> points = {{1, 2}, {3, 4}};
    std::cout << std::boolalpha;
    std::cout << contains(points, Point{3, 4}) << "\n";
    std::cout << contains(points, Point{4, 3}) << "\n";
```

    true
    false

`bool operator==(const Point&) const = default;` asks the compiler to
write `==` for you, comparing the members one by one, as in Chapter 19.
Remove that line, and the error is at the call again, with a note that
`Point` does not satisfy `equality_comparable`.

### The short form with auto

A concept can stand in front of `auto` in a parameter list:

```cpp
void print_all(const std::ranges::range auto& values);
```

This is a template too, without the `template` line. Each `auto` in a
parameter list is a new type parameter, and the concept in front of it
is the requirement: `print_all` accepts anything you can loop over.
Without a concept, `const auto&` accepts every type. A lambda can have
`auto` parameters in the same way, such as `[](const auto& a, const
auto& b)` in the Chapter 16 solutions: such a lambda is a template, and
the compiler writes one version for each type it is called with.

### A concept of your own

*Detail; you can skip this section on a first reading.*

A concept can also list what you want to write with a type. That is a
**requires expression**. `exercises/26/09-requires.cpp` accepts
anything with an `area()` that gives a number. `print_area` uses the
short form from the previous section, with `HasArea` in front of
`auto`:

```cpp
template <typename T>
concept HasArea = requires(const T& shape) {
    { shape.area() } -> std::convertible_to<double>;
};

struct Circle {
    double radius = 0;
    double area() const { return std::numbers::pi * radius * radius; }
};

struct Square {
    double side = 0;
    double area() const { return side * side; }
};

void print_area(const HasArea auto& shape) {
    std::cout << "area: " << shape.area() << "\n";
}

int main() {
    print_area(Circle{1});
    print_area(Square{3});
```

    area: 3.14159
    area: 9

Read the concept as: "take a `const T` called `shape`. It must be
possible to write `shape.area()`, and the result must convert to a
`double`." The body of a requires expression is never run. The compiler
only checks whether it would compile.

The line `{ shape.area() } -> std::convertible_to<double>;` has two
parts. The braces hold an expression that must compile. After the `->`
comes a concept that the type of its result must satisfy.
`std::convertible_to<double>`, from `<concepts>`, is true for every type
that converts to a `double`: `double` itself, `int`, `float`. A line
with only `shape.area();` and no braces would check that the call
compiles, whatever it returns.

### Templates or virtual functions?

A template such as `sum` or `print_all` looks like `print` in Chapter
25: one function for many types. The types need no common base class.
Both tools give "one piece of code, many types", but they decide at
different times:

| | Template with a concept | Virtual function |
|---|---|---|
| Which version runs is decided | while compiling | while running |
| The types need | the right functions, no common base | a common base class |
| Mixed types in one vector | no: a vector holds one type | yes, through `unique_ptr<Base>` |
| Cost | none while running, more to compile | a hidden pointer and a lookup per call |
| Errors | at compile time, at the call | at compile time, in the class |

Use a template when the type is known where you call the function, as
with `contains` or `sum`. Use virtual functions when one list must
hold different types at the same time, as with the shapes in Chapter
25.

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

For a class you normally write the type: `Stack<int>`. `Stack` alone is
not a type, only the name of the template. `Stack<int>` and
`Stack<std::string>` are two unrelated classes. You cannot assign one to
the other, and a function that takes a `Stack<int>&` does not accept a
`Stack<std::string>`.

Inside the class, `T` is used like any type: for the vector, for the
parameter of `push`, for the result of `pop`. Some details:

- `push` takes `T value` by value and moves it into the vector. For a
  string variable that is one copy at the call and then a cheap move,
  the pattern that Chapter 23 uses for constructors.
- `pop` takes the last element out with `std::move` before removing it.
  On an empty stack, `values_.back()` is undefined behaviour. The
  comment above `pop` makes that the caller's job. Chapter 27 shows
  ways for a function to refuse work it cannot do.
- The member functions are written inside the class. That keeps the
  template in one place, which matters, as the next section shows.

### Letting the compiler find T for a class

*Detail; you can skip this section on a first reading.*

When the constructor has an argument of type `T`, the compiler can find
`T` itself, as for functions. This is called **class template argument
deduction**. `exercises/26/10-class-deduction.cpp` has a small `Box`:

```cpp
int main() {
    std::vector numbers{3, 1, 4};        // std::vector<int>
    Box number(42);                      // Box<int>
    Box name(std::string("Keiko"));      // Box<std::string>
    Box text("Arif");                    // Box<const char*>, not a string

    std::cout << numbers.size() << " " << number.get() << " " << name.get().size() << "\n";
    std::cout << text.get() << "\n";
```

    3 42 5
    Arif

The last `Box` is the trap. `"Arif"` is not a `std::string` but an
array of characters, which turns into a `const char*`. That `Box` has a
pointer inside, with no `size()` and none of the other string
functions. Printing it still works, because `<<` knows how to print a
`const char*`, so the mistake can stay hidden for a while. `Stack` has
no constructor that takes a value, so there is nothing to deduce from,
and you must write `Stack<std::string>`.

::: note
Template parameters can also be numbers. `std::array<int, 3>` from
Chapter 14 is a class template with a type and a size. The size is part
of the type: a `std::array<int, 3>` and a `std::array<int, 4>` are
different types, and the size must be known while compiling.
:::

## Two things to know

- **Templates go in headers.** The compiler needs the whole body to
  write a version for a new type. A template in a `.cpp` file can only
  be used in that file.
- **Start without one.** Write the function for the type you need. Turn
  it into a template when a second type appears.

The first rule surprises everyone once. `exercises/26/template-in-cpp/`
splits a template the way Chapter 20 splits a normal function: the
declaration in `largest.h`, the body in `largest.cpp`.

```bash
cd exercises/26/template-in-cpp
g++ -std=c++20 -Wall -Wextra -pedantic -o largest main.cpp largest.cpp
```

Output:

    /usr/bin/x86_64-linux-gnu-ld.bfd: /tmp/ccXXXXXX.o: in function `main':
    main.cpp:(.text+0x4d): undefined reference to `int largest<int>(std::vector<int, std::allocator<int> > const&)'
    collect2: error: ld returned 1 exit status

```bash
cd ../../..
```

Both files compile. The linker fails. Follow what happens:

1. `main.cpp` sees only the declaration. It needs `largest<int>`, so it
   leaves a note for the linker: "somebody must provide
   `largest<int>`".
2. `largest.cpp` has the body, but nobody in that file calls `largest`
   with any type. A template that is not instantiated produces no
   code, so `largest.cpp` provides nothing.
3. The linker finds the note but no function, and reports an
   `undefined reference`.

The fix is to move the body into `largest.h` and delete `largest.cpp`.
That is why the solutions of this chapter, and the class templates of
the standard library, are entirely in headers.

::: try-this
Call `contains(names, "Budi")`, without `std::string`, in
`exercises/26/01-template.cpp`. Read the message: the compiler finds two
different answers for `T`.
:::

::: try-this
In `exercises/26/08-standard-concepts.cpp`, change
`std::equality_comparable` to `std::totally_ordered`. `Point` has `==`
but no `<`. Read the message and find the line that names the concept.
:::

::: try-this
Fix `exercises/26/template-in-cpp/` by moving the body of `largest` into
the header. Then compile `main.cpp` alone.
:::

## Homework

::: homework
### Problem 1 — Largest

Open `exercises/26/homework/01-largest.cpp`. Turn `largest` into a
template, and try it with `int`, `double` and `std::string`. Once
`largest` is a template, the call `largest({4, 9, 2})` in `main` stops
compiling: the compiler cannot find `T` from bare braces. Write
`largest(std::vector<int>{4, 9, 2})` instead.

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
