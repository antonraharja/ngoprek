# 22. Smart pointers

Normal variables live until the end of their block. Sometimes that is
too short, or the size is only known while the program runs. Such
objects live on the **heap**, memory you can request at any time.

## Stack and heap

A running program uses two main areas of memory for its objects.

The **stack** holds local variables. When a function is called, its
variables get room at the top of the stack. When it returns, that room
is taken back, all at once. This is fast and needs no bookkeeping, but
it ties every object to one block. The stack is also small, a few
megabytes on Linux.

The **heap** is a large pool that the program can take from and give
back to in any order. An object on the heap lives until someone says it
is no longer needed. That is useful, and it is also the problem: someone
has to say it, exactly once.

| | Stack | Heap |
|---|---|---|
| holds | local variables, parameters | objects you request |
| lifetime | ends at the closing brace | until it is released |
| size | small, a few MB | most of the computer's memory |
| speed of getting room | very fast | slower, the library must search |
| who cleans up | automatic | you, or an object that owns it |

You have used the heap all along without seeing it. A `std::vector`
keeps a small part of itself on the stack, and its elements on the
heap. A `std::string` does the same with a long text; a short one fits
inside the string object itself (Chapter 5). When the vector or string
ends, it releases that memory. This chapter shows how to do the same for a single object.

## The old way, and why not

```cpp
Robot* robot = new Robot("R1");   // create on the heap
// ...
delete robot;                     // give the memory back
```

`new` creates the object and `delete` destroys it. Every `new` needs
exactly one `delete`, on every path through the program. Forget it and
the memory is lost: a **memory leak**. Do it twice, or use the object
afterwards, and you get undefined behaviour.

"Every path" is the hard part. This function gives up early when the
battery is low. `Robot` is a struct whose constructor prints `build`
and whose destructor prints `scrap`; the next section shows it in full.
The whole program is `exercises/22/05-early-return.cpp`:

```cpp
void test(int battery) {
    Robot* robot = new Robot("R" + std::to_string(battery));
    if (battery < 20) {
        std::cout << "battery low, stop\n";
        return;  // the delete below never runs
    }
    std::cout << robot->name << " passes\n";
    delete robot;
}

int main() {
    test(80);
    test(10);
    std::cout << "end of main\n";
```

    build R80
    R80 passes
    scrap R80
    build R10
    battery low, stop
    end of main

The first robot is built and scrapped. The second is built and never
scrapped. Its memory stays taken until the program ends, and nothing
can reach it any more, because the only pointer to it, `robot`, is gone.
In a program that runs for days, such as a server or a game, small
leaks add up until the memory is full.

You could add `delete robot;` before the `return`. Then every new
`return` needs one too, and so does every error that leaves the
function, as Chapter 27 shows. It is easy to miss one, and the compiler
does not help.

You will see this in older code. In modern C++ you do not write it.

## std::unique_ptr

A `std::unique_ptr` from `<memory>` is a pointer that **owns** its
object. When the pointer is destroyed, so is the object:

```cpp
#include <iostream>
#include <memory>
#include <string>
#include <utility>

struct Robot {
    std::string name;

    explicit Robot(std::string robot_name) : name(std::move(robot_name)) {
        std::cout << "build " << name << "\n";
    }
    ~Robot() { std::cout << "scrap " << name << "\n"; }
};

std::unique_ptr<Robot> make_robot(bool wanted) {
    if (!wanted) {
        return nullptr;
    }
    return std::make_unique<Robot>("R1");
}

int main() {
    std::unique_ptr<Robot> first = make_robot(true);
    std::cout << first->name << " is ready\n";

    std::unique_ptr<Robot> second = std::move(first);
    std::cout << "first is empty: " << std::boolalpha << (first == nullptr) << "\n";
    std::cout << second->name << " has a new owner\n";
    return 0;
}
```

    build R1
    R1 is ready
    first is empty: true
    R1 has a new owner
    scrap R1

`std::make_unique<Robot>("R1")` creates the object. The values in
parentheses go to its constructor. You use the pointer like any other,
with `*`, `->` and a test for `nullptr`. There is no `delete` anywhere,
and the robot is still scrapped.

How does it work? A `unique_ptr` is a small class that holds a plain
pointer. Its destructor calls `delete` on that pointer. Because the
`unique_ptr` is a local variable, its destructor runs at the closing
brace, on every path. This is the same rule you saw for `Noisy` in
Chapter 21. Here is the battery test again, with a `unique_ptr`:

```cpp
void test(int battery) {
    auto robot = std::make_unique<Robot>("R" + std::to_string(battery));
    if (battery < 20) {
        std::cout << "battery low, stop\n";
        return;  // robot is scrapped here too
    }
    std::cout << robot->name << " passes\n";
```

    build R80
    R80 passes
    scrap R80
    build R10
    battery low, stop
    scrap R10
    end of main

Now `R10` is scrapped too, at the early `return`. A `unique_ptr` is
exactly as small and as fast as a plain pointer. The safety costs
nothing while the program runs.

*Unique* means there is exactly one owner. So it cannot be copied:

```cpp
auto first = std::make_unique<int>(5);
auto second = first;
```

    exercises/22/04-copy-error.cpp: In function ‘int main()’:
    exercises/22/04-copy-error.cpp:11:19: error: use of deleted function ‘std::unique_ptr<_Tp, _Dp>::unique_ptr(const std::unique_ptr<_Tp, _Dp>&) [with _Tp = int; _Dp = std::default_delete<int>]’
       11 |     auto second = first;
          |                   ^~~~~
    In file included from /usr/include/c++/15/memory:80,
                     from exercises/22/04-copy-error.cpp:7:
    /usr/include/c++/15/bits/unique_ptr.h:524:7: note: declared here
      524 |       unique_ptr(const unique_ptr&) = delete;
          |       ^~~~~~~~~~
    exercises/22/04-copy-error.cpp:11:19: note: use ‘-fdiagnostics-all-candidates’ to display considered candidates
       11 |     auto second = first;
          |                   ^~~~~

Read the first error line. `use of deleted function` together with
`unique_ptr(const std::unique_ptr<...>&)`, the function that makes a
copy (Chapter 23 explains it), means
"you tried to copy an owner". The `note: declared here` lines point into
the library, where the copy is marked `= delete`. You can hand the
ownership over with `std::move`. Afterwards the old pointer is
`nullptr`.

Why forbid the copy? If two `unique_ptr`s held the same address, both
destructors would `delete` the same object. Deleting twice is undefined
behaviour. Forbidding the copy makes that mistake impossible to
compile.

### Handing over and letting go

A function can take over an object by taking a `unique_ptr` by value.
Then the object belongs to the function and ends with it:

```cpp
void recycle(std::unique_ptr<Robot> robot) {
    std::cout << "recycling " << robot->name << "\n";
}  // robot is the owner here, so the robot ends here

int main() {
    auto first = std::make_unique<Robot>("R1");
    recycle(std::move(first));
    std::cout << "back in main\n";

    auto second = std::make_unique<Robot>("R2");
    second.reset();  // destroy it now
    std::cout << "second is empty: " << std::boolalpha << (second == nullptr) << "\n";

    second = std::make_unique<Robot>("R3");
    std::cout << "end of main\n";
```

    build R1
    recycling R1
    scrap R1
    back in main
    build R2
    scrap R2
    second is empty: true
    build R3
    end of main
    scrap R3

`recycle(std::move(first))` moves the ownership into the parameter.
When `recycle` returns, the parameter ends, and so does `R1`. By then
`first` in `main` is empty. `second.reset()` destroys the object at
once and leaves the pointer empty. Assigning a new `unique_ptr`, as with
`R3`, destroys the old object first if there is one.

| Code | Effect |
|---|---|
| `auto p = std::make_unique<T>(...)` | create an object that `p` owns |
| `p->member`, `*p` | use the object |
| `if (p)` | is there an object? |
| `p.get()` | a plain pointer to it, for looking only |
| `p.reset()` | destroy the object now, `p` becomes empty |
| `q = std::move(p)` | `q` owns it, `p` is empty |

### unique_ptr in a vector

A vector of `unique_ptr`s owns all its objects. Adding is the same as
for any vector, as long as you hand over the ownership:

```cpp
std::vector<std::unique_ptr<Robot>> robots;
for (const std::string name : {"R1", "R2", "R3"}) {
    robots.push_back(std::make_unique<Robot>(name));
}

for (const auto& robot : robots) {
    std::cout << robot->name << " reports\n";
}

robots.erase(robots.begin() + 1);
std::cout << robots.size() << " robots left\n";
```

    build R1
    build R2
    build R3
    R1 reports
    R2 reports
    R3 reports
    scrap R2
    2 robots left
    scrap R1
    scrap R3

