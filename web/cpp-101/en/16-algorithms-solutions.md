# 16. Algorithms and lambdas — Homework solutions

The solution files are in `exercises/16/homework/solutions/`. Files with
`wrong`, `digit-codes` or `min-element` in the name are the mistakes
this page discusses. `04-top-words-stable.cpp` is a second correct
answer to the challenge.

## Problem 1 — Descending

**How to think about it.** Sort with the comparison turned around. The
library has a ready-made one, `std::ranges::greater()` from
`<functional>`, the same as in the chapter.

```cpp
std::vector<int> scores = {72, 95, 58, 88, 61};

std::ranges::sort(scores, std::ranges::greater());
for (int score : scores | std::views::take(3)) {
    std::cout << score << " ";
}
```

    95 88 72

The lambda `[](int a, int b) { return a > b; }` does the same.
`take(3)` is also safe when there are fewer than three scores.

The task has two steps: put the best first, then stop after three. Each
step is one line. `sort` with `std::ranges::greater()` answers "should
`a` come before `b`?" with "yes, if `a` is greater", so the largest
score ends up at position 0. `take(3)` then shows only the first three,
without changing or copying the vector.

**Common mistakes.**

- Sorting the normal way and taking three:

  ```cpp
  std::ranges::sort(scores);
  for (int score : scores | std::views::take(3)) {
      std::cout << score << " ";
  }
  ```

      58 61 72

  These are the three lowest scores. A normal sort puts the smallest
  first. Either sort with `std::ranges::greater()`, or keep the normal
  sort and take the last three with
  `std::views::reverse | std::views::take(3)`.

- `std::ranges::reverse` after a normal sort. It works, but it goes
  over the vector a second time to do what the comparison could have
  done in the first place.
- Printing `scores[0]`, `scores[1]` and `scores[2]`. That reads outside
  the vector when there are fewer than three scores. `take` stops at
  the end.

## Problem 2 — Checks

**How to think about it.** Three conditions joined with `&&`. The two
about characters are questions about *any* and *none*. Named lambdas
make the last line readable.

```cpp
bool is_strong(const std::string& password) {
    auto is_digit = [](char c) { return c >= '0' && c <= '9'; };
    auto is_space = [](char c) { return c == ' '; };

    return password.size() >= 8 && std::ranges::any_of(password, is_digit) &&
           std::ranges::none_of(password, is_space);
}

int main() {
    std::cout << std::boolalpha;
    std::cout << is_strong("dragon77") << "\n";
    std::cout << is_strong("dragonfly") << "\n";
    std::cout << is_strong("dragon 77") << "\n";
    std::cout << is_strong("d7") << "\n";
    return 0;
}
```

    true
    false
    false
    false

Each test answers one requirement, in the order the task lists them.
`&&` stops at the first `false`: for `d7`, the length test fails, and
the two character tests are not even run.

`c >= '0' && c <= '9'` works because the digit characters have codes
that follow each other: `'0'` is 48, `'1'` is 49, up to `'9'` at 57. The
standard library also has `std::isdigit` in `<cctype>`, which does the
same test.

**Common mistakes.**

- Comparing with the numbers 0 and 9 instead of the characters:

  ```cpp
  bool has_digit(const std::string& password) {
      return std::ranges::any_of(password, [](char c) { return c >= 0 && c <= 9; });
  }

  int main() {
      std::cout << std::boolalpha;
      std::cout << has_digit("dragon77") << "\n";
      std::cout << "'7' has the code " << static_cast<int>('7') << "\n";
  ```

      false
      '7' has the code 55

  `'7'` is a character with the code 55. `c <= 9` asks whether the code
  is at most 9, which is true only for some invisible control
  characters. The compiler cannot know that you meant `'9'`, so there is
  no warning. Write characters in single quotes.

- `std::ranges::all_of(password, is_space) == false` for "no spaces".
  That is true when at least one character is not a space, which is a
  different question. `none_of` says exactly what is meant.

## Problem 3 — Replace the loops

**How to think about it.** Name what each loop does. The first counts
the elements that match a condition: `count_if`. The second finds the
smallest: `min`. The third adds them up: `accumulate`. Each name is an
algorithm.

```cpp
std::vector<int> ages = {15, 12, 18, 21, 9};

auto adults = std::ranges::count_if(ages, [](int age) { return age >= 18; });
int youngest = std::ranges::min(ages);
int sum = std::accumulate(ages.begin(), ages.end(), 0);

std::cout << adults << " " << youngest << " " << sum << "\n";
```

    2 9 75

