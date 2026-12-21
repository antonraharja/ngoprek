# 12. Functions — Homework solutions

The solution files are in `exercises/12/homework/solutions/`. Files with
`wrong`, `print`, `long` or `no-stop` in the name are the mistakes this
page discusses, so that you can run them yourself.

## Problem 1 — Small functions

**How to think about it.** Decide the types first. What goes in, and
what comes out? `is_even` gets a whole number and answers yes or no, so
it takes an `int` and returns a `bool`. `celsius_to_fahrenheit` gets a
temperature that may have decimals and gives one back, so it takes and
returns a `double`. With the first line written, the body is one
calculation each.

```cpp
bool is_even(int number) {
    return number % 2 == 0;
}

double celsius_to_fahrenheit(double celsius) {
    return celsius * 9 / 5 + 32;
}
```

    true false
    32 212

`number % 2` is the remainder after dividing by 2: 0 for even numbers.
The comparison `number % 2 == 0` is already `true` or `false`, so it can
be returned directly.

For the temperature, the order of the operations matters.
`celsius * 9 / 5` is calculated from left to right: `celsius * 9` is a
`double`, and dividing a `double` by 5 keeps the decimals. Here is a
version that looks the same on paper:

```cpp
double celsius_to_fahrenheit(double celsius) {
    return celsius * (9 / 5) + 32;
}
```

    32 132

0 °C is right by luck, but 100 °C should be 212 °F. The brackets make
`9 / 5` run first, and both are `int`s, so the result is the `int` 1,
as Chapter 6 showed. The function then calculates `celsius * 1 + 32`.
Write `9.0 / 5`, or leave out the brackets as the solution does.

**Common mistakes.**

- `if (number % 2 == 0) { return true; } else { return false; }`. It is
  correct but long. The comparison already is a `bool`.
