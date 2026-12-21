# 07. Strings

`std::string` holds text of any length. It grows and shrinks as needed
and comes with functions for searching and cutting.

## Joining, measuring, indexing

```cpp
std::string first = "Keiko";
std::string last = "Tanaka";

std::string full = first + " " + last;
full += "!";

std::cout << full << "\n";
std::cout << "length: " << full.size() << "\n";
std::cout << "first character: " << full[0] << "\n";
std::cout << "last character: " << full.back() << "\n";

full[0] = 'R';
```

The complete program prints:

    Keiko Tanaka!
    length: 13
    first character: K
    last character: !
    Reiko Tanaka!

- `+` joins strings, and `+=` adds to the end.
- `full.size()` is the number of characters. The dot means "call this
  function on this string". Such a function is a **member function**.
- `full[0]` is the first character. **Counting starts at 0**, so the
  last one is at position `full.size() - 1`. `full.back()` is shorter.
- `full[0] = 'R';` replaces one character. A single character is a
  `char`, so it has single quotes.

::: warn
`full[100]` on a short string is undefined behaviour. The program may
print garbage, crash, or appear to work. `full.at(100)` checks the
position and stops the program with an error message instead.
:::

`+` needs at least one `std::string`. `"Level " + 5` compiles and does
something else entirely, because quoted text alone is not a
`std::string`. Convert the number first, as shown below.

## Searching and cutting

```cpp
std::string email = "budi@example.com";

auto at = email.find('@');
std::string user = email.substr(0, at);
std::string host = email.substr(at + 1);
std::cout << "user: " << user << "\n";
std::cout << "host: " << host << "\n";

std::cout << std::boolalpha;
std::cout << "ends with .com: " << email.ends_with(".com") << "\n";
std::cout << "has a space: " << (email.find(' ') != std::string::npos) << "\n";

email.replace(0, at, "arif");
std::cout << email << "\n";
```

    user: budi
    host: example.com
    ends with .com: true
    has a space: false
    arif@example.com

- `find` returns the position of the first match. `rfind` returns the
  last one.
- `substr(start, count)` copies a part. Without `count`, it goes to the
  end.
- `replace(start, count, text)` changes the string itself.
- `starts_with` and `ends_with` give a `bool`. They are new in C++20.

When `find` finds nothing, it returns the special value
`std::string::npos`. `!=` means "is not equal to", so
`email.find(' ') != std::string::npos` is true when there is a space.
Check for `npos` before you use a position. Chapter 9 shows how.

## Text and numbers

The text `"42"` and the number `42` are different things:

```cpp
std::string typed = "42";
std::cout << typed + typed << "\n";

int number = std::stoi(typed);
std::cout << number + number << "\n";

double price = std::stod("12.75");
std::cout << price * 2 << "\n";

std::string label = "Level " + std::to_string(number);
std::cout << label << "\n";
```

    4242
    84
    25.5
    Level 42

| From | To | Use |
|---|---|---|
| string | `int` | `std::stoi(text)` |
| string | `double` | `std::stod(text)` |
| number | string | `std::to_string(number)` |

`std::stoi("hello")` stops the program with an error. Chapter 27 covers
how to handle that.

## A note on characters

`size()` really counts **bytes**. The English letters, digits and
common punctuation take one byte each. Letters such as `é` and scripts
such as Japanese take two or more bytes each in UTF-8, the encoding
Linux uses. Printing them works fine, but `size()` is larger than you
expect and `[]` may return a piece of a character. The examples in this
book use plain English letters where that matters.

::: try-this
In `exercises/07/02-search-and-cut.cpp`, change the email to one with a
longer user name. Does the rest still work? Then remove the `@` and see
what is printed.
:::

## Homework

::: homework
### Problem 1 — Username

Open `exercises/07/homework/01-username.cpp`. Build a username from the
first letter of the first name, the last name, and the last two digits
of the year: `bsantoso09`.

### Problem 2 — File name

Open `exercises/07/homework/02-file-name.cpp`. Split
`holiday.photo.jpg` into the name `holiday.photo` and the extension
`jpg`.

### Problem 3 — Censor

Open `exercises/07/homework/03-censor.cpp`. Replace the secret word in
the text with the same number of stars.

### Challenge — Swap names

Open `exercises/07/homework/04-swap-names.cpp`. Turn `Tanaka, Keiko`
into `Keiko Tanaka`. It must work for any name written as
`Last, First`.
:::

Stuck or finished? Open the
[homework solutions page](07-strings-solutions.html).
