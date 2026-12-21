# 23. Cleaning up, copying and moving

You have seen that a destructor runs by itself at the closing brace.
This chapter uses that for every kind of cleaning up, and explains what
happens when objects are copied or moved.

## RAII

Many things must be given back after use: memory, files, network
connections. The C++ way is to tie them to an object:

- the **constructor** gets the resource
- the **destructor** gives it back

This is called **RAII**, for "resource acquisition is initialization". A
clumsy name for a simple idea: cleaning up cannot be forgotten.

```cpp
class Section {
public:
    explicit Section(std::string title) : title_(std::move(title)) {
        std::cout << "<" << title_ << ">\n";
    }
    ~Section() { std::cout << "</" << title_ << ">\n"; }

    Section(const Section&) = delete;
    Section& operator=(const Section&) = delete;

private:
    std::string title_;
};

void report(int score) {
    Section section("report");
    if (score < 0) {
        std::cout << "no score\n";
        return;
    }
    std::cout << "score " << score << "\n";
}
```

Calling `report(10)` and `report(-1)` gives:

    <report>
    score 10
    </report>
    <report>
    no score
    </report>

The second call leaves early with `return`, and the closing line is
still printed. That also holds when an error leaves the function, as in
Chapter 27.

You have used RAII all along. `std::vector` and `std::string` release
their memory like this, `std::unique_ptr` its object, and in Chapter 28
a file closes itself.

`= delete` forbids copying. Two copies of a `Section` would print the
closing line twice.

## Copying

For normal types, a copy is a second, independent object. Changing one
does not change the other. The compiler writes the copy for your structs
and classes by copying each member.

The function that does it is the **copy constructor**,
`Section(const Section&)`, and for an existing object the **copy
assignment**, `operator=`.

## Moving

Copying a vector with a million elements copies a million elements. Often
the original is not needed afterwards. Then it is enough to hand over
its memory. That is a **move**:

```cpp
std::vector<std::string> names = {"Keiko", "Arif", "Sari"};

std::vector<std::string> copy = names;
std::cout << "after copy: " << names.size() << " and " << copy.size() << "\n";

std::vector<std::string> moved = std::move(names);
std::cout << "after move: moved has " << moved.size() << "\n";

names = {"Budi"};
std::cout << "names was filled again: " << names.size() << "\n";
```

    after copy: 3 and 3
    after move: moved has 3
    names was filled again: 1

`std::move(names)` does not move anything by itself. It says: "you may
take the contents, I am done with it". What you may do with `names`
afterwards: give it a new value, or let it be destroyed. Do not rely on
what it contains.

The difference in time, for 50 million numbers on one computer:

    copy: 58793.1 microseconds
    move: 0.046 microseconds

## When to write std::move

- To hand a `unique_ptr` to a new owner.
- To store a parameter that you received by value:
  `name_(std::move(name))` in a constructor.
- To put a large object you no longer need into a container.

Do **not** write it in `return result;`. The compiler already avoids the
copy, and `std::move` there can make it slower.

Temporary values are moved automatically. If `make_names()` returns a
vector, then `names = make_names();` copies nothing.

## The rule of zero

If your class uses members such as `std::string`, `std::vector` and
`std::unique_ptr`, then copying, moving and destroying all work without
a line from you. So write **none** of these functions. This is called
the **rule of zero**, and it applies to nearly every class.

If you do need to write a destructor, also think about copying. Either
forbid it, as `Section` does, or write it correctly. The compiler's copy
is probably wrong in that case.

::: try-this
In `exercises/23/01-raii.cpp`, add `Section inner("details");` as the
second line of `report`. Predict the order of the lines, then run it.
:::

## Homework

::: homework
### Problem 1 — Copy or move?

Read `exercises/23/homework/01-copy-or-move.cpp`. `Tracker` prints a
word when it is copied or moved. Write down what each of the six steps
prints. Then run it.

### Problem 2 — Indentation guard

Open `exercises/23/homework/02-guard.cpp`. Write a class `Indent` that
increases `depth` when it is created and decreases it when it is
destroyed. Use it to print:

    shopping
      fruit
        apples
      bread

### Problem 3 — Rule of zero

Open `exercises/23/homework/03-rule-of-zero.cpp`. The class manages its
memory by hand and cannot be copied. Rewrite it with a `std::vector`, so
that copies work and are independent.

### Challenge — Undo

Open `exercises/23/homework/04-undo.cpp`. Write a class `Editor` with
`type(text)`, which adds text at the end, `undo()`, which takes back the
last change, and `text()`. Any number of undos must work.
:::

Stuck or finished? Open the
[homework solutions page](23-raii-and-moving-solutions.html).
