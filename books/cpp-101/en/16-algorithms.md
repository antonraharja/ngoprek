# 16. Algorithms and lambdas

You can now write loops that search, count and find the largest value.
The standard library already has them, and sorting too, tested and
fast, in `<algorithm>`.

An **algorithm** here means a ready-made function that does a common
job on a whole range of elements: a vector, an array, a string. Using
one has two advantages over writing the loop yourself. The code says
what it does, `sort` or `count`, instead of how. And the loop inside has
been checked by many people for many years, so the mistakes from the
Chapter 14 homework, such as starting at 0 or reading outside the
vector, cannot happen.

The chapter shows many names, but three ideas are needed for the rest
of the book: calling an algorithm such as `sort`, `count` or `find`
instead of writing the loop, the iterator that `find` returns and that
must be compared with `end()` before it is used, and a lambda, with its
captures, to tell an algorithm how to compare or what to look for. Of
the views, `std::views::take` comes back in the Part 4 project and in the
Chapter 17 solutions. The tables are for looking things up later, not for
learning by heart. Three parts only add detail: the paragraph on why
`sort` needs a consistent comparison, the paragraph on capture-defaults
and the section "Views do their work late". They are marked; skip them
on a first reading if the chapter feels like a lot. The homework does
not need them.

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

`find` returns an iterator, not a number. `*found` and `scores.end()`
are explained in "Iterators in one minute" below; for now, read the
`if` as "if 88 was found, print it".

| Algorithm | Does |
|---|---|
| `std::ranges::sort(v)` | sorts in place |
| `std::ranges::min(v)`, `max(v)` | smallest, largest; `v` must not be empty |
| `std::ranges::count(v, x)` | how often `x` occurs |
| `std::ranges::find(v, x)` | where `x` is |
| `std::ranges::reverse(v)` | reverses in place |
| `std::accumulate(begin, end, 0)` | the sum, from `<numeric>` |

They work on vectors, arrays and strings alike.

The `ranges` in the names stands for the C++20 versions, which take the
whole container. Older code uses the versions without `ranges`, which
want both ends: `std::sort(v.begin(), v.end())`. They do the same job.
This book uses the `ranges` versions wherever they exist.
`std::accumulate` has no `ranges` version in C++20, so it is the one
algorithm in this chapter that still takes both ends.

"In place" means that `sort` changes the vector you give it. There is
no sorted copy; the original order is gone. If you still need it, copy
the vector first and sort the copy.

### How text is sorted

`sort` uses `<` to compare. For numbers, that is the order you expect.
For strings, it compares character by character, by their codes, as
the keys of a map in Chapter 15:

```cpp
std::vector<std::string> words = {"banana", "Zebra", "apple", "10", "9"};
std::ranges::sort(words);
for (const std::string& word : words) {
    std::cout << word << " ";
}
std::cout << "\n";

std::ranges::sort(words, std::ranges::greater());
for (const std::string& word : words) {
    std::cout << word << " ";
}
std::cout << "\n";
```

    10 9 Zebra apple banana
    banana apple Zebra 9 10

Digits come before capital letters, and capital letters before small
letters. So `"10"` comes before `"9"`, and `Zebra` before `apple`. The
second sort passes `std::ranges::greater()` from `<functional>`, a
ready-made comparison that means "larger first", and the order is
reversed.

### The start value of accumulate

`std::accumulate` is older and wants both ends of the range. The `0` is
the starting value and also sets the type: for `double`s, write `0.0`,
or the decimals are lost.

```cpp
std::vector<double> prices = {1.5, 2.25, 0.75};
std::cout << std::accumulate(prices.begin(), prices.end(), 0) << "\n";
std::cout << std::accumulate(prices.begin(), prices.end(), 0.0) << "\n";
```

    3
    4.5

With `0`, the sum is kept in an `int`. Each step adds a price and
stores the result in that `int`, so the decimals are cut off every
time: 0 + 1.5 gives 1, 1 + 2.25 gives 3, 3 + 0.75 gives 3. With `0.0`,
the sum is a `double`, and the result is the correct 4.5. The compiler
does not warn, because each conversion is allowed.

