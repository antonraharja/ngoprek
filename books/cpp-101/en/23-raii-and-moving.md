# 23. Cleaning up, copying and moving

You have seen that a destructor runs by itself at the closing brace.
This chapter uses that for every kind of cleaning up, and explains what
happens when objects are copied or moved.

The chapter has three ideas you need for the rest of the book: a
destructor that cleans up (RAII), the difference between a copy and a
move, and the rule of zero, which says that most classes need none of
the special functions shown here. Two parts only add detail: the
section "std::move does not always move" and the paragraph on copy
elision. Both are marked; skip them on a first reading if the chapter
feels like a lot. The homework does not need them.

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

Why is this better than writing the cleanup yourself? Without RAII,
every way out of a function needs its own cleanup line: each `return`,
the end of the function, and every error. Each time someone adds a
`return`, they must remember. With RAII the cleanup is written once, in
the destructor, and the compiler inserts the call on every way out.

### A guard for std::cout

A resource does not have to be memory. Anything that has to be undone
counts. `std::cout.precision(n)` sets how many digits a `double` gets,
counting the digits before and after the point together. The setting
stays until someone changes it back. A function that changes it for its
own output should restore it. This guard does:

```cpp
class Precision {
public:
    explicit Precision(int digits) : old_(std::cout.precision(digits)) {}
    ~Precision() { std::cout.precision(old_); }

    Precision(const Precision&) = delete;
    Precision& operator=(const Precision&) = delete;

private:
    std::streamsize old_;
};

void print_price(double price) {
    Precision guard(4);
    std::cout << "price: " << price << "\n";
}

int main() {
    double pi = 3.14159265;
    std::cout << pi << "\n";
    print_price(12.3456);
    std::cout << pi << "\n";
```

    3.14159
    price: 12.35
    3.14159

`std::cout.precision(digits)` sets the new value and returns the old
one, which the constructor stores in `old_`. Its type,
`std::streamsize`, is the integer type the stream library uses for
sizes and precision. The destructor puts it back. With 4 digits, 12.3456 becomes `12.35`: two digits before the
point and two after. The default is 6, which gives `3.14159`. Without
the guard, the setting from `print_price` would still be active after
it returns. The caller would see a change it never asked for.

A class whose only job is to undo something at the end of a block is
called a **guard**. The homework has one more.

## Copying

For normal types, a copy is a second, independent object. Changing one
does not change the other. The compiler writes the copy for your structs
and classes by copying each member.

```cpp
struct Team {
    std::string name;
    std::vector<std::string> members;
};

int main() {
    Team red{"Red", {"Keiko", "Arif"}};
    Team blue = red;  // a copy of each member
    blue.name = "Blue";
    blue.members.push_back("Sari");

    std::cout << red.name << ": " << red.members.size() << " members\n";
    std::cout << blue.name << ": " << blue.members.size() << " members\n";
    return 0;
```

    Red: 2 members
    Blue: 3 members

`blue` starts as a copy of `red`: its own string with "Red" and its own
vector with two names. Then `blue` changes. `red` is not affected. That
works because `std::string` and `std::vector` know how to copy
themselves, and the compiler's copy of `Team` simply asks each member to
copy itself.

The function that does it is the **copy constructor**,
`Note(const Note&)` for a class `Note`, and for an existing object the
**copy assignment**, `operator=`. Which one runs depends on whether the
target already exists:

```cpp
class Note {
public:
    explicit Note(std::string text) : text_(std::move(text)) {}

    Note(const Note& other) : text_(other.text_) {
        std::cout << "copy constructor: " << text_ << "\n";
    }

    Note& operator=(const Note& other) {
        std::cout << "copy assignment: " << text_ << " becomes " << other.text_ << "\n";
        text_ = other.text_;
        return *this;
    }

private:
    std::string text_;
};

int main() {
    Note a("buy rice");
    Note b = a;       // a new object: constructor
    Note c("call Arif");
    c = a;            // c exists already: assignment
```

    copy constructor: buy rice
    copy assignment: call Arif becomes buy rice

`Note b = a;` looks like an assignment, but `b` is being created, so the
constructor runs. `c = a;` changes an object that already exists, so
the assignment runs. An assignment has more work: it must replace the
old contents. The `=` sign alone does not tell you which one; ask
whether a new object is being made.

### When the compiler's copy is wrong

Copying each member is right when each member copies itself correctly.
A plain pointer does not. Copying a pointer copies the address, not the
object it points at. Then two objects point at the same memory:

```cpp
class Scores {
public:
    explicit Scores(std::size_t count) : data_(new int[count]{}), count_(count) {}
    ~Scores() { delete[] data_; }

    void set(std::size_t index, int value) { data_[index] = value; }
    int get(std::size_t index) const { return data_[index]; }

private:
    int* data_;
    std::size_t count_;
};

int main() {
    Scores today(3);
    Scores copy = today;  // copies the pointer, not the numbers
    copy.set(0, 99);
    std::cout << "today[0] is " << today.get(0) << std::endl;
    return 0;
}  // both destructors delete the same memory
```

`new int[count]{}` asks the heap for `count` ints side by side, all set
to 0 by the `{}`, and returns a pointer to the first one. `data_[index]`
reaches the element at that position, as with a vector, but without any
check. Memory from `new[]` must be given back with `delete[]`, with the
brackets. This is the old style from Chapter 22; you only need to
recognise it.

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o shallow-copy exercises/23/07-shallow-copy.cpp
./shallow-copy
```

Output:

    today[0] is 99
    free(): double free detected in tcache 2
    Aborted (core dumped)

Two things went wrong. First, `copy.set(0, 99)` changed `today` too,
because both use the same numbers. Second, at the end of `main` both
destructors ran `delete[]` on the same address. Releasing memory twice
is undefined behaviour. Here the C library noticed and stopped the
program with `Aborted`. It does not always notice. In the message,
`free()` is the C library function that gives memory back, and
`tcache` is the name of one of its internal lists of free memory. You
only need the words `double free`: the same memory was released twice.

This kind of copy is called a **shallow** copy: the pointer is copied,
the data behind it is shared. A **deep** copy makes new data for the
copy. `std::vector` and `std::string` make deep copies, and that is one
more reason to use them in place of a pointer and `new[]`.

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

What happens inside? A vector is a small object that holds a pointer to
its elements on the heap, plus its size and capacity. A copy asks for a
new piece of heap memory and copies every element into it. A move
copies only the pointer, size and capacity, and sets those of the old
vector to empty. The elements themselves stay where they are. That is
why a move costs the same for 3 elements and for 50 million.

The difference in time, for 50 million numbers on one computer:

    copy: 55937.1 microseconds
    move: 0.045 microseconds

The function that does this is the **move constructor**,
`Name(Name&&)`, and the **move assignment**, `operator=(Name&&)`, where
`Name` stands for the name of the class. The `&&` means "a reference
to something that may be taken apart". You will
rarely write these yourself. The standard library types have them, and
the compiler writes them for your classes by moving each member. When
you do write a move constructor, mark it `noexcept`, a promise that it
cannot fail: `Name(Name&&) noexcept`. The Detail section below shows
why a vector cares about that promise.

### Why temporaries are moved without asking

The compiler moves by itself only when it is sure nobody will look at
the object again. A temporary, such as the result of a function call,
has no name, so nobody can. A variable with a name could be used on the
next line, so the compiler copies it, unless you write `std::move` and
promise not to.

| Source | Copy or move? |
|---|---|
| a named variable, `b = a` | copy |
| `b = std::move(a)` | move |
| a temporary into a new object, `auto b = make_names();` | nothing at all |
| a temporary into an existing object, `b = make_names();` | move |
| a local variable in `return result;` | move, or nothing at all |
| `std::move` of a `const` object | copy |

### std::move does not always move

*Detail; you can skip this section on a first reading.*

The last row of that table surprises people. A move changes the source:
it takes the contents away. A `const` object may not be changed, so it
cannot be moved from. `std::move` still compiles, and the copy
constructor runs instead:

```cpp
struct Big {
    Big() = default;
    Big(const Big&) { std::cout << "copy\n"; }
    Big(Big&&) noexcept { std::cout << "move\n"; }  // noexcept: cannot fail
};

