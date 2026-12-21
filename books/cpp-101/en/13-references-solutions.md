# 13. References and const — Homework solutions

The solution files are in `exercises/13/homework/solutions/`. Files with
`both`, `plain-ref`, `copies` or `index` in the name are the mistakes
this page discusses. `04-trim-copy.cpp` is not one of them: it is a
second correct answer to the Challenge, which returns a copy.

## Problem 1 — Add a bonus

**How to think about it.** The function changes its own copy of `score`.
It needs the caller's variable, so make the parameter a reference:

```cpp
void add_bonus(int& score, int bonus) {
    score += bonus;
}
```

    150

Only `score` needs the `&`. The bonus is just read.

Ask for each parameter separately: does the function write to it, and
must the caller see that? `score` is written and the caller must see
the new value, so it is a reference. `bonus` is only read. A copy of an
`int` is the right choice.

**Common mistakes.**

- Putting the `&` on both parameters, to be safe. It is not safer:

      exercises/13/homework/solutions/01-add-bonus-both.cpp: In function ‘int main()’:
      exercises/13/homework/solutions/01-add-bonus-both.cpp:15:22: error: cannot bind non-const lvalue reference of type ‘int&’ to an rvalue of type ‘int’
         15 |     add_bonus(score, 50);
            |                      ^~
      exercises/13/homework/solutions/01-add-bonus-both.cpp:9:33: note: initializing argument 2 of ‘void add_bonus(int&, int&)’
          9 | void add_bonus(int& score, int& bonus) {
            |                            ~~~~~^~~~~

  The `50` in the call is a plain number, an rvalue, and a plain
  reference needs a variable. The note says which parameter is the
  problem: argument 2, `bonus`.

- Putting the `&` on `bonus` only. It compiles if you also pass a
  variable, but `score` is still a copy, and the program still prints
  100.
- Writing `add_bonus(&score, 50)` in the call. The `&` belongs in the
  parameter type, not in the call. In a call, `&score` means something
  else, the address of `score`, which Chapter 21 explains.

## Problem 2 — The right parameter

**How to think about it.** Ask two questions. Does the function change
the caller's variable? If not, is the value large enough to make a copy
wasteful?

- `shout` changed its copy to add the `!`. That is not needed. Print the
  `!` separately and take a `const std::string&`.
- `word_length` only reads. Use `const std::string&`.
- `doubled` takes an `int`. A copy is right.
- `reset` must change the caller's variable. `int&` is right.

```cpp
void shout(const std::string& text) {
    std::cout << text << "!\n";
}

int word_length(const std::string& word) {
    return static_cast<int>(word.size());
}
```

    goal!
    9 42
    0

`std::string_view` is an equally good answer for the first two.

Two answers are correct for `shout`, and the problem allows both. The
original `shout` is a case where a copy has a use: the function wanted
a string it was allowed to change. If you keep the body with
`text += "!"`, keep the copy too. With `const std::string&`, that line
no longer compiles, as `exercises/13/07-const-promise.cpp` in the
chapter showed. That is why the solution changes the body and prints
the `!` separately.

**Common mistakes.**

- Using `std::string&` without `const` to avoid the copy. Then the call
  with quoted text fails (message shortened):

      exercises/13/homework/solutions/02-shout-plain-ref.cpp: In function ‘int main()’:
      exercises/13/homework/solutions/02-shout-plain-ref.cpp:16:11: error: cannot bind non-const lvalue reference of type ‘std::string&’ {aka ‘std::__cxx11::basic_string<char>&’} to an rvalue of type ‘std::string’ {aka ‘std::__cxx11::basic_string<char>’}
         16 |     shout("goal");
            |           ^~~~~~

  `"goal"` is not a `std::string` variable. The compiler would have to
  create a temporary string, and it does not connect a plain reference
  to a temporary. Add `const`, and the same call works.

- Changing `int doubled(int number)` to `const int& number`. It works,
  but it is not better. An `int` is copied as fast as a reference is
  passed.

## Problem 3 — Put in order

**How to think about it.** The function changes both variables, so both
are references. The swap itself is in the standard library.

```cpp
void order(int& a, int& b) {
    if (a > b) {
        std::swap(a, b);
    }
}
```

    4 9

When the values are already in order, `a > b` is false, and nothing
happens. When they are equal, nothing happens either, which is also
correct.

**Common mistakes.**

- Leaving out the `&`. Then the function sorts its own copies:

  ```cpp
  void order(int a, int b) {
      if (a > b) {
          std::swap(a, b);
      }
  }
  ```

      9 4

  It compiles without a warning and runs without an error. Inside the
  function, `a` and `b` are swapped correctly. The copies are then
  destroyed, and `main` never sees the result. This is the hardest kind
  of mistake to find, because nothing complains. Always run the program
  and check the output.

- `order(9, 4)`. Plain numbers are not variables, so there is nothing to
  swap, and it does not compile. The message is the same `cannot bind
  non-const lvalue reference` as in Problem 1.
- `if (a > b) { a = b; b = a; }`. After the first line, both hold the
  smaller value, and the larger one is lost. A swap needs a third
  variable, as `exercises/13/05-swap.cpp` in the chapter shows, or
  `std::swap`.

## Challenge — Trim

**How to think about it.** While the text starts with a space, make the
view one shorter at the front. Then the same at the end.

```cpp
std::string_view trim(std::string_view text) {
    while (text.starts_with(' ')) {
        text.remove_prefix(1);
    }
    while (text.ends_with(' ')) {
        text.remove_suffix(1);
    }
    return text;
}
```

    [hello there]
    [none]
    []

The third call has only spaces. The first loop removes them all, and
`ends_with` is false for an empty text, so the second loop does nothing.

The parameter is a copy of the *view*, not of the text. Making it
smaller does not affect the caller.

For `"  hello there "`, the view changes like this:

| Step | View | Size |
|---|---|---|
| start | `"  hello there "` | 14 |
| `remove_prefix(1)` | `" hello there "` | 13 |
| `remove_prefix(1)` | `"hello there "` | 12 |
| `remove_suffix(1)` | `"hello there"` | 11 |

The characters never move. Only the two numbers inside the view, where
it starts and how long it is, change. The space in the middle stays,
because the loops stop at the first character that is not a space.

Returning a view is safe here, because the view points into the
caller's text, which still exists after the call. If the caller passes
a `std::string` that is destroyed soon after, the caller must not keep
the view. When in doubt, return a `std::string` instead. This version,
`exercises/13/homework/solutions/04-trim-copy.cpp`, counts positions
and makes one copy at the end:

```cpp
std::string trimmed(std::string_view text) {
    std::size_t start = 0;
    while (start < text.size() && text[start] == ' ') {
        ++start;
    }
    std::size_t end = text.size();
    while (end > start && text[end - 1] == ' ') {
        --end;
    }
    return std::string{text.substr(start, end - start)};
}
```

    [hello there]
    [none]
    []

**Common mistakes.**

- Testing with `text[0] == ' '` instead of `starts_with(' ')`. That
  reads a character without asking whether there is one. For a text of
  only spaces, the view becomes empty, and `text[0]` reads outside it:

  ```cpp
  std::string_view trim(std::string_view text) {
      while (text[0] == ' ') {
          text.remove_prefix(1);
      }
      while (text[text.size() - 1] == ' ') {
          text.remove_suffix(1);
      }
      return text;
  }
  ```

  ```bash
  ./trim-index
  ```

  Output:

      [hello there]
      /usr/include/c++/15/string_view:260: ... Assertion '__pos < this->_M_len' failed.
      Aborted (core dumped)

  This is g++ 15, which checks `[]` in unoptimised builds and stops the
  program. g++ 13 and 14 do not check, and the program reads whatever
  is in memory next to the text. `starts_with` and `ends_with` return
  `false` for an empty view, so the solution needs no extra test.

- Using `std::string` and `erase(0, 1)` in a loop. It works, but every
  `erase` moves all remaining characters one place to the left. The
  view only changes two numbers.
