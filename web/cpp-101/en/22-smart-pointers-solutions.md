# 22. Smart pointers — Homework solutions

The solution files are in `exercises/22/homework/solutions/`.

## Problem 1 — No more delete

**How to think about it.** `new Player{"Keiko"}` creates the object and
returns a plain pointer that owns it. `std::make_unique<Player>(...)`
creates the same object and returns a `unique_ptr` that owns it. The
owner deletes it at the end of `main`, so the `delete` line has no job
left.

```cpp
auto player = std::make_unique<Player>("Keiko");
--player->lives;
std::cout << player->name << " " << player->lives << "\n";
```

    Keiko 2

Only the creation changes, and the `delete` disappears. `->` works as
before.

`Player` has no constructor. It is an aggregate, a struct whose members
are filled in order, as in Chapter 17. `make_unique` passes `"Keiko"` in
parentheses, `Player("Keiko")`, and C++20 allows parentheses for
aggregates too. `lives` keeps its default value, 3.

The honest best answer is `Player player{"Keiko"};`. Nothing here needs
the heap.

### A wrong attempt

Keeping `new` and only changing the type:

```cpp
std::unique_ptr<Player> player = new Player{"Keiko"};
```

    exercises/22/homework/solutions/01-no-delete-assign.cpp: In function ‘int main()’:
    exercises/22/homework/solutions/01-no-delete-assign.cpp:17:38: error: conversion from ‘Player*’ to non-scalar type ‘std::unique_ptr<Player>’ requested
       17 |     std::unique_ptr<Player> player = new Player{"Keiko"};
          |                                      ^~~~~~~~~~~~~~~~~~~

A `unique_ptr` can be made from a plain pointer, but not with `=`. The
library makes that conversion **explicit** on purpose, so that a plain
pointer never becomes owned by accident. `std::unique_ptr<Player>
player(new Player{"Keiko"});` compiles, but `make_unique` is shorter and
never has a `new` that could be separated from its owner.

**Common mistakes.**

- `std::make_unique<Player>{"Keiko"}` with braces. `make_unique` is a
  function, so it takes its arguments in parentheses.
- Keeping `delete player;` at the end. `player` is no longer a plain
  pointer, so the compiler refuses it.

## Problem 2 — Hand over

**How to think about it.** Taking over the ownership means a
`unique_ptr` parameter by value. The caller must then write `std::move`,
so everyone can see that the car has changed hands.

The garage needs to hold any number of cars and give back the last one
first. A `std::vector<std::unique_ptr<Car>>` does both: `push_back` adds
at the end, and `back` and `pop_back` work at the end.

```cpp
class Garage {
public:
    void park(std::unique_ptr<Car> car) { cars_.push_back(std::move(car)); }

    std::unique_ptr<Car> leave() {
        if (cars_.empty()) {
            return nullptr;
        }
        std::unique_ptr<Car> car = std::move(cars_.back());
        cars_.pop_back();
        return car;
    }

private:
    std::vector<std::unique_ptr<Car>> cars_;
};
```

```cpp
Garage garage;
garage.park(std::make_unique<Car>("D 1234 AB"));
auto mine = std::make_unique<Car>("B 77 KO");
garage.park(std::move(mine));

while (auto car = garage.leave()) {
    std::cout << car->plate << " leaves\n";
}
std::cout << "empty\n";
```

    B 77 KO leaves
    D 1234 AB leaves
    empty

`leave` works in two steps. `std::move(cars_.back())` takes the car out
of the last element, which is then an empty `unique_ptr`. `pop_back`
removes that empty element. `return car;` hands the car to the caller.
No `std::move` is needed there: a local variable that is returned is
moved automatically.

`while (auto car = garage.leave())` defines `car` and tests it in one
step. The loop runs as long as `leave` returns a car, and stops at the
first `nullptr`. Each `car` ends at the end of its round, so each car is
destroyed after it has left.

Why `B 77 KO` first? It was parked last, and the last one parked is the
first to leave.

### A wrong attempt

Calling `park` without `std::move`:

```cpp
auto mine = std::make_unique<Car>("B 77 KO");
garage.park(mine);
```

The first lines of the message (shortened):

    exercises/22/homework/solutions/02-hand-over-no-move.cpp: In function ‘int main()’:
    exercises/22/homework/solutions/02-hand-over-no-move.cpp:37:16: error: use of deleted function ‘std::unique_ptr<_Tp, _Dp>::unique_ptr(const std::unique_ptr<_Tp, _Dp>&) [with _Tp = Car; _Dp = std::default_delete<Car>]’
       37 |     garage.park(mine);
          |     ~~~~~~~~~~~^~~~~~

The parameter of `park` is a new `unique_ptr`. To fill it from `mine`,
the compiler would have to copy `mine`, and that is forbidden. This is
the error working as intended: the caller has to state the hand-over.
With `garage.park(std::move(mine))`, the car belongs to the garage, and
`mine` is empty.

**Common mistakes.**

- `return cars_.back();` is a copy, so it does not compile.
- `pop_back()` before taking the car out. It destroys the car.
- `void park(std::unique_ptr<Car>& car)`, a reference. It compiles, but
  the caller cannot see that the car is taken, and
  `park(std::make_unique<Car>(...))` stops compiling, because a
  temporary cannot bind to a non-`const` reference.

