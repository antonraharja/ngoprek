# 27. Handling errors

Files are missing, people type nonsense, and numbers are too large. A
function that cannot do its work needs a way to say so. C++ has several.

The oldest way is a special value. A function that reads a number
returns -1 when the text is not a number. That works until -1 is also a
valid answer. `exercises/27/03-magic-value.cpp`:

```cpp
int main() {
    std::cout << parse_or_minus_one("25") << "\n";
    std::cout << parse_or_minus_one("abc") << "\n";
    std::cout << parse_or_minus_one("-1") << "\n";
    return 0;
}
```

    25
    -1
    -1

The second and the third line are the same, but one is a mistake and
the other a correct answer. The caller cannot tell them apart. And
nothing in the type `int` reminds the caller to check at all. This
chapter shows the two tools that fix both problems: `std::optional`,
for "there may be no result", and exceptions, for "this cannot go on".

The chapter has three ideas you need for the rest of the book:
`std::optional`, with the function `parse_int` that Chapter 28 and the
final project use again; `throw` with `try` and `catch`; and a
`catch` for `std::exception` in `main`. Two parts only add detail: the
sections "The order of catch blocks" and "Your own exception type".
Both are marked; skip them on a first reading if the chapter feels like
a lot. The homework does not need them.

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

The body of `parse_int` uses `std::from_chars`, which brings several
new pieces at once. The section "Reading a number safely" below goes
through it line by line. For now, read it as: "turn the whole text into
an `int`, or return nothing". `main` in `exercises/27/01-optional.cpp`
tries it on five texts:

```cpp
int main() {
    for (const std::string text : {"42", "-7", "12abc", "", "99999999999"}) {
        if (std::optional<int> number = parse_int(text)) {
            std::cout << "[" << text << "] is " << *number << "\n";
        } else {
            std::cout << "[" << text << "] is not an int\n";
        }
    }
    std::cout << parse_int("oops").value_or(0) << "\n";
    return 0;
}
```

    [42] is 42
    [-7] is -7
    [12abc] is not an int
    [] is not an int
    [99999999999] is not an int
    0

- `std::nullopt` means nothing.
- An optional in a condition is true when it has a value.
- The `if` declares `number` in its condition, the same form as `player`
  in Chapter 21, so `number` exists only inside the `if` and its `else`.
- `*number` is the value. Using it on an empty optional is undefined
  behaviour, so check first.
- `value_or(0)` gives the value, or 0 if there is none.

The return type itself warns the caller. An `int` that is sometimes -1
does not. A caller who writes `int n = parse_int(text);` gets a compiler
error, because an optional does not turn into an `int` by itself. The
caller has to decide what to do when there is no value.

`return value;` at the end of `parse_int` returns an `int` from a
function that returns `std::optional<int>`. That is allowed: the
`int` is wrapped in an optional that holds it. `return std::nullopt;`
returns the empty one.

### Ways to look inside

An optional can hold any type, also a struct. `exercises/27/04-find.cpp`
searches for a student by name:

```cpp
std::optional<Student> find(const std::vector<Student>& students, const std::string& name) {
    for (const Student& student : students) {
        if (student.name == name) {
            return student;
        }
    }
    return std::nullopt;
}

int main() {
    const std::vector<Student> students = {{"Keiko", 88}, {"Arif", 79}};

    std::optional<Student> found = find(students, "Arif");
    if (found.has_value()) {
        std::cout << found->name << " has " << found->score << "\n";
    }

    std::optional<Student> missing = find(students, "Budi");
    std::cout << std::boolalpha << missing.has_value() << "\n";
    std::cout << find(students, "Budi").value_or(Student{"nobody", 0}).name << "\n";
```

    Arif has 79
    false
    nobody

`found->name` works like `->` on a pointer: it reaches a member of the
value inside. `has_value()` says the same as the optional in a
condition, but in words. Use whichever reads better.

There is one more way: `value()`. Unlike `*`, it checks. On an empty
optional, it throws the exception `std::bad_optional_access`, which the
next section explains. `exercises/27/11-optional-value.cpp` catches it.
For now, read `try { ... } catch (...) { ... }` as: "run the first
block, and if it throws this kind of exception, run the second":

```cpp
std::optional<int> nothing;
try {
    std::cout << nothing.value() << "\n";
} catch (const std::bad_optional_access& error) {
    std::cout << "error: " << error.what() << "\n";
}
std::cout << nothing.value_or(-1) << "\n";
```

    error: bad optional access
    -1

| Written as | On an optional with a value | On an empty optional |
|---|---|---|
| `if (number)`, `number.has_value()` | `true` | `false` |
| `*number`, `number->member` | the value | undefined behaviour |
| `number.value()` | the value | throws `std::bad_optional_access` |
| `number.value_or(x)` | the value | `x` |

The usual pattern is the first row followed by the second: test, then
use `*`. The test and the use are next to each other, so it is easy to
see that the `*` is safe.

### Reading a number safely

`parse_int` is worth keeping. Here it is again, one line at a time:

```cpp
int value = 0;
const char* end = text.data() + text.size();
auto [stopped, error] = std::from_chars(text.data(), end, value);
if (error != std::errc{} || stopped != end) {
```

