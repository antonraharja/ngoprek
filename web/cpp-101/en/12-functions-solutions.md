# 12. Functions — Homework solutions

The solution files are in `exercises/12/homework/solutions/`.

## Problem 1 — Small functions

**How to think about it.** Decide the types first. What goes in, and
what comes out?

```cpp
bool is_even(int number) {
    return number % 2 == 0;
}

double celsius_to_fahrenheit(double celsius) {
    return celsius * 9 / 5 + 32;
}
```

**Common mistakes.**

- `if (number % 2 == 0) { return true; } else { return false; }`. It is
  correct but long. The comparison already is a `bool`.
- Printing inside the function. Then the result cannot be used in an
  `if`.

## Problem 2 — Remove the repetition

**How to think about it.** Find what is the same, the box, and what
differs, the label. What is the same goes in the body. What differs
becomes a parameter.

```cpp
void print_button(const std::string& label) {
    std::cout << "+----------+\n";
    std::cout << std::format("|{:^10}|\n", label);
    std::cout << "+----------+\n";
}

int main() {
    print_button("START");
    print_button("OPTIONS");
    print_button("QUIT");
```

    +----------+
    |  START   |
    +----------+
    +----------+
    | OPTIONS  |
    +----------+
    +----------+
    |   QUIT   |
    +----------+

`{:^10}` centres the label, so it works for any label up to ten
characters.

## Problem 3 — Palindrome

**How to think about it.** Compare the first character with the last,
the second with the second to last, and so on up to the middle. One
difference settles it. Only after all pairs were equal is the answer
`true`.

```cpp
bool is_palindrome(const std::string& text) {
    for (std::size_t i = 0; i < text.size() / 2; ++i) {
        if (text[i] != text[text.size() - 1 - i]) {
            return false;
        }
    }
    return true;
}
```

`std::size_t` is the type that `size()` returns: a whole number that is
never negative. Using it for `i` avoids a warning about comparing
different number types.

**Common mistakes.**

- `return true` inside the loop after the first equal pair. Then `lexal`
  passes, because its first and last letters match. Return early only
  for the answer that is already certain.
- `text[text.size() - i]`. For `i` = 0 that is one past the end.

## Challenge — Towers of Hanoi

**How to think about it.** Pretend you can already move a tower of two.
Then three is easy: move the upper two to the spare peg, move the
largest disk, and move the two on top of it. A tower of zero needs no
moves, which is the case that stops.

```cpp
void hanoi(int disks, char from, char to, char spare) {
    if (disks == 0) {
        return;
    }
    hanoi(disks - 1, from, spare, to);
    std::cout << from << " -> " << to << "\n";
    hanoi(disks - 1, spare, to, from);
}
```

    A -> C
    A -> B
    C -> B
    A -> C
    B -> A
    B -> C
    A -> C

Each extra disk doubles the number of moves and adds one: 1, 3, 7, 15.

**Common mistakes.**

- Forgetting the stopping case. The function then calls itself until
  memory for calls runs out, and the program crashes with
  `Segmentation fault`.