`push_back(std::make_unique<Robot>(name))` needs no `std::move`: the
result of `make_unique` is a temporary, and temporaries are moved
automatically. `erase` destroys the element, and with it `R2`. The
others go at the end of `main`. With g++ they go in the order of the
vector, front to back; the standard does not fix this order.

The loop has to use a reference. Without `&` it copies each element,
and a `unique_ptr` cannot be copied:

```cpp
for (auto number : numbers) {
    std::cout << *number << "\n";
```

The first lines of the message (shortened):

    exercises/22/08-loop-copy-error.cpp: In function ‘int main()’:
    exercises/22/08-loop-copy-error.cpp:14:24: error: use of deleted function ‘std::unique_ptr<_Tp, _Dp>::unique_ptr(const std::unique_ptr<_Tp, _Dp>&) [with _Tp = int; _Dp = std::default_delete<int>]’
       14 |     for (auto number : numbers) {
          |                        ^~~~~~~

The message names the line of the loop and the deleted copy, the same
as before. `for (const auto& number : numbers)` fixes it.

## Owners and visitors

Ask of every pointer: is it the owner, or does it only look?

| Role | Type |
|---|---|
| the one owner | `std::unique_ptr<T>` |
| a function that uses the object | `T&` or `const T&` |
| looks at it, may be nothing | `T*` |
| takes over the ownership | `std::unique_ptr<T>` as parameter |

In modern C++, a plain pointer `T*` never owns anything. Get one from a
smart pointer with `owner.get()`.

This rule makes code easy to read. A function with a parameter
`const Robot&` only looks at a robot, and works with any robot, wherever
it lives. A function with a parameter `std::unique_ptr<Robot>` keeps the
robot, and the caller has to write `std::move`, which makes the hand-over
visible. You never have to ask whether a `Robot*` should be deleted. It
should not.

::: warn
A visitor must not outlive the owner. A `T*` obtained with `get()` dangles
as soon as the `unique_ptr` is reset or destroyed, exactly like the
pointers in Chapter 21.
:::

## Objects that contain their own kind

A struct cannot have a member of its own type, because it would be
infinitely large. It can have a pointer to one. This is a **linked
list**, in which each node owns the next:

```cpp
struct Node {
    std::string text;
    std::unique_ptr<Node> next;
};
```

```cpp
std::unique_ptr<Node> head;
for (const std::string text : {"third", "second", "first"}) {
    auto node = std::make_unique<Node>(text);
    node->next = std::move(head);
    head = std::move(node);
}

for (const Node* node = head.get(); node != nullptr; node = node->next.get()) {
    std::cout << node->text << "\n";
}
```

    first
    second
    third

The first loop builds the list from the front. Each round makes a new
node, hangs the old list behind it, and makes it the new head. That is
why the texts are given in reverse order. The three lines of a round:

| Line | What happens |
|---|---|
| `auto node = std::make_unique<Node>(text);` | a new node, its `next` is empty |
| `node->next = std::move(head);` | the new node takes over the whole old list |
| `head = std::move(node);` | the head now owns the new node |

`Node` has no constructor, so the values in `make_unique<Node>(text)`
fill its members in order, as `Node{text}` would. Round brackets work
for that since C++20. A member left out, here `next`, starts empty.

The second loop only reads, so it walks with a plain `const Node*` from
`head.get()`, following each `next.get()` until it reaches `nullptr`.

When `head` is destroyed, it destroys the first node, which destroys the
next, and so on. Each node is destroyed inside the destructor of the
node before it, so a list of a few hundred thousand nodes can use up
the small stack and crash. In real programs use a `std::vector`, which
is faster for almost everything. The list is here because the same idea gives you
trees, as in the challenge.

## std::shared_ptr

Sometimes an object has several owners, and should live as long as any
of them does. A `std::shared_ptr` counts:

```cpp
auto picture = std::make_shared<std::string>("tree.png");
std::cout << "owners: " << picture.use_count() << "\n";
{
    std::vector<std::shared_ptr<std::string>> sprites(3, picture);
    std::cout << "owners: " << picture.use_count() << "\n";
}
std::cout << "owners: " << picture.use_count() << "\n";
```

    owners: 1
    owners: 4
    owners: 1

It may be copied. Each copy adds an owner, and the last one to go
destroys the object. The count is stored next to the object. Copying a
`shared_ptr` adds one to it, and destroying one takes one away. When it
reaches 0, the object is deleted. That bookkeeping makes a `shared_ptr`
larger and slower than a `unique_ptr`.

Shared ownership makes it hard to say when something ends. Two objects
that own each other never end at all:

```cpp
struct Person {
    std::string name;
    std::shared_ptr<Person> best_friend;

    explicit Person(std::string person_name) : name(std::move(person_name)) {}
    ~Person() { std::cout << "goodbye " << name << "\n"; }
};

int main() {
    {
        auto keiko = std::make_shared<Person>("Keiko");
        auto arif = std::make_shared<Person>("Arif");
        keiko->best_friend = arif;
        std::cout << "Arif has " << arif.use_count() << " owners\n";
    }
    std::cout << "after the first block\n";
    {
        auto sari = std::make_shared<Person>("Sari");
        auto budi = std::make_shared<Person>("Budi");
        sari->best_friend = budi;
        budi->best_friend = sari;  // now they own each other
        std::cout << "Sari has " << sari.use_count() << " owners\n";
    }
    std::cout << "after the second block\n";
```

    Arif has 2 owners
    goodbye Keiko
    goodbye Arif
    after the first block
    Sari has 2 owners
    after the second block

Keiko and Arif say goodbye at the end of the first block. Keiko owns
Arif, but nobody owns Keiko except the local variable `keiko`. When it
ends, Keiko goes, and with her the last owner of Arif.

Sari and Budi never say goodbye. At the end of the second block, the
local variables `sari` and `budi` end, and each count drops from 2 to 1.
The remaining owner of Sari is Budi, and the remaining owner of Budi is
Sari. Neither count reaches 0. Both objects stay in memory, and nothing
can reach them: a leak, without a single `new`.

The fix is the rule from the previous section. Decide who owns whom.
If friendship goes both ways, a third object, such as a list of all
people, owns them, and the links between them are plain pointers that
only look.

::: note
The standard library also has `std::weak_ptr`, a pointer that watches a
`shared_ptr` object without counting as an owner. It is the usual way to
break a cycle when you really need `shared_ptr`. This book does not use
it.
:::

## Do you need a pointer at all?

Usually not. In this order:

1. A normal variable.
2. A `std::vector`, `std::string` or `std::map`. They use the heap for
   you.
3. A `std::unique_ptr`.
4. A `std::shared_ptr`.

Real reasons to reach for a `unique_ptr`: the object must outlive the
block that creates it, the object is very large, or other objects keep
pointers to it and it must not move, as the rooms in the Part 6 project.
Chapter 25 adds one more: a vector that holds objects of different
classes.

::: try-this
In `exercises/22/01-unique.cpp`, call `make_robot(false)` instead. What
happens at `first->name`? Add a check. `second` takes over the empty
pointer, so `second->name` needs one too; one `if (first) { ... }`
around everything after `make_robot` covers both.
:::

::: try-this
In `exercises/22/07-vector-of-unique.cpp`, add `robots.clear();` before
the line that prints how many are left. Predict which lines appear and
in which order, then run it.
:::

## Homework

::: homework
### Problem 1 — No more delete

Open `exercises/22/homework/01-no-delete.cpp`. Replace `new` and
`delete` with `std::make_unique`.

### Problem 2 — Hand over

Open `exercises/22/homework/02-hand-over.cpp`. Write a class `Garage`.
`park(car)` takes over the ownership of a car. `leave()` gives the last
one back, or `nullptr` if the garage is empty.

### Problem 3 — Who owns it?

Open `exercises/22/homework/03-who-owns.cpp`. It uses `shared_ptr`
everywhere. There is one owner, and `report` only looks. Choose better
types.

### Challenge — Search tree

Open `exercises/22/homework/04-tree.cpp`. In a search tree, smaller
values go to the left of a node and the others to the right. Write
`insert` and `print_sorted`, both recursive. Inserting 50, 30, 70, 20,
40, 60 prints them in order.
:::

Stuck or finished? Open the
[homework solutions page](22-smart-pointers-solutions.html).
