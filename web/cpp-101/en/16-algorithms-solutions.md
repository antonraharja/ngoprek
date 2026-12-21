# 16. Algorithms and lambdas — Homework solutions

The solution files are in `exercises/16/homework/solutions/`.

## Problem 1 — Descending

**How to think about it.** Sort with the comparison turned around. The
library has a ready-made one, `std::greater()` from `<functional>`.

```cpp
std::ranges::sort(scores, std::greater());
for (int score : scores | std::views::take(3)) {
    std::cout << score << " ";
}
```

The lambda `[](int a, int b) { return a > b; }` does the same.
`take(3)` is also safe when there are fewer than three scores.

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
```

    true
    false
    false
    false

## Problem 3 — Replace the loops

```cpp
auto adults = std::ranges::count_if(ages, [](int age) { return age >= 18; });
int youngest = std::ranges::min(ages);
int sum = std::accumulate(ages.begin(), ages.end(), 0);
```

`adults` is `auto` because `count_if` returns a larger number type than
`int`.

**Common mistakes.**

- Calling `std::ranges::min` on an empty vector. That is undefined
  behaviour. The original loop had the same problem, with `ages[0]`.

## Challenge — Top words

**How to think about it.** Three steps you know: count with a map, copy
to a vector, sort with a lambda. The comparison has two levels. First by
count, highest first. Only if those are equal, by word.

```cpp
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

    the cat and the dog and the bird
    the 3
    and 2
    bird 1

`const auto&` as a parameter type lets the compiler work out the pair
type.

**Common mistakes.**

- `a.second >= b.second`. Two equal entries would each come before the
  other, which breaks the rules of `sort` and is undefined behaviour.