- Printing inside the function. Then the result cannot be used in an
  `if`:

  ```cpp
  void is_even(int number) {
      std::cout << (number % 2 == 0) << "\n";
  }

  int main() {
      if (is_even(4)) {
          std::cout << "4 is even\n";
      }
  ```

      exercises/12/homework/solutions/01-is-even-print.cpp: In function ‘int main()’:
      exercises/12/homework/solutions/01-is-even-print.cpp:15:16: error: could not convert ‘is_even(4)’ from ‘void’ to ‘bool’
         15 |     if (is_even(4)) {
            |         ~~~~~~~^~~
            |                |
            |                void

  The compiler needs a `bool` for the `if` and finds `void`, a call
  without a value.

- `number % 2 == 1` for odd numbers. For negative numbers, `%` gives a
  negative remainder, so `-3 % 2` is `-1`, not `1`. Testing for
  `== 0` avoids the problem.

## Problem 2 — Remove the repetition

**How to think about it.** Find what is the same, the box, and what
differs, the label. What is the same goes in the body. What differs
becomes a parameter.

Put the three buttons side by side and compare them line by line. The
first and the third line of each button are identical. Only the middle
line changes, and in the middle line only the word. So the function
needs exactly one parameter, the label. Everything else is fixed.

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
characters. The original file had the spaces typed by hand, and they
were slightly different for each label. With `std::format`, the
function calculates them.

A label that is longer than ten characters is not cut:

```cpp
int main() {
    print_button("OK");
    print_button("HIGH SCORES");
```

    +----------+
    |    OK    |
    +----------+
    +----------+
    |HIGH SCORES|
    +----------+

The width in `{:^10}` is a minimum, not a maximum. The box breaks. To
handle this, the function could measure the label with `label.size()`
and make the box wider. That is a good extension: the width then
becomes a calculation inside the function, and the caller still only
passes the label.

**Common mistakes.**

- A parameter for each of the three lines. The caller then has to pass
  the border twice, and nothing is gained over the original.
- `void print_button(std::string label)`. It works, but it copies the
  text for each call. Chapter 13 explains why `const std::string&` is
  the usual choice.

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

    level: true
    noon: true
    lever: false
    a: true

For `level`, which has 5 characters, the loop runs while `i < 2`:

| `i` | `text[i]` | `text[size - 1 - i]` | Equal |
|---|---|---|---|
| 0 | `l` | `l` | yes |
| 1 | `e` | `e` | yes |

The middle `v` is not compared, because it is its own partner. The
loop ends, and the function returns `true`. For `lever`, the pair at
`i` = 1 is `e` and `e`, but at `i` = 0 the pair is `l` and `r`, so the
function returns `false` at once.

`std::size_t` is the type that `size()` returns: a whole number that is
never negative. Using it for `i` avoids a warning about comparing
different number types.

A one-letter text gives `size() / 2` = 0, so the loop does not run and
the answer is `true`. An empty text does the same. Both are correct.

**Common mistakes.**

- `return true` inside the loop after the first equal pair. Then `lexal`
  passes, because its first and last letters match:

  ```cpp
  bool is_palindrome(const std::string& text) {
      for (std::size_t i = 0; i < text.size() / 2; ++i) {
          if (text[i] != text[text.size() - 1 - i]) {
              return false;
          }
          return true;
      }
      return true;
  }
  ```

      level: true
      lexal: true

  The loop never gets to `i` = 1, where `e` and `a` differ. Return
  early only for the answer that is already certain. One unequal pair
  proves "no". One equal pair proves nothing.

- `text[text.size() - i]`. For `i` = 0 that is one past the end.
- Building a reversed copy and comparing it with `==`. That works and is
  short, but it creates a second string. The loop compares in place and
  stops at the first difference.

## Challenge — Towers of Hanoi

**How to think about it.** Pretend you can already move a tower of two.
Then three is easy: move the upper two to the spare peg, move the
largest disk, and move the two on top of it. A tower of zero needs no
moves, which is the case that stops.

The function needs to know how many disks to move and which pegs play
which role: where they are, where they go, and which one is free. In
each recursive call, the roles change. To get the upper disks out of
the way, the spare peg becomes the target and the target becomes the
spare.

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

The trace for two disks, from A to C with B free, shows how the roles
change:

| Call | First | Prints | Then |
|---|---|---|---|
| `hanoi(2, A, C, B)` | `hanoi(1, A, B, C)` | `A -> C` | `hanoi(1, B, C, A)` |
| `hanoi(1, A, B, C)` | `hanoi(0, ...)`, nothing | `A -> B` | `hanoi(0, ...)`, nothing |
| `hanoi(1, B, C, A)` | `hanoi(0, ...)`, nothing | `B -> C` | `hanoi(0, ...)`, nothing |

The moves come out in the order `A -> B`, `A -> C`, `B -> C`: the small
disk goes to B, the large one to C, and the small one on top of it.
These are the first three moves of the three-disk solution too, with B
and C swapped.

Each extra disk doubles the number of moves and adds one: 1, 3, 7, 15.
A small change counts the moves instead of printing them:

```cpp
long long hanoi_moves(int disks) {
    if (disks == 0) {
        return 0;
    }
    return hanoi_moves(disks - 1) + 1 + hanoi_moves(disks - 1);
}
```

    disks: 1, moves: 1
    disks: 2, moves: 3
    disks: 3, moves: 7
    disks: 4, moves: 15
    disks: 5, moves: 31

The number of moves for `n` disks is 2 to the power `n`, minus one. An
`int` holds that count only up to 31 disks, so the function returns a
`long long`, which holds it up to 63 disks. For 64 disks the count is
more than 18 billion billion, too large even for a `long long`; it
needs an `unsigned long long`. Counting that many moves this way would
also never finish, because the function calls itself about twice for
every move.

**Common mistakes.**

- Forgetting the stopping case. g++ notices that the function can never
  stop:

      exercises/12/homework/solutions/04-hanoi-no-stop.cpp: In function ‘void hanoi(int, char, char, char)’:
      exercises/12/homework/solutions/04-hanoi-no-stop.cpp:10:6: warning: infinite recursion detected [-Winfinite-recursion]
         10 | void hanoi(int disks, char from, char to, char spare) {
            |      ^~~~~
      exercises/12/homework/solutions/04-hanoi-no-stop.cpp:11:10: note: recursive call
         11 |     hanoi(disks - 1, from, spare, to);
            |     ~~~~~^~~~~~~~~~~~~~~~~~~~~~~~~~~~

  ```bash
  ./hanoi-no-stop
  ```

  Output:

      Segmentation fault (core dumped)

  The function calls itself until memory for calls runs out, and the
  program crashes with `Segmentation fault`. Nothing is printed, because
  the first `std::cout` comes after the first recursive call, which
  never returns.

- Swapping the roles of the pegs in the wrong order. The program then
  prints moves, but they put a large disk on a small one. Check the
  output for two disks by hand before trusting it for three.
