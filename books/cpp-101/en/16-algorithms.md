# 16. Algorithms and lambdas

You can now write loops that sort, search and count. The standard
library already has them, tested and fast, in `<algorithm>`.

## Common algorithms

```cpp
std::vector<int> scores = {72, 95, 58, 88, 95};

std::ranges::sort(scores);
for (int score : scores) {
    std::cout << score << " ";
}
std::cout << "\n";

std::cout << "highest: " << std::ranges::max(scores) << "\n";
std::cout << "95 appears " << std::ranges::count(scores, 95) << " times\n";
std::cout << "sum: " << std::accumulate(scores.begin(), scores.end(), 0) << "\n";

auto found = std::ranges::find(scores, 88);
if (found != scores.end()) {
    std::cout << "found " << *found << "\n";
}
```

    58 72 88 95 95
    highest: 95
    95 appears 2 times
    sum: 408
    found 88

| Algorithm | Does |
|---|---|
| `std::ranges::sort(v)` | sorts in place |
| `std::ranges::min(v)`, `max(v)` | smallest, largest; `v` must not be empty |
| `std::ranges::count(v, x)` | how often `x` occurs |
| `std::ranges::find(v, x)` | where `x` is |
| `std::ranges::reverse(v)` | reverses in place |
| `std::accumulate(begin, end, 0)` | the sum, from `<numeric>` |

They work on vectors, arrays and strings alike.

## Iterators in one minute

`find` does not return a position. It returns an **iterator**, a value
that points at an element. `*found` is the element itself.

`scores.begin()` points at the first element and `scores.end()` points
**one past the last**. When `find` finds nothing, it returns `end()`. So
compare with `end()` first, and only then use `*`.

`std::accumulate` is older and wants both ends of the range. The `0` is
the starting value and also sets the type: for `double`s, write `0.0`,
or the decimals are lost.

## Lambdas

What if you want to sort names by length? You have to tell `sort` how to
compare. You do that by passing it a function, and a **lambda** is a
function written right where you need it:

```cpp
std::ranges::sort(names, [](const std::string& a, const std::string& b) {
    return a.size() < b.size();
});
```

The parts are:

```cpp
[captures](parameters) { body }
```

For sorting, the function answers: should `a` come before `b`? Use `<`
or `>`, never `<=`, because two equal values do not come before each
other.

The square brackets list variables from outside that the lambda may
use:

```cpp
std::size_t limit = 4;
auto is_long = [limit](const std::string& name) { return name.size() > limit; };

std::cout << std::ranges::count_if(names, is_long) << " long names\n";
std::erase_if(names, is_long);
std::cout << names.size() << " names left\n";
```

    Al Sari Keiko Budiman
    2 long names
    2 names left

`[limit]` copies the variable into the lambda. `[&limit]` would give it
a reference, so it could change the original. A lambda can be stored in
an `auto` variable and used several times.

Many algorithms have a version ending in `_if` that takes a condition:
`count_if`, `find_if`. `std::ranges::any_of`, `all_of` and `none_of`
answer yes or no. `std::erase_if` removes all elements that match.

## Views

A **view** looks at a range in a different way without copying it. Views
are connected with `|`, like commands in a pipeline:

```cpp
auto is_even = [](int n) { return n % 2 == 0; };
auto square = [](int n) { return n * n; };

for (int n : numbers | std::views::filter(is_even) | std::views::transform(square)) {
    std::cout << n << " ";
}
std::cout << "\n";

for (int n : numbers | std::views::reverse | std::views::take(3)) {
    std::cout << n << " ";
}
```

    4 16 36
    6 5 4

Read it from left to right: the numbers, only the even ones, squared.
They come from `<ranges>` and are new in C++20.

## Loop or algorithm?

If the name of an algorithm describes what you want, use it. `sort` and
`count_if` tell the reader more than a loop does. If you need three
lambdas to avoid a simple loop, write the loop.

::: try-this
In `exercises/16/02-lambdas.cpp`, sort the names alphabetically from Z
to A.
:::

## Homework

::: homework
### Problem 1 — Descending

Open `exercises/16/homework/01-descending.cpp`. Sort the scores from
high to low and print the best three.

### Problem 2 — Checks

Open `exercises/16/homework/02-checks.cpp`. A strong password has at
least 8 characters, at least one digit, and no spaces. Use `any_of` and
`none_of`.

### Problem 3 — Replace the loops

Open `exercises/16/homework/03-replace-loops.cpp`. Replace each of the
three loops with one algorithm. The output must stay the same.

### Challenge — Top words

Open `exercises/16/homework/04-top-words.cpp`. Read words until the
input ends. Print the three most frequent ones with their counts. Words
with the same count go in alphabetical order. A map cannot be sorted by
value, so copy its entries into a
`std::vector<std::pair<std::string, int>>` first.
:::

Stuck or finished? Open the
[homework solutions page](16-algorithms-solutions.html).