## Problem 3 — Who owns it?

**How to think about it.** `report` reads an enemy. It does not care
where the enemy lives or who owns it. So it takes a `const Enemy&`, and
then it works with any enemy, also a normal variable.

Then ask how many owners there are. Only `main` keeps the enemy, so a
`unique_ptr` is enough. A `shared_ptr` would add a counter that nobody
needs.

```cpp
struct Enemy {
    std::string name;
    int health = 30;
};

void report(const Enemy& enemy) {
    std::cout << enemy.name << " " << enemy.health << "\n";
}

int main() {
    auto enemy = std::make_unique<Enemy>("Slime");
    report(*enemy);
```

    Slime 30

`*enemy` gives the object, and the reference parameter refers to it
without a copy. The original version passed a `shared_ptr` by value.
Each call made a copy of the pointer, added 1 to the count, and took it
away again at the end of `report`. That is work for nothing, and the
type promised the reader that `report` might keep the enemy.

| Parameter | Says to the reader |
|---|---|
| `const Enemy&` | I only look |
| `Enemy&` | I may change it |
| `const Enemy*` | I only look, and there may be no enemy |
| `std::unique_ptr<Enemy>` | I take it over |
| `std::shared_ptr<Enemy>` | I become one more owner |

**Common mistakes.**

- `void report(std::unique_ptr<Enemy> enemy)`. That takes the enemy
  away from `main`, and it is destroyed at the end of `report`.
- `void report(const std::unique_ptr<Enemy>& enemy)`. It works, but only
  for enemies in a `unique_ptr`. `const Enemy&` works for all.

## Challenge — Search tree

**How to think about it.** Every part of a tree is a tree. An empty
place gets a new node. Otherwise pass the job on to the left or the
right part. For printing in order: everything to the left, then this
node, then everything to the right.

```cpp
void insert(std::unique_ptr<Node>& node, int value) {
    if (!node) {
        node = std::make_unique<Node>();
        node->value = value;
    } else if (value < node->value) {
        insert(node->left, value);
    } else {
        insert(node->right, value);
    }
}

void print_sorted(const Node* node) {
    if (node == nullptr) {
        return;
    }
    print_sorted(node->left.get());
    std::cout << node->value << " ";
    print_sorted(node->right.get());
}

int main() {
    std::unique_ptr<Node> root;
    for (int value : {50, 30, 70, 20, 40, 60}) {
        insert(root, value);
    }
    print_sorted(root.get());
    std::cout << "\n";
```

    20 30 40 50 60 70

`insert` takes a reference to the `unique_ptr`, because it must be able
to fill an empty one. `print_sorted` only looks, so it takes a plain
pointer.

The path of each value, from the root down:

| Insert | Compared with | Goes to |
|---|---|---|
| 50 | (empty tree) | the root |
| 30 | 50 | left of 50 |
| 70 | 50 | right of 50 |
| 20 | 50, then 30 | left of 30 |
| 40 | 50, then 30 | right of 30 |
| 60 | 50, then 70 | left of 70 |

The tree that results:

```
        50
       /  \
     30    70
    /  \   /
  20   40 60
```

`print_sorted(50)` first prints the whole left part, which is
`print_sorted(30)`: 20, 30, 40. Then it prints 50. Then the right part,
`print_sorted(70)`: 60, 70. Every call stops at an empty child, where
`node` is `nullptr`. That is the base case.

### A wrong attempt

A plain pointer as the parameter of `insert`:

```cpp
void insert(Node* node, int value) {
    if (node == nullptr) {
        node = std::make_unique<Node>();
        node->value = value;
    } else if (value < node->value) {
        insert(node->left.get(), value);
    } else {
        insert(node->right.get(), value);
    }
```

    exercises/22/homework/solutions/04-tree-plain.cpp: In function ‘void insert(Node*, int)’:
    exercises/22/homework/solutions/04-tree-plain.cpp:19:38: error: cannot convert ‘std::__detail::__unique_ptr_t<Node>’ to ‘Node*’ in assignment
       19 |         node = std::make_unique<Node>();
          |                ~~~~~~~~~~~~~~~~~~~~~~^~
          |                                      |
          |                                      std::__detail::__unique_ptr_t<Node>

`std::__detail::__unique_ptr_t<Node>` is the library's internal name
for what `make_unique` returns, a `std::unique_ptr<Node>`. The compiler
refuses to turn an owner into a plain pointer. Even with a
`.release()` to force it, the idea is wrong: `node` is a copy of the
caller's pointer. Changing the copy does not fill the caller's empty
place, and the root would stay empty. The function must change the
caller's `unique_ptr`, so it needs a reference to it.

**Common mistakes.**

- `void insert(std::unique_ptr<Node> node, int value)`, by value. That
  is a copy, so it does not compile, and with `std::move` the caller
  would lose its tree.
- Printing the node before the left part. That gives 50 30 20 40 70 60,
  the order in which you would copy the tree, not the sorted order.

`std::map` and `std::set` are built in this way, with extra work to keep
the tree well balanced. Insert 10, 20, 30, 40 into an empty tree of this kind, and each
node only has a right child: the tree is a list, and searching is slow.
A balanced tree rearranges itself to avoid that.
