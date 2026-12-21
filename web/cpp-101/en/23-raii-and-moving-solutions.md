# 23. Cleaning up, copying and moving — Homework solutions

The solution files are in `exercises/23/homework/solutions/`. Problem 1
needs no new code.

## Problem 1 — Copy or move?

**How to think about it.** For each step, ask two questions. Is a new
`Tracker` being made? If not, nothing is printed. If yes, where does its
value come from? From a named object: a copy. From `std::move` or a
temporary: a move, or nothing at all if the compiler can build the
object in place.

```cpp
void by_value(Tracker) {}
void by_reference(const Tracker&) {}

int main() {
    Tracker a;
    std::cout << "1\n";
    Tracker b = a;
    std::cout << "2\n";
    Tracker c = std::move(a);
    std::cout << "3\n";
    by_value(b);
    std::cout << "4\n";
    by_value(std::move(b));
    std::cout << "5\n";
    by_reference(c);
    std::cout << "6\n";
    by_value(Tracker{});
```

Each number is printed before its step, so the word after a number
belongs to that step:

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

| Step | New object? | Made from | Prints |
|---|---|---|---|
| `Tracker b = a;` | `b` | named `a` | copy |
| `Tracker c = std::move(a);` | `c` | `std::move(a)` | move |
| `by_value(b);` | the parameter | named `b` | copy |
| `by_value(std::move(b));` | the parameter | `std::move(b)` | move |
| `by_reference(c);` | none | | nothing |
| `by_value(Tracker{});` | the parameter | a temporary | nothing |

Step 6 needs a closer look. `Tracker{}` would be a temporary, and the
parameter a second object made from it. Since C++17, the language
requires the compiler to skip the temporary and build the parameter
directly. So there is only one object, made by the default constructor,
which prints nothing.

**Common mistakes.**

- Expecting `move` at step 6. There is no second object to move into.
- Expecting `copy` at step 5. A reference is another name, not another
  object.
- Thinking that `a` is empty after step 1. A copy leaves the source as
  it was. Only step 2 takes `a` apart.

## Problem 2 — Indentation guard

**How to think about it.** Constructor and destructor are each other's
opposite. The blocks in `main` then show the structure of the output.

`depth` is a global variable, so every `Indent` changes the same one.
Chapter 12 advises against changeable globals; the starter file uses
one to keep the exercise short.
Each `Indent` adds 1 when it starts and takes 1 away when it ends. So
the depth at any line is the number of `Indent` objects alive at that
moment.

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

    shopping
      fruit
        apples
      bread

| Line printed | `Indent` objects alive | `depth` |
|---|---|---|
| `shopping` | none | 0 |
| `fruit` | `list` | 1 |
| `apples` | `list`, `fruit` | 2 |
| `bread` | `list` | 1 |

`fruit` ends at the inner closing brace, so `bread` is back at one
step. `list` ends at the end of `main`. The copy functions are deleted
because a copy would take 1 away a second time.

### A wrong attempt

```cpp
line("shopping");
Indent();  // no name: ends at the semicolon
line("fruit");
{
    Indent();
    line("apples");
}
line("bread");
```

    shopping
    fruit
    apples
    bread

Nothing is indented, and there is no warning. `Indent();` has no name.
It creates a temporary object, which is destroyed at the end of the
statement, so `depth` goes to 1 and back to 0 before `line("fruit")`
runs.

**Common mistakes.**

- `Indent();` without a name, as above.
- `Indent list();` with empty brackets. That declares a function named
  `list` that returns an `Indent`, and creates no object at all. Write
  `Indent list;` or `Indent list{};`.
- Changing `depth` in `line`. The guard has to do it, or the depth is
  not restored on an early `return`.

## Problem 3 — Rule of zero

**How to think about it.** The vector already does what the destructor
did. It knows its size and copies itself correctly. What remains is what
the class is really about.

Go through the members of the old class one by one. `data_`, a pointer
from `new[]`, becomes a `std::vector<int>`. `count_` is no longer
needed, because the vector knows its size. The destructor's `delete[]`
is done by the vector's destructor. The `= delete` lines go, because
the vector can copy itself.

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

`today` has 0, 42, 0, and the copy 0, 42, 99. Setting 99 in the copy
did not touch `today`, so the copies are independent.

`data_(count)` creates `count` elements with the value 0, like `new
int[count]{}` did. `set` uses `at`, which stops with an error for a
wrong position, where `data_[index]` with a pointer would write into
memory that belongs to something else. `std::ranges::max` replaces the
pointer pair of `std::max_element`.

If the original class allowed copying, both objects would point at the
same memory, and both destructors would release it. The chapter's
`exercises/23/07-shallow-copy.cpp` shows exactly that.

**Common mistakes.**

- Keeping the destructor. With a vector member, `~Scores() {}` does
  nothing useful, and a written destructor stops the compiler from
  writing the move functions.
- Keeping `count_` next to the vector. Two places that store the size
  can disagree.
- `std::vector<int> data_(count);` in the class body. A member cannot be
  initialised with parentheses there. Use the constructor's initialiser
  list, as above.

## Challenge — Undo

**How to think about it.** The simplest way to undo is to remember how
it was. Before each change, save a copy of the text. Undo takes the
last one back. Last in, first out: that is a **stack**, a pile where you
always take the top item first, and a vector with `push_back` and
`pop_back` is one. It has the same name as the memory stack of Chapter
22, which works the same way, but here it is a list you make yourself.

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

int main() {
    Editor editor;
    editor.type("Hello");
    editor.type(", world");
    editor.type("!!!");
    std::cout << editor.text() << "\n";
    while (editor.undo()) {
        std::cout << "[" << editor.text() << "]\n";
    }
```

    Hello, world!!!
    [Hello, world]
    [Hello]
    []

The old text in `history_` is about to be removed, so it can be moved
instead of copied.

The state after each call in `main`:

| Call | `text_` | `history_` |
|---|---|---|
| start | `""` | none |
| `type("Hello")` | `"Hello"` | `""` |
| `type(", world")` | `"Hello, world"` | `""`, `"Hello"` |
| `type("!!!")` | `"Hello, world!!!"` | `""`, `"Hello"`, `"Hello, world"` |
| `undo()` | `"Hello, world"` | `""`, `"Hello"` |
| `undo()` | `"Hello"` | `""` |
| `undo()` | `""` | none |
| `undo()` | returns `false` | none |

`undo` returns `bool`, so that `main` can loop with
`while (editor.undo())` until there is nothing left. The last `[]` in
the output is the empty text from before the first `type`.

Saving the whole text for every change is simple and always correct,
but it uses memory: a long text with many changes keeps many copies.
Because `type` only adds at the end, it would be enough to save the
old length and cut the text back to it with `resize`. That is smaller,
but it stops working as soon as you add an operation that deletes or
replaces text. Start simple, and change it when the memory use becomes
a real problem.

**Common mistakes.**

- Saving the text after the change. The first undo then does nothing.
- `history_.back()` without checking `empty()` first. On an empty
  vector that is undefined behaviour.
- `text_ = history_.back();` followed by `pop_back()`. It works, but it
  copies a string that is about to be destroyed. `std::move` avoids the
  copy.