`adults` is `auto` because `count_if` returns a larger number type than
`int`.

The original had sixteen lines for the three results. The solution
has three, and each one says in its first word what it calculates.

`accumulate` with `0` is correct here, because the ages are `int`s. For
a vector of `double`s it would need `0.0`, as
`exercises/16/05-accumulate-type.cpp` in the chapter shows.

**Common mistakes.**

- Calling `std::ranges::min` on an empty vector. That is undefined
  behaviour. The original loop had the same problem, with `ages[0]`.
- Using `min_element` and storing the result in an `int`:

      exercises/16/homework/solutions/03-replace-min-element.cpp: In function ‘int main()’:
      exercises/16/homework/solutions/03-replace-min-element.cpp:14:44: error: cannot convert ‘std::ranges::borrowed_iterator_t<std::vector<int>&>’ to ‘int’ in initialization
         14 |     int youngest = std::ranges::min_element(ages);
            |                    ~~~~~~~~~~~~~~~~~~~~~~~~^~~~~~
            |                                            |
            |                                            std::ranges::borrowed_iterator_t<std::vector<int>&>

  `min_element` returns an iterator, not a value. The long type name in
  the message, `borrowed_iterator_t`, is the kind of iterator the
  `ranges` algorithms return. Either use `std::ranges::min`, which
  returns the value, or write `*std::ranges::min_element(ages)` to read
  the element the iterator points at.

## Challenge — Top words

**How to think about it.** Three steps you know: count with a map, copy
to a vector, sort with a lambda. The comparison has two levels. First by
count, highest first. Only if those are equal, by word.

```cpp
std::map<std::string, int> counts;
std::string word;
while (std::cin >> word) {
    ++counts[word];
}

std::vector<std::pair<std::string, int>> entries(counts.begin(), counts.end());
std::ranges::sort(entries, [](const auto& a, const auto& b) {
    if (a.second != b.second) {
        return a.second > b.second;
    }
    return a.first < b.first;
});

for (const auto& [text, count] : entries | std::views::take(3)) {
    std::cout << text << " " << count << "\n";
}
```

Type the line, then press Ctrl + D on an empty line.

Input:

```text
the cat and the dog and the bird
```

Output:

    the cat and the dog and the bird
    the 3
    and 2
    bird 1

The lambda's parameters are new: `const auto&` as a parameter type
lets the compiler work out the type from what `sort` passes in, here
`std::pair<std::string, int>`. Writing
`const std::pair<std::string, int>& a` would do the same, at more
length. Chapter 26 explains how such a lambda works.

Why the copy into a vector? A map is always sorted by key, and that
order cannot be changed. A vector can be sorted in any order you like.
`std::vector<std::pair<std::string, int>> entries(counts.begin(),
counts.end());` creates the vector from all entries of the map, in the
same way as the set from a vector in Chapter 15.

The comparison for two entries, in words: if the counts differ, the
larger count comes first. If they are equal, the word that comes first
in the alphabet comes first. `bird`, `cat` and `dog` all have the
count 1, so among them `bird` wins, and it is the third line.

There is a shorter way. The entries come out of the map already sorted
by word. `std::ranges::stable_sort` keeps equal elements in the order
they had, so sorting by count alone leaves words with the same count in
alphabetical order:

```cpp
std::ranges::stable_sort(entries, [](const auto& a, const auto& b) {
    return a.second > b.second;
});
```

Input:

```text
the cat and the dog and the bird
```

Output:

    the cat and the dog and the bird
    the 3
    and 2
    bird 1

Both are correct. The first states the rule for ties in the code. The
second relies on where the entries came from, which a reader has to
know. For that reason, the first is easier to check.

**Common mistakes.**

- `a.second >= b.second`. Two equal entries would each come before the
  other. `sort` needs a comparison that is false for two equal values;
  breaking that rule is undefined behaviour, so `sort` may produce a
  wrong order, or even read outside the vector.
- Sorting by count alone with `sort` instead of `stable_sort`. Then the
  order of `bird`, `cat` and `dog` is not defined. It may happen to be
  alphabetical with one input and not with another.
- Using `take(3)` and expecting three lines. With only two different
  words in the input, there are only two lines. That is correct, and
  `take` handles it.