## Iterators in one minute

`find` does not return a position. It returns an **iterator**, a value
that points at an element. `*found` is the element itself.

`scores.begin()` points at the first element and `scores.end()` points
**one past the last**. When `find` finds nothing, it returns `end()`. So
compare with `end()` first, and only then use `*`.

```cpp
std::vector<int> scores = {72, 95, 58, 88};

auto first = scores.begin();
std::cout << "first: " << *first << "\n";
++first;
std::cout << "next: " << *first << "\n";

auto found = std::ranges::find(scores, 58);
if (found != scores.end()) {
    std::cout << "58 is at position " << found - scores.begin() << "\n";
}

auto missing = std::ranges::find(scores, 100);
std::cout << "100 found: " << std::boolalpha << (missing != scores.end()) << "\n";

auto best = std::ranges::max_element(scores);
std::cout << "best " << *best << " at position " << best - scores.begin() << "\n";
```

    first: 72
    next: 95
    58 is at position 2
    100 found: false
    best 95 at position 1

An iterator for a vector works like a finger on one element. `*first`
reads the element under the finger. `++first` moves the finger to the
next one. Subtracting `scores.begin()` gives the distance from the
start, which is the position: `found - scores.begin()` is 2, because
58 is the third element.

`end()` points to no element at all. It marks the place where the range
stops. A loop from `begin()` to `end()` visits every element, and a
search that reaches `end()` has found nothing. That is why every
search result must be compared with `end()` before the `*`: `*end()` is
undefined behaviour, as `scores[3]` was in Chapter 14.

`std::ranges::max` returns the largest value. `std::ranges::max_element`
returns an iterator to it, so you also learn where it is. The same pair
exists for the smallest: `min` and `min_element`.

Chapter 14 used `queue.begin() + 2` for `insert` and `erase`. That is
the same idea: an iterator two elements after the first.

## Lambdas

What if you want to sort names by length? You have to tell `sort` how to
compare. You do that by passing it a function, and a **lambda** is a
function written right where you need it:

```cpp
std::vector<std::string> names = {"Keiko", "Al", "Sari", "Budiman"};

std::ranges::sort(names, [](const std::string& a, const std::string& b) {
    return a.size() < b.size();
});
for (const std::string& name : names) {
    std::cout << name << " ";
}
std::cout << "\n";
```

    Al Sari Keiko Budiman

The parts are:

```cpp
[captures](parameters) { body }
```

A lambda is a value, so it can be stored in a variable and called like
any function:

```cpp
auto square = [](int n) { return n * n; };
auto greet = [](std::string_view name) { std::cout << "Hello, " << name << "\n"; };

std::cout << square(7) << "\n";
greet("Keiko");
greet("Arif");
```

    49
    Hello, Keiko
    Hello, Arif

The variable needs `auto`, because each lambda has its own type, which
has no name you could write. The return type is worked out from the
`return` in the body: `n * n` is an `int`, so `square` returns an
`int`. `greet` has no `return` and returns nothing. Its parameter is a
`std::string_view` from Chapter 13, which reads quoted text without
copying it.

For sorting, the function answers: should `a` come before `b`? Use `<`
or `>`, never `<=`, because two equal values do not come before each
other.

*Detail; you can skip this paragraph on a first reading.* `sort` calls
the lambda many times, each time with two elements, and
moves them according to the answer. It relies on the answers being
consistent. If `a` comes before `b`, then `b` must not come before `a`.
With `<=`, two equal names would each come before the other. That is
undefined behaviour: `sort` may produce a wrong order, or even read
outside the vector. The rule is
simple: the comparison must be false for two equal values.

In the example, all names have different lengths. When two names have
the same length, the lambda says neither comes first, and `sort` may
put them in either order. `std::ranges::stable_sort` keeps equal
elements in their original order, if you need that.

### Captures

