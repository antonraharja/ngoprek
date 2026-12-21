# 14. Vectors — Homework solutions

The solution files are in `exercises/14/homework/solutions/`.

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

**Common mistakes.**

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
```

    one two three
    three two one

**Common mistakes.**

- `for (std::size_t i = words.size() - 1; i >= 0; --i)`. An unsigned
  number is always at least 0, so the loop never ends properly. g++
  warns about it with `-Wextra`. Count from `size()` to 1 and use
  `i - 1`.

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

**Common mistakes.**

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

**Common mistakes.**

- Using `std::size_t` for `row` and `column`. For the first row,
  `row - 1` becomes a huge number. This solution converts the sizes to
  `int` and calculates with those.
- Reading `field[r][c]` before testing `inside`. With `&&`, the order
  matters.