- `text.data()` is a pointer to the first character of the text, a
  `const char*` as in Chapter 21.
- `text.data() + text.size()` moves that pointer forward by the number
  of characters, so `end` points just past the last one. Adding a
  number to a pointer is the pointer arithmetic that Chapter 21
  mentions. `end` is only compared, never read through with `*`.
- `std::from_chars(first, last, value)`, from `<charconv>`, reads a
  number from the characters between `first` and `last` into `value`.
  It returns a small struct with two members: where it stopped, and an
  error code of type `std::errc`.
- `auto [stopped, error] = ...` is a structured binding, as in Chapter
  15: it gives both members a name.
- `std::errc{}` is the error code for "no error". Any other value means
  that no `int` could be read: there is no number at the start, or the
  number does not fit in an `int`.
- `stopped != end` means characters were left over after the number.

If either is the case, there is no `int`, and the function returns
`std::nullopt`. `exercises/27/05-from-chars.cpp` shows what
`from_chars` reports for different texts:

    text          error      value  characters read
    [42]          ok         42     2
    [-7]          ok         -7     2
    [12abc]       ok         12     2
    []            no number  0      0
    [ 5]          no number  0      0
    [99999999999] too large  0      11

- For `12abc`, `from_chars` reports success. It found the number 12 and
  stopped after two characters. Only the check `stopped != end` in
  `parse_int` notices the rest.
- For the empty text and for ` 5`, there is no number at the start, so
  the error is `std::errc::invalid_argument`. `from_chars` does not
  skip spaces.
- For `99999999999`, the error is `result_out_of_range`: the number
  does not fit in an `int`. All digits were read, and `value` is left
  as it was.

`std::stoi("12abc")`, on the other hand, returns 12 without a
complaint. `exercises/27/06-stoi.cpp` shows how much it accepts:

    12
    7
    3

`std::stoi` skips spaces in front, reads as many digits as it can and
ignores the rest, including the `.9`. That is convenient for quick
programs and wrong for checking what someone typed. It does throw an
exception when there is no number at all, which is Problem 2 of the
homework.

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
it, and so on, until it finds a matching `catch`. `(created)` appears
only once: in the second call, the constructor of `Fraction` throws,
so the rest of `half_of` never runs, and neither does the line `never
printed` in the `try` block. After the `catch` block, the program goes
on normally.

An object whose constructor throws was never completely made. There is
no `Fraction` with a bottom of 0, not even for a moment. That is the
strength of a constructor that throws: every object that exists is
valid.

Without any `catch`, the program ends. You saw that in Chapter 14, with
`at`.

- The usual types are in `<stdexcept>`: `std::invalid_argument`,
  `std::out_of_range` and `std::runtime_error`.
- Catch by `const` reference.
- All of them are a `std::exception`. `catch (const std::exception&
  error)` catches every kind, and belongs at the top, in `main`.

### What happens on the way

All objects on the way are destroyed properly, so RAII cleans up.
`exercises/27/07-unwinding.cpp` has three levels, each with an object
that prints when it is made and when it is destroyed:

```cpp
void inner() {
    Guard guard("inner");
    throw std::runtime_error("something failed in inner");
    std::cout << "end of inner\n";
}

void middle() {
    Guard guard("middle");
    inner();
    std::cout << "end of middle\n";
}

int main() {
    try {
        Guard guard("try block");
        middle();
    } catch (const std::runtime_error& error) {
        std::cout << "caught: " << error.what() << "\n";
```

    enter try block
    enter middle
    enter inner
    leave inner
    leave middle
    leave try block
    caught: something failed in inner

Follow the output:

| Step | What happens | Printed |
|---|---|---|
| 1 | `main` enters the `try` block, `middle` calls `inner` | `enter` three times |
| 2 | `inner` throws | nothing |
| 3 | `inner` is left; its `guard` is destroyed | `leave inner` |
| 4 | `middle` is left before `end of middle`; its `guard` is destroyed | `leave middle` |
| 5 | the `try` block is left; its `guard` is destroyed | `leave try block` |
| 6 | the matching `catch` runs | `caught: ...` |

This is called **stack unwinding**. Neither `end of inner` nor `end of
middle` is printed. A file opened in `middle` with `std::ifstream` would
be closed in step 4, and a `std::unique_ptr` would free its object. If
`middle` had used `new` and planned to `delete` at the end, that
`delete` would be skipped. It is the main reason for RAII from Chapter
23: with exceptions, the end of a function is not always reached.

### When nobody catches

`exercises/27/09-uncaught.cpp` throws with no `try` anywhere:

    starting
    terminate called after throwing an instance of 'std::runtime_error'
      what():  cannot open settings.txt
    Aborted (core dumped)

`terminate called` means the exception left `main` and nobody caught
it. The program is stopped at once. The last line comes from the shell:
the program was aborted, which is not a normal end, and the exit status
says so. "Core dumped" means the system may have saved the memory of
the program for a debugger. The type and the text of the exception
are shown, which helps, but a user sees a crash. Objects may not even
be destroyed in this case. That is why `main` should have a `catch` for `std::exception`.