The square brackets list variables from outside that the lambda may
use. `names` is the sorted vector from above:

```cpp
std::size_t limit = 4;
auto is_long = [limit](const std::string& name) { return name.size() > limit; };

std::cout << std::ranges::count_if(names, is_long) << " long names\n";
std::erase_if(names, is_long);
std::cout << names.size() << " names left\n";
```

    2 long names
    2 names left

`[limit]` copies the variable into the lambda. `[&limit]` would give it
a reference, so it could change the original.

A lambda only sees the variables it captures. Forget the capture, and
the compiler says so. From `exercises/16/09-not-captured.cpp`:

```cpp
int limit = 5;
auto above = [](int n) { return n > limit; };
```

The first lines of the message (shortened):

    exercises/16/09-not-captured.cpp: In lambda function:
    exercises/16/09-not-captured.cpp:14:41: error: ‘limit’ is not captured
       14 |     auto above = [](int n) { return n > limit; };
          |                                         ^~~~~
    exercises/16/09-not-captured.cpp:14:19: note: the lambda has no capture-default
       14 |     auto above = [](int n) { return n > limit; };
          |                   ^
    exercises/16/09-not-captured.cpp:13:9: note: ‘int limit’ declared here
       13 |     int limit = 5;
          |         ^~~~~

*Detail; you can skip this paragraph on a first reading.* The note says
the lambda has no "capture-default". That is `[=]`,
which copies every variable the body uses, or `[&]`, which takes a
reference to every one. They are short, but they hide which variables
the lambda depends on. This book names each capture.

A copy is made when the lambda is created, not when it is called. A
reference follows the variable:

```cpp
std::vector<int> numbers = {3, 8, 1, 9, 4};

int limit = 5;
auto above = [limit](int n) { return n > limit; };
limit = 0;
std::cout << "above: " << std::ranges::count_if(numbers, above) << "\n";

int calls = 0;
std::ranges::sort(numbers, [&calls](int a, int b) {
    ++calls;
    return a < b;
});
std::cout << "sorted with " << calls << " comparisons\n";
```

    above: 2
    sorted with 9 comparisons

`limit` is set to 0 after the lambda is created, but `above` still uses
its own copy, 5, so it counts 8 and 9. `calls` is captured by
reference, so each `++calls` inside the lambda changes the variable in
`main`, and afterwards it holds the number of comparisons `sort` made.
That number depends on the library and on the order of the elements.

| Capture | The lambda gets | Use it when |
|---|---|---|
| `[]` | nothing from outside | the parameters are enough |
| `[limit]` | a copy, made at creation | it only reads the value |
| `[&calls]` | a reference | it must change the variable |

### Algorithms that take a condition

Many algorithms have a version ending in `_if` that takes a condition:
`count_if`, `find_if`. `std::ranges::any_of`, `all_of` and `none_of`
answer yes or no. `std::erase_if` removes all elements that match.

```cpp
std::vector<int> temperatures = {29, 31, 34, 30, 36, 28};
auto is_hot = [](int t) { return t >= 33; };

std::cout << std::boolalpha;
std::cout << "any hot day: " << std::ranges::any_of(temperatures, is_hot) << "\n";
std::cout << "all hot: " << std::ranges::all_of(temperatures, is_hot) << "\n";
std::cout << "none below 20: "
          << std::ranges::none_of(temperatures, [](int t) { return t < 20; }) << "\n";
std::cout << "hot days: " << std::ranges::count_if(temperatures, is_hot) << "\n";

auto first_hot = std::ranges::find_if(temperatures, is_hot);
if (first_hot != temperatures.end()) {
    std::cout << "first hot day: day " << first_hot - temperatures.begin() + 1 << "\n";
}

std::erase_if(temperatures, is_hot);
for (int t : temperatures) {
    std::cout << t << " ";
}
std::cout << "\n";
```

    any hot day: true
    all hot: false
    none below 20: true
    hot days: 2
    first hot day: day 3
    29 31 30 28

