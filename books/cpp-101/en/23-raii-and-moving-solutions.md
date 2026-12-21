# 23. Cleaning up, copying and moving — Homework solutions

The solution files are in `exercises/23/homework/solutions/`. Problem 1
needs no new code.

## Problem 1 — Copy or move?

    1
    copy
    2
    move
    3
    copy
    4
    move
    5
    6

1. A new object from an existing one: a copy.
2. The same with `std::move`: a move.
3. The parameter is a new object: a copy.
4. With `std::move`: a move.
5. A reference creates no new object: nothing.
6. The temporary object is created directly as the parameter: nothing.

Step 5 is the reason why large values are passed as `const` references.

## Problem 2 — Indentation guard

**How to think about it.** Constructor and destructor are each other's
opposite. The blocks in `main` then show the structure of the output.

```cpp
class Indent {
public:
    Indent() { ++depth; }
    ~Indent() { --depth; }
    Indent(const Indent&) = delete;
    Indent& operator=(const Indent&) = delete;
};

int main() {
    line("shopping");
    Indent list;
    line("fruit");
    {
        Indent fruit;
        line("apples");
    }
    line("bread");
```

**Common mistakes.**

- `Indent();` without a name. That creates a temporary object, which is
  destroyed at once, so the next line is not indented.

## Problem 3 — Rule of zero

**How to think about it.** The vector already does what the destructor
did. It knows its size and copies itself correctly. What remains is what
the class is really about.

```cpp
class Scores {
public:
    explicit Scores(std::size_t count) : data_(count) {}

    void set(std::size_t index, int value) { data_.at(index) = value; }
    int best() const { return std::ranges::max(data_); }

private:
    std::vector<int> data_;
};
```

```cpp
Scores today(3);
today.set(1, 42);

Scores copy = today;
copy.set(2, 99);
std::cout << today.best() << " " << copy.best() << "\n";
```

    42 99

If the original class allowed copying, both objects would point at the
same memory, and both destructors would release it.

## Challenge — Undo

**How to think about it.** The simplest way to undo is to remember how
it was. Before each change, save a copy of the text. Undo takes the
last one back. Last in, first out: that is a **stack**, and a vector
with `push_back` and `pop_back` is one.

```cpp
class Editor {
public:
    void type(const std::string& text) {
        history_.push_back(text_);
        text_ += text;
    }

    bool undo() {
        if (history_.empty()) {
            return false;
        }
        text_ = std::move(history_.back());
        history_.pop_back();
        return true;
    }

    const std::string& text() const { return text_; }

private:
    std::string text_;
    std::vector<std::string> history_;
};
```

    Hello, world!!!
    [Hello, world]
    [Hello]
    []

The old text in `history_` is about to be removed, so it can be moved
instead of copied.

**Common mistakes.**

- Saving the text after the change. The first undo then does nothing.
