# 07. Strings — Homework solutions

The solution files are in `exercises/07/homework/solutions/`.

## Problem 1 — Username

**How to think about it.** Three pieces joined with `+`. The year is a
number, so turn it into text before cutting it.

```cpp
std::string username = first.substr(0, 1) + last + std::to_string(year).substr(2);
std::cout << username << "\n";
```

**Common mistakes.**

- `year % 100` gives the number 9, so the username ends in `9` instead
  of `09`. Numbers have no leading zeros. Text does.
- `first[0] + last` does work, because a `char` can be added to a
  string. `first[0] + last[0]` does not. It adds two `char`s as
  numbers.

## Problem 2 — File name

**How to think about it.** The extension comes after the *last* dot, so
search from the end with `rfind`.

```cpp
auto dot = file.rfind('.');
std::cout << "name: " << file.substr(0, dot) << "\n";
std::cout << "extension: " << file.substr(dot + 1) << "\n";
```

**Common mistakes.**

- Using `find`, which gives `holiday` and `photo.jpg`.
- Forgetting `+ 1`. The extension then starts with the dot.

## Problem 3 — Censor

**How to think about it.** Find where the word starts. You know how long
it is. Then you need that many stars. `std::string(7, '*')` creates a
string of seven stars, and the 7 can be any number.

```cpp
auto position = text.find(secret);
text.replace(position, secret.size(), std::string(secret.size(), '*'));
std::cout << text << "\n";
```

**Common mistakes.**

- Typing `"*******"`. It is right only for words of seven characters.

## Challenge — Swap names

**How to think about it.** The separator is a comma *and* a space, two
characters. Search for both, and skip both when cutting the first name.

```cpp
auto comma = name.find(", ");
std::string last = name.substr(0, comma);
std::string first = name.substr(comma + 2);
std::cout << first + " " + last << "\n";
```

**Common mistakes.**

- `comma + 1` leaves a space at the start of the first name, so there
  seems to be nothing wrong until you see ` Keiko`.
