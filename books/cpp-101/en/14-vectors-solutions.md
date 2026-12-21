# 14. Vectors — Homework solutions

The solution files are in `exercises/14/homework/solutions/`. Files with
`zero`, `neighbour` or `no-check` in the name are the mistakes this
page discusses.

## Problem 1 — Highest and lowest

**How to think about it.** The "largest" pattern from Chapter 11, twice
in one loop. Both start at the first element.

```cpp
int highest = scores[0];
int lowest = scores[0];
for (int score : scores) {
    if (score > highest) {
        highest = score;
    }
    if (score < lowest) {
        lowest = score;
    }
}
std::cout << "highest " << highest << ", lowest " << lowest << "\n";
```

    highest 95, lowest 58

Why the first element? The starting value must be one of the scores.
Then it is a correct answer for a vector of one element, and every
later comparison can only improve it. The loop compares the first
element with itself once, which changes nothing and is simpler than
starting the loop at position 1.

The trace shows both variables at the end of each round:

| `score` | `highest` | `lowest` |
|---|---|---|
| 72 | 72 | 72 |
| 95 | 95 | 72 |
| 58 | 95 | 58 |
| 88 | 95 | 58 |
| 61 | 95 | 58 |

`scores[0]` needs at least one element. For an empty vector there is
no highest score, and the program would read outside it. A complete
program checks `scores.empty()` first and prints a message.

**Common mistakes.**

- Starting both at 0:

  ```cpp
  int highest = 0;
  int lowest = 0;
  for (int score : scores) {
      if (score > highest) {
          highest = score;
      }
      if (score < lowest) {
          lowest = score;
      }
  }
  ```

      highest 95, lowest 0

  The highest is right by luck, because all scores are above 0. No score
  is below 0, so `lowest` never changes, and 0 is printed although nobody
  scored 0. With negative values, such as temperatures in winter, the
  highest would be wrong too. A starting value that is not in the data
  can end up in the answer.

- `else if` for the second test. It works here, because a new highest
  cannot also be a new lowest after starting at the first element. With
  other starting values it would not.

## Problem 2 — Words in reverse

**How to think about it.** You can only print the last word first if you
remember all of them. Store, then loop backwards.

```cpp
std::vector<std::string> words;
std::string word;
while (std::cin >> word) {
    words.push_back(word);
}

for (std::size_t i = words.size(); i > 0; --i) {
    std::cout << words[i - 1] << " ";
}
std::cout << "\n";
```

Type the words, then press Ctrl + D on an empty line.

Input:

```text
one two three
```

Output:

    one two three
    three two one

The program has two phases. The first reads and stores, and it cannot
print anything yet, because the last word has not arrived. The second
goes over the stored words. Many programs have this shape: collect
first, then work.

For three words, the second loop runs like this:

| `i` | `i > 0` | Prints `words[i - 1]` |
|---|---|---|
| 3 | yes | `three` |
| 2 | yes | `two` |
| 1 | yes | `one` |
| 0 | no | loop ends |

`i` never goes below 0. The loop stops while `i` is still a valid
unsigned number. For an empty input, `i` starts at 0, the test fails at
once, and the program prints an empty line.

**Common mistakes.**

- `for (std::size_t i = words.size() - 1; i >= 0; --i)`. An unsigned
  number is always at least 0, so the loop never ends properly. g++
  warns about it with `-Wextra`, as `exercises/14/09-count-down.cpp` in
  the chapter shows. Count from `size()` to 1 and use `i - 1`.
- Printing inside the reading loop. Then the words come out in the
  order they were typed.

## Problem 3 — No duplicates

**How to think about it.** Build a second vector. Add a number only if
it is not in there yet. "Is it in there" is the search pattern, which
makes a good function.

```cpp
bool contains(const std::vector<int>& numbers, int wanted) {
    for (int number : numbers) {
        if (number == wanted) {
            return true;
        }
    }
    return false;
}

std::vector<int> without_duplicates(const std::vector<int>& numbers) {
    std::vector<int> result;
    for (int number : numbers) {
        if (!contains(result, number)) {
            result.push_back(number);
        }
    }
    return result;
}
```

    4 7 1 9

`result` grows as the loop goes on:

