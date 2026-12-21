# 21. Pointers and lifetime — Homework solutions

The solution files are in `exercises/21/homework/solutions/`.

## Problem 1 — Trace it

```cpp
int a = 1;
int b = 2;
int* p = &a;
int* q = &b;

*p = *q + 10;  // a = 12
q = p;         // q now points at a as well
*q = *q + 1;   // a = 13
b = 5;         // nobody points at b any more
```

    13 5 13 13

**Common mistakes.**

- Mixing up `q = p` and `*q = *p`. The first changes where `q` points.
  The second changes the value of the variable it points at.

## Problem 2 — Longest word

**How to think about it.** The "largest" pattern. Before the first word
there is no best one yet, and `nullptr` says exactly that. It is also
the right answer for an empty list.

```cpp
const std::string* longest(const std::vector<std::string>& words) {
    const std::string* best = nullptr;
    for (const std::string& word : words) {
        if (best == nullptr || word.size() > best->size()) {
            best = &word;
        }
    }
    return best;
}
```

**Common mistakes.**

- `for (std::string word : words)`, without `&`. Then `word` is a copy
  that disappears after each round, and `&word` dangles.

## Problem 3 — Dangling

**How to think about it.** A vector keeps its elements side by side.
When it is full, it gets a larger piece of memory, moves everything
there, and releases the old one. `first` still holds the old address.

Take the address after the vector has stopped growing:

```cpp
std::vector<int> numbers = {1, 2, 3};

for (int i = 0; i < 100; ++i) {
    numbers.push_back(i);
}

int* first = &numbers[0];
std::cout << numbers.size() << (first == &numbers[0] ? " same" : " moved") << "\n";
```

Other good answers: remember the position, 0, in place of an address, or
call `numbers.reserve(200)` first, which asks for enough room at once.

## Challenge — Timer

**How to think about it.** The constructor runs at the definition and
the destructor at the closing brace. That is precisely the period to
measure.

```cpp
class Timer {
public:
    explicit Timer(std::string label) : label_(std::move(label)) {}

    ~Timer() {
        std::chrono::duration<double, std::milli> passed =
            std::chrono::steady_clock::now() - start_;
        std::cout << label_ << ": " << passed.count() << " ms\n";
    }

private:
    std::string label_;
    std::chrono::steady_clock::time_point start_ = std::chrono::steady_clock::now();
};
```

`start_` is set by its default value when the object is created. Put a
`Timer` in any block to measure that block. Your numbers depend on your
computer.