### The order of catch blocks

*Detail; you can skip this section on a first reading.*

A `try` can have several `catch` blocks. They are tried from top to
bottom, and the first one that matches wins. A `catch` for
`std::exception` matches every standard exception, because they all
inherit from it, as in Chapter 25. Put it first, and the ones below
never run. g++ warns, in `exercises/27/08-catch-order.cpp`:

    exercises/27/08-catch-order.cpp: In function ‘int main()’:
    exercises/27/08-catch-order.cpp:15:7: warning: exception of type ‘std::invalid_argument’ will be caught by earlier handler [-Wexceptions]
       15 |     } catch (const std::invalid_argument& error) {
          |       ^~~~~
    exercises/27/08-catch-order.cpp:13:7: note: for type ‘std::exception’
       13 |     } catch (const std::exception& error) {
          |       ^~~~~

    general: bad input

The rule: the most specific type first, `std::exception` last.

### Your own exception type

*Detail; you can skip this section on a first reading.*

An exception can carry more than a message. Derive a class from
`std::runtime_error` and add members. `exercises/27/10-own-exception.cpp`
reports the number of the line that is wrong:

```cpp
class LineError : public std::runtime_error {
public:
    LineError(int line, const std::string& message)
        : std::runtime_error(std::format("line {}: {}", line, message)), line_(line) {}
    int line() const { return line_; }

private:
    int line_;
};

void check_lines(const std::vector<std::string>& lines) {
    for (int i = 0; i < static_cast<int>(lines.size()); ++i) {
        if (lines[i].empty()) {
            throw LineError(i + 1, "empty line");
        }
    }
}
```

```cpp
int main() {
    try {
        check_lines({"Keiko 88", "Arif 79", "", "Sari 91"});
    } catch (const LineError& error) {
        std::cout << error.what() << "\n";
        std::cout << "go to line " << error.line() << " and fix it\n";
    }

    try {
        check_lines({""});
    } catch (const std::exception& error) {
        std::cout << "as a std::exception: " << error.what() << "\n";
    }
    return 0;
}
```

    line 3: empty line
    go to line 3 and fix it
    as a std::exception: line 1: empty line

The constructor passes the message to `std::runtime_error`, in its
initialiser list, as `Slime` passes its name to `Monster` in Chapter 25.
`what()` then works without any extra code. A `catch` for `LineError`
can use `line()`. A `catch` for `std::exception` also catches a
`LineError`, because a `LineError` is a `std::exception`, but there only
`what()` is available.

::: note
You can `throw` any type, even an `int`. Do not. A `catch (const
std::exception&)` in `main` would not see it, and an `int` says nothing
about what went wrong. Throw `std::runtime_error`, one of its
relatives, or a class derived from them.
:::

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

Some examples, to practise the table:

| Function | Good choice | Why |
|---|---|---|
| find a student by name | `std::optional<Student>` | a missing name is a normal answer |
| `is_leap(year)` | `bool` | the answer is yes or no, there is no error |
| a `Date` constructor with month 13 | an exception | a constructor cannot return "no", and the object must not exist |
| read a settings file that must exist | an exception | the program cannot go on without it |
| `average(values)`, which the program only calls with values | `assert` | an empty vector there is a bug in your own code |

The question to ask is: who made the mistake, and who can do something
about it? If the user typed something wrong, the program must say so
and go on: an optional or an exception that is caught nearby. If the
programmer made a mistake, the program should stop as early as
possible, and `assert` from Chapter 24 does that.

::: note
C++23 adds `std::expected`, an optional that can also say *why* there is
no value. It needs `-std=c++23`, and this book uses C++20, so it does
not use it.
:::

## Messages that help

A good error message says what failed, with what, and if possible what
to do: `cannot open scores.txt` is better than `error 3`. Write errors
to `std::cerr` in place of `std::cout`. Chapter 28 shows why.

Compare two messages for the same problem:

```text
error: invalid input
error: line 3 of scores.txt: "eighty" is not a score, expected a whole number from 0 to 100
```

The second one tells the reader where to look, what was found, and
what was expected. `std::format` makes such messages easy to build, and
the text of an exception is the natural place for them:
`throw std::runtime_error(std::format("line {}: ...", number))`.

A message is written for the person who reads it. A user needs to know
what to change. Internal details, such as the name of a function,
belong in the code and not in the message.

::: try-this
Replace `const std::invalid_argument&` with `const std::out_of_range&`
in `exercises/27/02-exceptions.cpp`. What happens now, and why?
:::

::: try-this
In `exercises/27/07-unwinding.cpp`, move the `try` and `catch` from
`main` into `middle`, around the call to `inner`. Which `leave` lines
come before `caught` now, and does `end of middle` appear?
:::

::: try-this
Add `"0x1A"` and `"+5"` to the list in `exercises/27/05-from-chars.cpp`.
Predict what `from_chars` reports, then run it.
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
goes on. Ctrl + D on an empty line ends it.

Input:

```text
3 + 4 * 2
8 / 0
5 +
2 ? 3
```

Output:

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