| `number` | In `result`? | `result` after |
|---|---|---|
| 4 | no | 4 |
| 7 | no | 4 7 |
| 4 | yes | 4 7 |
| 1 | no | 4 7 1 |
| 7 | yes | 4 7 1 |
| 7 | yes | 4 7 1 |
| 9 | no | 4 7 1 9 |

`without_duplicates` takes the vector by `const` reference and returns
a new one. The caller's vector is not changed. `main` can then decide
whether to keep the old one, replace it, or print the new one directly,
as here.

`contains` returns as soon as it finds the value. It looks at every
element only when the value is not there.

**Common mistakes.**

- Comparing only with the last value added:

  ```cpp
  std::vector<int> without_duplicates(const std::vector<int>& numbers) {
      std::vector<int> result;
      for (int number : numbers) {
          if (result.empty() || result.back() != number) {
              result.push_back(number);
          }
      }
      return result;
  }
  ```

      4 7 4 1 7 9

  That removes only duplicates that stand next to each other, such as the
  two 7s at the end. The second 4 and the second 7 come after a different
  number and stay. This version would work on a sorted vector, where
  equal values are neighbours. Chapter 16 shows how to sort.

- Removing elements from a vector while a range-based `for` goes over
  it. That is undefined behaviour. Build a new one.

Chapter 15 shows `std::set`, which is made for this.

## Challenge — Neighbours

**How to think about it.** For one square, look at rows `row - 1` to
`row + 1` and the same for columns. Squares at the edge have neighbours
outside the field, so check that each position is inside before reading
it.

```cpp
int count_mines(const std::vector<std::string>& field, int row, int column) {
    int rows = static_cast<int>(field.size());
    int columns = static_cast<int>(field[0].size());
    int count = 0;
    for (int r = row - 1; r <= row + 1; ++r) {
        for (int c = column - 1; c <= column + 1; ++c) {
            bool inside = r >= 0 && r < rows && c >= 0 && c < columns;
            if (inside && field[r][c] == '*') {
                ++count;
            }
        }
    }
    return count;
}
```

The loop also looks at the square itself. That does no harm, because the
function is only called for squares without a mine.

The field is a `std::vector<std::string>`. Each string is one row, and
`field[r][c]` is character `c` of row `r`, the same as for a vector of
vectors. Writing the rows as strings makes the field easy to read in
the source.

For the square in row 0, column 1, the nine positions checked are:

| | column 0 | column 1 | column 2 |
|---|---|---|---|
| row -1 | outside | outside | outside |
| row 0 | `*`, counted | itself | `.` |
| row 1 | `.` | `.` | `.` |

So that square gets 1. Three of the nine positions are outside and
skipped by `inside`.

**Common mistakes.**

- Using `std::size_t` for `row` and `column`. For the first row,
  `row - 1` becomes a huge number. This solution converts the sizes to
  `int` and calculates with those.
- Reading `field[r][c]` before testing `inside`. With `&&`, the order
  matters.
- Leaving out the test altogether. The middle of the field works, but
  the edge does not:

  ```cpp
  int count_mines(const std::vector<std::string>& field, int row, int column) {
      int count = 0;
      for (int r = row - 1; r <= row + 1; ++r) {
          for (int c = column - 1; c <= column + 1; ++c) {
              if (field[r][c] == '*') {
                  ++count;
              }
          }
      }
      return count;
  }
  ```

  `main` calls it for a square in the middle and for one on the top
  edge:

  ```cpp
  std::cout << count_mines(field, 1, 1) << "\n";
  std::cout << count_mines(field, 0, 1) << "\n";
  ```

  ```bash
  ./life-no-check
  ```

  Output:

      2
      /usr/include/c++/15/bits/stl_vector.h:1282: ... Assertion '__n < this->size()' failed.
      Aborted (core dumped)

  `count_mines(field, 0, 1)` reads row -1. The `int` -1 is converted to
  the unsigned position type and becomes a huge number. g++ 15 checks
  `[]` in unoptimised builds and stops. g++ 13 and 14 do not check, and
  the program reads whatever is in memory there. The 2 of the first
  call, which was correct, still appears: it ends with a newline, and on
  a terminal the output is passed on at every newline.
