# 27. Handling errors

Files are missing, people type nonsense, and numbers are too large. A
function that cannot do its work needs a way to say so. C++ has several.

## No result: std::optional

When "there is no answer" is a normal outcome, return a
`std::optional<T>`. It holds either a value or nothing:

```cpp
std::optional<int> parse_int(std::string_view text) {
    int value = 0;
    const char* end = text.data() + text.size();
    auto [stopped, error] = std::from_chars(text.data(), end, value);
    if (error != std::errc{} || stopped != end) {
        return std::nullopt;
    }
    return value;
}
```

```cpp
    if (std::optional<int> number = parse_int(text)) {
        std::cout << "[" << text << "] is " << *number << "\n";
    } else {
        std::cout << "[" << text << "] is not an int\n";
    }
}
std::cout << parse_int("oops").value_or(0) << "\n";
```

    [42] is 42
    [-7] is -7
    [12abc] is not an int
    [] is not an int
    [99999999999] is not an int
    0

- `std::nullopt` means nothing.
- An optional in a condition is true when it has a value.
- `*number` is the value. Using it on an empty optional is undefined
  behaviour, so check first.
- `value_or(0)` gives the value, or 0 if there is none.

The return type itself warns the caller. An `int` that is sometimes -1
does not.

`parse_int` is worth keeping. `std::from_chars` from `<charconv>` reads
a number and reports where it stopped. If that is not the end of the
text, something else was in there. `std::stoi("12abc")`, on the other
hand, returns 12 without a complaint.

## Cannot go on: exceptions

Sometimes a function has no sensible way to continue. A constructor, for
example, cannot return anything. Then it can **throw** an exception:

```cpp
class Fraction {
public:
    Fraction(int top, int bottom) : top_(top), bottom_(bottom) {
        if (bottom == 0) {
            throw std::invalid_argument("the bottom of a fraction cannot be 0");
        }
    }
    double value() const { return static_cast<double>(top_) / bottom_; }

private:
    int top_;
    int bottom_;
};
```

Someone further up **catches** it:

```cpp
double half_of(int top, int bottom) {
    Fraction fraction(top, bottom);
    std::cout << "(created)\n";
    return fraction.value() / 2;
}

int main() {
    try {
        std::cout << half_of(3, 4) << "\n";
        std::cout << half_of(1, 0) << "\n";
        std::cout << "never printed\n";
    } catch (const std::invalid_argument& error) {
        std::cout << "error: " << error.what() << "\n";
    }
    std::cout << "the program goes on\n";
```

    (created)
    0.375
    error: the bottom of a fraction cannot be 0
    the program goes on

A `throw` leaves the function at once, and then the function that called
it, and so on, until it finds a matching `catch`. All objects on the way
are destroyed properly, so RAII cleans up. That is why `(created)`
appears only once.

Without any `catch`, the program ends. You saw that in Chapter 14, with
`at`.

- The usual types are in `<stdexcept>`: `std::invalid_argument`,
  `std::out_of_range` and `std::runtime_error`.
- Catch by `const` reference.
- All of them are a `std::exception`. `catch (const std::exception&
  error)` catches every kind, and belongs at the top, in `main`.

## Which one?

| Situation | Use |
|---|---|
| may well have no result: a search, parsing input | `std::optional` |
| yes or no is enough | `bool` |
| it cannot do its job: a missing file, an impossible value | an exception |
| a mistake in your own program | `assert` |

Do not use exceptions for things that happen all the time. And never
write a `catch` that does nothing. It hides the problem and makes it
harder to find.

::: note
C++23 adds `std::expected`, an optional that can also say *why* there is
no value.
:::

## Messages that help

A good error message says what failed, with what, and if possible what
to do: `cannot open scores.txt` is better than `error 3`. Write errors
to `std::cerr` in place of `std::cout`. Chapter 28 shows why.

::: try-this
Replace `const std::invalid_argument&` with `const std::out_of_range&`
in `exercises/27/02-exceptions.cpp`. What happens now, and why?
:::

## Homework

::: homework
### Problem 1 — Safe division

Open `exercises/27/homework/01-safe-divide.cpp`. Let `divide` return an
optional that is empty when the divisor is 0.

### Problem 2 — Age

Open `exercises/27/homework/02-age.cpp`. `std::stoi` throws
`std::invalid_argument` for text that is not a number and
`std::out_of_range` for one that is too large. Catch both, with a
message for each.

### Problem 3 — Valid dates only

Open `exercises/27/homework/03-date.cpp`. Turn the struct into a class
whose constructor refuses dates that do not exist, such as 31 February.
Do not forget leap years.

### Challenge — Calculator for whole lines

Open `exercises/27/homework/04-calculator.cpp`. Calculate lines such as
`3 + 4 * 2` from left to right, so without giving `*` priority. A
`std::istringstream` from `<sstream>` lets you read from a string with
`>>`, as if it were `std::cin`. Mistakes give a message, and the program
goes on:

    > 3 + 4 * 2
    14
    > 8 / 0
    error: division by zero
    > 5 +
    error: a number is missing
    > 2 ? 3
    error: unknown operation ?
    >
:::

Stuck or finished? Open the
[homework solutions page](27-handling-errors-solutions.html).
