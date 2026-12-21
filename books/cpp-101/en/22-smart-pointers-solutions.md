# 22. Smart pointers — Homework solutions

The solution files are in `exercises/22/homework/solutions/`.

## Problem 1 — No more delete

```cpp
auto player = std::make_unique<Player>("Keiko");
--player->lives;
std::cout << player->name << " " << player->lives << "\n";
```

Only the creation changes, and the `delete` disappears. `->` works as
before.

The honest best answer is `Player player{"Keiko"};`. Nothing here needs
the heap.

## Problem 2 — Hand over

**How to think about it.** Taking over the ownership means a
`unique_ptr` parameter by value. The caller must then write `std::move`,
so everyone can see that the car has changed hands.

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

    B 77 KO leaves
    D 1234 AB leaves
    empty

**Common mistakes.**

- `return cars_.back();` is a copy, so it does not compile.
- `pop_back()` before taking the car out. It destroys the car.

## Problem 3 — Who owns it?

**How to think about it.** `report` reads an enemy. It does not care
where the enemy lives or who owns it. So it takes a `const Enemy&`, and
then it works with any enemy, also a normal variable.

```cpp
void report(const Enemy& enemy) {
    std::cout << enemy.name << " " << enemy.health << "\n";
}

int main() {
    auto enemy = std::make_unique<Enemy>("Slime");
    report(*enemy);
```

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
```

    20 30 40 50 60 70

`insert` takes a reference to the `unique_ptr`, because it must be able
to fill an empty one. `print_sorted` only looks, so it takes a plain
pointer.

`std::map` and `std::set` are built in this way, with extra work to keep
the tree well balanced.