int main() {
    Big normal;
    const Big fixed;

    std::vector<Big> box;
    box.reserve(2);  // room for two, so the vector does not grow in between
    box.push_back(std::move(normal));
    box.push_back(std::move(fixed));  // const cannot be moved from
```

    move
    copy

`Big` prints which of its two constructors runs. `noexcept` promises
that the move cannot fail. When a vector grows, it moves its elements
only if their move has that promise, and copies them otherwise.
`box.reserve(2)` makes room for two elements in advance (Chapter 21).
Without it, the second `push_back` would make the vector grow and move
the first element, and print one more `move`. The
whole program is `exercises/23/08-const-move.cpp`. There is no
warning. If a move seems to make no difference to the speed, check
whether the source is `const`.

## When to write std::move

- To hand a `unique_ptr` to a new owner.
- To store a parameter that you received by value:
  `name_(std::move(name))` in a constructor.
- To put a large object you no longer need into a container.

Do **not** write it in `return result;`. The compiler already avoids the
copy, and `std::move` there can make it slower. With `-Wall`, g++ says
so:

```cpp
std::vector<std::string> make_names() {
    std::vector<std::string> names = {"Keiko", "Arif"};
    return std::move(names);
}
```

    exercises/23/09-return-move.cpp: In function ‘std::vector<std::__cxx11::basic_string<char> > make_names()’:
    exercises/23/09-return-move.cpp:13:21: warning: moving a local object in a return statement prevents copy elision [-Wpessimizing-move]
       13 |     return std::move(names);
          |            ~~~~~~~~~^~~~~~~
    exercises/23/09-return-move.cpp:13:21: note: remove ‘std::move’ call

`std::vector<std::__cxx11::basic_string<char> >` in the first line is
`std::vector<std::string>`, written with the library's full name for
`std::string`.

*Detail; you can skip this paragraph on a first reading.* **Copy
elision** means that the compiler builds the result directly in
the place where the caller wants it, so there is nothing to copy or
move. `std::move(names)` turns the name into "something that may be
taken apart", which is no longer the plain local variable that elision
needs. The result is a move where there would have been nothing.

Temporary values are moved automatically. If `make_names()` returns a
vector, then `names = make_names();` copies nothing.

::: warn
After `std::move(x)`, treat `x` as empty. Using its value is not
undefined behaviour for library types, but the value is not specified.
With g++ a moved-from vector happens to be empty, and another library
may differ. Give it a new value before you read it again.
:::

## The rule of zero

If your class uses members such as `std::string`, `std::vector` and
`std::unique_ptr`, then copying, moving and destroying all work without
a line from you. So write **none** of these functions. This is called
the **rule of zero**, and it applies to nearly every class.

```cpp
class Playlist {
public:
    explicit Playlist(std::string name) : name_(std::move(name)) {}

    void add(std::string song) { songs_.push_back(std::move(song)); }

    void print() const {
        std::cout << name_ << ":";
        for (const std::string& song : songs_) {
            std::cout << " " << song;
        }
        std::cout << "\n";
    }

private:
    std::string name_;
    std::vector<std::string> songs_;
};

int main() {
    Playlist morning("morning");
    morning.add("Bengawan Solo");
    morning.add("Kopi Dangdut");

    Playlist copy = morning;  // copy: works, independent
    copy.add("Rayuan Pulau Kelapa");

    Playlist moved = std::move(morning);  // move: works, cheap

    copy.print();
    moved.print();
```

    morning: Bengawan Solo Kopi Dangdut Rayuan Pulau Kelapa
    morning: Bengawan Solo Kopi Dangdut

`Playlist` has no destructor, no copy constructor and no move
constructor, and all three work. The copy got its own vector, so adding
to `copy` did not change `moved`. The move took over the vector of
`morning` without copying a song.

For copying, moving and destroying, the compiler writes up to five
functions for each class:

| Function | Written as | Runs when |
|---|---|---|
| destructor | `~Name()` | the object ends |
| copy constructor | `Name(const Name&)` | a new object from an existing one |
| copy assignment | `Name& operator=(const Name&)` | an existing object gets another's value |
| move constructor | `Name(Name&&)` | a new object from a temporary or `std::move` |
| move assignment | `Name& operator=(Name&&)` | the same, for an existing object |

Each one it writes does the same to every member. So the class can do
whatever its members can. With a `std::unique_ptr` member, the class
can be moved but not copied, because the member cannot be copied. That
is usually what you want for a class that owns something unique.

The compiler writes the two move functions only if you write none of
the destructor, the copy constructor and the copy assignment yourself.
Write one of those three, and `std::move` of your class quietly copies
instead, because the copy constructor also accepts a temporary. If
copying is forbidden with `= delete`, it does not compile.

If you do need to write a destructor, also think about copying. Either
forbid it, as `Section` does, or write it correctly. The compiler's copy
is probably wrong in that case, as `Scores` above showed. The old name
for this is the **rule of three**: a class that needs a destructor
usually needs a copy constructor and a copy assignment too. The better
fix is to not need the destructor, by using a member that cleans up
after itself.

| Your class holds | What you write |
|---|---|
| only values, strings, containers, smart pointers | nothing (rule of zero) |
| something that must be undone, and copies make no sense | constructor, destructor, `= delete` for the copies |
| a raw pointer from `new` | rewrite it with a `std::vector` or `std::unique_ptr` |

::: try-this
In `exercises/23/01-raii.cpp`, add `Section inner("details");` as the
second line of `report`. Predict the order of the lines, then run it.
:::

::: try-this
In `exercises/23/04-cout-guard.cpp`, remove the line `Precision guard(4);`
and put `std::cout.precision(4);` in its place. Run it and compare the
last line.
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
last change and returns `false` if there is nothing left to undo, and
`text()`, which returns the current text. Any number of undos must work.
:::

Stuck or finished? Open the
[homework solutions page](23-raii-and-moving-solutions.html).
