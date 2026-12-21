# 13. References and const — Homework solutions

The solution files are in `exercises/13/homework/solutions/`.

## Problem 1 — Add a bonus

**How to think about it.** The function changes its own copy of `score`.
It needs the caller's variable, so make the parameter a reference:

```cpp
void add_bonus(int& score, int bonus) {
    score += bonus;
}
```

Only `score` needs the `&`. The bonus is just read.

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

`std::string_view` is an equally good answer for the first two.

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

**Common mistakes.**

- `order(9, 4)`. Plain numbers are not variables, so there is nothing to
  swap, and it does not compile.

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
