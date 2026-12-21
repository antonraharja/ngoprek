# 21. Pointers and lifetime — Homework solutions

The solution files are in `exercises/21/homework/solutions/`.

## Problem 1 — Trace it

**How to think about it.** Keep two kinds of boxes apart: the `int`
variables, which hold numbers, and the pointers, which hold arrows. For
each line, ask whether it changes a number or an arrow. A line that
starts with `*` changes a number at the end of an arrow. A line with a
pointer name on the left and no `*` moves an arrow.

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

The state after each line:

| Line | `a` | `b` | `p` points at | `q` points at |
|---|---|---|---|---|
| start | 1 | 2 | `a` | `b` |
| `*p = *q + 10;` | 12 | 2 | `a` | `b` |
| `q = p;` | 12 | 2 | `a` | `a` |
| `*q = *q + 1;` | 13 | 2 | `a` | `a` |
| `b = 5;` | 13 | 5 | `a` | `a` |

    13 5 13 13

After `q = p`, both pointers lead to `a`. `*p` and `*q` are then two
names for the same `int`, so they print the same number. `b` is changed
last, and no pointer leads to it any more, so only the second number
shows it.

**Common mistakes.**

- Mixing up `q = p` and `*q = *p`. The first changes where `q` points.
  The second changes the value of the variable it points at. If the line
  `q = p;` had been `*q = *p;`, then `b` would become 12, and `q` would still
  point at `b`.
- Thinking that `b = 5` changes `*q`. It did before `q = p`, but not
  after.

## Problem 2 — Longest word

**How to think about it.** The "largest" pattern. Before the first word
there is no best one yet, and `nullptr` says exactly that. It is also
the right answer for an empty list.

Each round asks one question: is there no best word yet, or is this
word longer than the best so far? In both cases this word becomes the
best. The order of the two tests matters. `best->size()` must only run
when `best` is not `nullptr`, and `||` stops after the first test if it
is already true.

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

int main() {
    std::vector<std::string> words = {"tea", "pineapple", "rice"};
    if (const std::string* word = longest(words)) {
        std::cout << *word << "\n";
    }
    if (longest({}) == nullptr) {
        std::cout << "no words\n";
    }
```

    pineapple
    no words

The function returns `const std::string*`, a pointer through which the
caller can read the word but not change it. It has to be `const`: the
vector came in as `const std::vector<std::string>&`, so its elements are
`const` too, and the compiler does not let you make a changeable pointer
to them.

The pointer points into the caller's vector. It is valid as long as
that vector exists and does not change. In `main`, the call
`longest({})` passes a temporary empty vector. That is fine here,
because the function returns `nullptr`, which points at nothing. A
pointer into a temporary vector would dangle at the end of the
statement.

### A wrong attempt

This version leaves out the `&` in the loop:

```cpp
const std::string* longest(const std::vector<std::string>& words) {
    const std::string* best = nullptr;
    for (std::string word : words) {  // a copy of each word
        if (best == nullptr || word.size() > best->size()) {
            best = &word;
        }
    }
    return best;
}
```

    rice

It compiles without a warning, and with g++ 15 it prints the wrong
word. With g++ 13 the result changes between runs: sometimes `rice`,
sometimes an empty-looking line of leftover bytes. `word` is
a copy that lives for one round of the loop. All three copies are made
in the same place, so `best` holds the same address in every round.
From the second round on, `best->size()` is the size of the current
copy, and a word is never longer than itself. At the end `best`
points at the place where the last copy, `rice`, used to be. That
copy has already been destroyed, so this is undefined behaviour.
Which bytes are left in that place depends on the compiler, its
library and the run, which is why the output is not the same
everywhere. The program could also crash.

**Common mistakes.**

- `for (std::string word : words)`, without `&`, as above.
- `word.size() > best->size()` without the test for `nullptr` first.
  The first round dereferences `nullptr`.
- `>=` instead of `>`. Then, of two words of the same length, the last
  one wins. That is not wrong, but it is a different answer: the
  solution keeps the first of them, as the "largest" pattern does.

## Problem 3 — Dangling

**How to think about it.** A vector keeps its elements side by side.
When it is full, it gets a larger piece of memory, moves everything
there, and releases the old one. `first` still holds the old address.

The starter prints:

    103 moved

Three elements at the start, 100 more, so 103. The chapter's
`exercises/21/11-grow.cpp` showed that the elements move several times
on the way. `first` was taken before the first move, so it points at
memory the vector has given back. The program only compares the
address, it does not read through `first`. Reading `*first` there would
be undefined behaviour.

Take the address after the vector has stopped growing:

```cpp
std::vector<int> numbers = {1, 2, 3};

for (int i = 0; i < 100; ++i) {
    numbers.push_back(i);
}

int* first = &numbers[0];
std::cout << numbers.size() << (first == &numbers[0] ? " same" : " moved") << "\n";
```

    103 same

Other good answers:

| Fix | How it works | Weak point |
|---|---|---|
| take the address after the loop | no growing after that | none here |
| remember the position, 0 | `numbers[0]` is always the first element | none |
| `numbers.reserve(200)` first | the vector gets room for 200 at once and does not move | breaks if someone later adds more than 200 |

**Common mistakes.**

- Calling `numbers.reserve(103)` after taking the address. Reserving
  more room is itself a move.
- Using `numbers.capacity()` to predict when a move happens. The steps
  are chosen by the library and differ between compilers.

## Challenge — Timer

**How to think about it.** The constructor runs at the definition and
the destructor at the closing brace. That is precisely the period to
measure.

The class needs two members: the label to print, and the moment of
creation. `std::chrono::steady_clock::now()` returns that moment. The
destructor asks for the time again and subtracts. The difference is a
duration. Storing it in `std::chrono::duration<double, std::milli>`
converts it to milliseconds with decimals, and `count()` returns the
number.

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

int main() {
    Timer timer("sum");
    long long sum = 0;
    for (int i = 0; i < 100'000'000; ++i) {
        sum += i % 7;
    }
    std::cout << sum << "\n";
```

    299999995
    sum: 196.978 ms

`start_` is set by its default value when the object is created. Put a
`Timer` in any block to measure that block. Your numbers depend on your
computer.

The sum comes first in the output, because the destructor of `timer`
runs at the closing brace of `main`, after the last `std::cout` line in
the body. Use `steady_clock` and not `system_clock` for measuring:
`system_clock` follows the wall clock, which the system may set forward
or back while your program runs.

### A wrong attempt

```cpp
int main() {
    Timer("sum");  // no name: the timer ends at the semicolon
    long long sum = 0;
    for (int i = 0; i < 100'000'000; ++i) {
        sum += i % 7;
    }
    std::cout << sum << "\n";
```

    sum: 7.1e-05 ms
    299999995

`Timer("sum");` has no variable name. It creates a temporary object,
which is destroyed at the end of the statement, before the loop starts.
The time printed is the time between the constructor and the
destructor of that temporary, with nothing in between. Chapter 23's
homework has the same trap.

**Common mistakes.**

- An unnamed timer, as above.
- Storing `start_` as an `int` or `double`. `now()` returns a
  `time_point`, and only the difference of two of them is a duration.
- Compiling with `-O2` and getting a time near 0. The compiler may
  compute the whole loop in advance. Measure with the options you will
  use, and print the result, so that the work cannot be left out.
