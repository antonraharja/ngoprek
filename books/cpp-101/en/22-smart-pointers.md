# 22. Smart pointers

Normal variables live until the end of their block. Sometimes that is
too short, or the size is only known while the program runs. Such
objects live on the **heap**, memory you can request at any time.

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

*Unique* means there is exactly one owner. So it cannot be copied:

    exercises/22/04-copy-error.cpp: In function ‘int main()’:
    exercises/22/04-copy-error.cpp:11:19: error: use of deleted function ‘std::unique_ptr<_Tp, _Dp>::unique_ptr(co...

The full message is long. `use of deleted function` together with
`unique_ptr` means "you tried to copy an owner". You can hand the
ownership over with `std::move`. Afterwards the old pointer is
`nullptr`.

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

When `head` is destroyed, it destroys the first node, which destroys the
next, and so on. In real programs use a `std::vector`, which is faster
for almost everything. The list is here because the same idea gives you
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
return 0;
```

    owners: 1
    owners: 4
    owners: 1

It may be copied. Each copy adds an owner, and the last one to go
destroys the object.

Shared ownership makes it hard to say when something ends. Two objects
that own each other never end at all. Use it only when there really are
several owners.

## Do you need a pointer at all?

Usually not. In this order:

1. A normal variable.
2. A `std::vector`, `std::string` or `std::map`. They use the heap for
   you.
3. A `std::unique_ptr`.
4. A `std::shared_ptr`.

::: try-this
In `exercises/22/01-unique.cpp`, call `make_robot(false)` instead. What
happens at `first->name`? Add a check.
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