A condition is a lambda that takes one element and returns a `bool`.
`is_hot` is stored once and used by four algorithms. `find_if` returns
an iterator, like `find`, so the position comes from subtracting
`begin()`. Day 3 is position 2, plus one for people who count from 1.

`std::erase_if` changes the vector, like `sort`. It is the safe way to
remove elements that match a condition. Chapter 14 warned against
removing elements inside a range-based `for`; `erase_if` does the job
correctly in one call.

## Views

A **view** looks at a range in a different way without copying it. Views
are connected with `|`, like commands in a pipeline:

```cpp
std::vector<int> numbers = {1, 2, 3, 4, 5, 6};

auto is_even = [](int n) { return n % 2 == 0; };
auto square = [](int n) { return n * n; };

for (int n : numbers | std::views::filter(is_even) | std::views::transform(square)) {
    std::cout << n << " ";
}
std::cout << "\n";

for (int n : numbers | std::views::reverse | std::views::take(3)) {
    std::cout << n << " ";
}
std::cout << "\n";
```

    4 16 36
    6 5 4

Read it from left to right: the numbers, only the even ones, squared.
They come from `<ranges>` and are new in C++20.

| View | Gives |
|---|---|
| `std::views::filter(f)` | only the elements for which `f` is true |
| `std::views::transform(f)` | `f` applied to each element |
| `std::views::reverse` | the elements from last to first |
| `std::views::take(n)` | the first `n` elements, or fewer |

A view does not own the elements. It looks at the vector, like a
`std::string_view` looks at a string. The vector must exist as long as
the view is used. In a `for` over a view of a local vector, as here,
that is always the case.

`std::views::reverse` is also the easy answer to the counting-down
problem of Chapter 14: `for (int n : numbers | std::views::reverse)`
goes from the last element to the first, with no index to get wrong.

### Views do their work late

*Detail; you can skip this section on a first reading.*

A view does not do its work when it is created. It waits until a loop
asks for the next element, and then does just enough to deliver it.
This program prints a line each time the filter tests a number:

```cpp
std::vector<int> numbers = {1, 2, 3, 4, 5, 6};

auto is_even = [](int n) {
    std::cout << "  test " << n << "\n";
    return n % 2 == 0;
};

auto evens = numbers | std::views::filter(is_even);
std::cout << "view created\n";
for (int n : evens | std::views::take(2)) {
    std::cout << "got " << n << "\n";
}
```

    view created
      test 1
      test 2
    got 2
      test 3
      test 4
    got 4
      test 5
      test 6

`view created` comes first: creating `evens` tested nothing. Then each
round of the loop asks for one element, and the filter tests numbers
until it finds an even one. After the second even number, the loop
moves on once more, which makes the filter test 5 and 6, and then
`take` reports that it has delivered two. No new vector of even numbers
is ever built.

## Loop or algorithm?

If the name of an algorithm describes what you want, use it. `sort` and
`count_if` tell the reader more than a loop does. If you need three
lambdas to avoid a simple loop, write the loop.

| Task | Loop | Algorithm |
|---|---|---|
| sum of the elements | four lines | `std::accumulate` |
| is any element negative | loop with `break` | `std::ranges::any_of` |
| sort | many lines, easy to get wrong | `std::ranges::sort` |
| print with commas between | short and clear | no good fit |
| several results in one pass | one loop | one algorithm per result |

The last row matters. Highest, lowest and sum with three algorithms go
over the vector three times. For a few thousand elements that makes no
difference, and the three lines are easier to read. If it ever does
matter, one loop can do all three.

::: try-this
In `exercises/16/02-lambdas.cpp`, sort the names alphabetically from Z
to A.
:::

::: try-this
In `exercises/16/08-captures.cpp`, change `[limit]` to `[&limit]` and
run it again. Why is the count different? Then sort 50 numbers instead
of five: start with an empty `numbers`, fill it with a loop that calls
`numbers.push_back(50 - i)` for `i` from 0 to 49, and see how many
comparisons are made.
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
