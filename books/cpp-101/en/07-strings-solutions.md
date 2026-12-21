# 07. Strings — Homework solutions

The solution files are in `exercises/07/homework/solutions/`.

## Problem 1 — Username

**How to think about it.** Three pieces joined with `+`. The year is a
number, so turn it into text before cutting it.

Write the three pieces down separately first:

| Piece | From | How |
|---|---|---|
| `b` | `first` | `first.substr(0, 1)`, one character from position 0 |
| `santoso` | `last` | the whole string |
| `09` | `year` | `std::to_string(year)` is `"2009"`, then `.substr(2)` |

`substr(2)` copies from position 2 to the end. `"2009"` has 4
characters, so that is the last two.

```cpp
std::string username = first.substr(0, 1) + last + std::to_string(year).substr(2);
std::cout << username << "\n";
```

`first.substr(0, 1)` is a `std::string`, so the first `+` joins two
strings, and every `+` after it does too.

**Two wrong attempts.** From `exercises/07/13-username-wrong.cpp`:

```cpp
std::cout << first.substr(0, 1) + last + std::to_string(year % 100) << "\n";
std::cout << first[0] + last[0] << "\n";
```

    bsantoso9
    213

- The first line uses `year % 100`, which is the number 9. Numbers have
  no leading zeros, so the text becomes `"9"`. Text keeps every
  character it is given.
- The second line adds two `char`s. As Chapter 5 showed, a `char` in a
  calculation is its code: `b` is 98 and `s` is 115, and 98 + 115 is
  213. No string is involved at all, so nothing is joined.

**Common mistakes.**

- `year % 100` gives the number 9, so the username ends in `9` instead
  of `09`. Numbers have no leading zeros. Text does.
- `first[0] + last` does work, because a `char` can be added to a
  string. `first[0] + last[0]` does not. It adds two `char`s as
  numbers.

## Problem 2 — File name

**How to think about it.** The extension comes after the *last* dot, so
search from the end with `rfind`.

Positions of the interesting characters in `holiday.photo.jpg`:

| Character | Position |
|---|---|
| first `.` | 7 |
| last `.` | 13 |
| end of the text | 17 characters |

The name is everything before position 13, which is 13 characters:
`substr(0, 13)`. The extension starts one after the dot: `substr(14)`.

```cpp
auto dot = file.rfind('.');
std::cout << "name: " << file.substr(0, dot) << "\n";
std::cout << "extension: " << file.substr(dot + 1) << "\n";
```

The count in `substr(0, dot)` works because the position of the dot is
also the number of characters in front of it.

**A wrong attempt.** Searching from the front. From
`exercises/07/14-file-name-find.cpp`:

    name: holiday
    extension: photo.jpg

The program runs without complaint and prints a plausible result. Only
a test with two dots shows the mistake. That is a good reason to test
with unusual input, not only with `photo.jpg`.

**Common mistakes.**

- Using `find`, which gives `holiday` and `photo.jpg`.
- Forgetting `+ 1`. The extension then starts with the dot.
- Not thinking about a name without a dot. `rfind` then returns `npos`.
  Chapter 9 shows how to check for that.

## Problem 3 — Censor

**How to think about it.** Find where the word starts. You know how long
it is. Then you need that many stars. `std::string(7, '*')` creates a
string of seven stars, and the 7 can be any number.

Three steps, each with one function:

1. `text.find(secret)` gives the position, 16.
2. `secret.size()` gives the length, 7.
3. `replace(16, 7, stars)` removes those 7 characters and puts the
   stars in.

```cpp
auto position = text.find(secret);
text.replace(position, secret.size(), std::string(secret.size(), '*'));
std::cout << text << "\n";
```

    The password is *******, do not tell.

Because the stars have the same length as the secret, the rest of the
sentence stays where it was.

**What if the word is not there?** From
`exercises/07/15-censor-missing.cpp`, with the secret changed to
`tiger`:

    terminate called after throwing an instance of 'std::out_of_range'
      what():  basic_string::replace: __pos (which is 18446744073709551615) > this->size() (which is 37)
    Aborted (core dumped)

`find` returned `npos`, and `replace` was asked to start at that
position. `replace` checks its start position, like `at()`, and stops
the program. The large number in the message is `npos`. When you see
18446744073709551615 in an error, an unchecked `find` is the first
suspect.

**Common mistakes.**

- Typing `"*******"`. It is right only for words of seven characters.
- `std::string(secret.size(), "*")`, with double quotes. The second
  value must be a `char`, in single quotes.

## Challenge — Swap names

**How to think about it.** The separator is a comma *and* a space, two
characters. Search for both, and skip both when cutting the first name.

| Part | Positions | How |
|---|---|---|
| `Tanaka` | 0 to 5 | `substr(0, comma)`, where `comma` is 6 |
| `, ` | 6 and 7 | skipped |
| `Keiko` | 8 to the end | `substr(comma + 2)` |

```cpp
auto comma = name.find(", ");
std::string last = name.substr(0, comma);
std::string first = name.substr(comma + 2);
std::cout << first + " " + last << "\n";
```

Nothing in the code depends on the length of either name. Only the
separator is fixed, which is what "any name written as `Last, First`"
requires.

**A wrong attempt.** Searching for the comma alone and skipping one
character. From `exercises/07/16-swap-names-wrong.cpp`, which prints the
result between brackets:

    [ Keiko Tanaka]

Without the brackets, the extra space at the start is easy to miss in
the terminal. The brackets are a cheap habit for any text whose exact
characters matter.

**Common mistakes.**

- `comma + 1` leaves a space at the start of the first name, so there
  seems to be nothing wrong until you see ` Keiko`.
- Cutting the last name with `substr(0, comma - 1)`. The count is
  already the number of characters before the comma, so this loses the
  last letter: `Tanak`.
