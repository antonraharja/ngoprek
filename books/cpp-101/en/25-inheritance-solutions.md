# 25. Inheritance — Homework solutions

The solution files are in `exercises/25/homework/solutions/`.

## Problem 1 — Animals

**How to think about it.** Start with what every animal can do, and
nothing more: make a sound. That one function goes into the base class,
pure virtual, because there is no sound that an animal of no kind
makes. Each animal then writes its own version with `override`. The
vector holds `std::unique_ptr<Animal>`, so that cats and cows fit in the
same list.

```cpp
class Animal {
public:
    virtual ~Animal() = default;
    virtual std::string sound() const = 0;
};

class Cat : public Animal {
public:
    std::string sound() const override { return "meow"; }
};

class Cow : public Animal {
public:
    std::string sound() const override { return "moo"; }
};
```

    meow
    moo

The loop in `main` never names `Cat` or `Cow`. Only the two lines that
create the animals do. A third animal needs one new class and one new
`push_back`.

**Common mistakes.**

- Forgetting `public` in `class Cat : public Animal`. For a `class`,
  inheritance is private unless you say otherwise. Then nobody outside
  `Cat` may know that a cat is an animal, so a pointer to a `Cat` cannot
  become a pointer to an `Animal`, and `push_back` does not compile.
- Giving `Animal` a `sound()` that returns `""`. It compiles, but a new
  animal that forgets its own `sound` stays silent and nobody notices.
  With `= 0`, the compiler notices.

`exercises/25/homework/solutions/01-animals-wrong.cpp` makes the first
mistake, `class Cat : Animal`. The first lines of the message
(shortened):

    exercises/25/homework/solutions/01-animals-wrong.cpp: In function ‘int main()’:
    exercises/25/homework/solutions/01-animals-wrong.cpp:25:19: error: no matching function for call to ‘std::vector<std::unique_ptr<Animal> >::push_back(std::__detail::__unique_ptr_t<Cat>)’
       25 |     farm.push_back(std::make_unique<Cat>());
          |     ~~~~~~~~~~~~~~^~~~~~~~~~~~~~~~~~~~~~~~~

The message does not mention `public` at all. It says that it found no
`push_back` that accepts a pointer to a `Cat`. When a conversion from a
derived class to its base fails, check the line with the colon. The
exact name of the type in the message differs between g++ versions.

## Problem 2 — The wrong function

The compiler says:

    exercises/25/homework/02-missing-override.cpp:12:20: warning: ‘virtual double Discount::apply(double) const’ was hidden [-Woverloaded-virtual=]
       12 |     virtual double apply(double price) const { return price; }
          |                    ^~~~~
    exercises/25/homework/02-missing-override.cpp:17:12: note:   by ‘double HalfPrice::apply(double)’
       17 |     double apply(double price) { return price / 2; }
          |            ^~~~~

**How to think about it.** The base has `apply(double) const`. The
derived class has `apply(double)` without `const`. For C++, these are
two different functions, so nothing was replaced. `show` calls the one
it knows, which returns the full price.

Read the warning word by word. "Was hidden" means: `HalfPrice` has a
function with the same name, but not the same signature. The note
`by ...` names that function, on line 17. The `const`
after the parameter list is part of the signature, just like the
parameter types. The warning `-Woverloaded-virtual` is part of `-Wall`
from g++ 13 on. Without `-Wall`, there is no message at all, and the
program prints 100.

Trace the call:

| Step | What happens |
|---|---|
| `show(HalfPrice{})` | `discount` refers to a `HalfPrice`, with the static type `const Discount&` |
| `discount.apply(100)` | the object is `const`, so only a `const` function can be called |
| look up `apply` in the table of `HalfPrice` | it has no replacement for `apply(double) const`, so the entry is still the one of `Discount` |
| result | 100 |

The fix is to add the `const`, and `override` with it:

```cpp
class HalfPrice : public Discount {
public:
    double apply(double price) const override { return price / 2; }
};
```

    half price: 50

With `override` in the original, this would have been an error in place
of a warning. That is what `override` is for.

**Common mistakes.**

- Removing `const` from the base class in place of adding it to the
  derived one. That also makes the warning go away, but now `show` with
  its `const Discount&` cannot call `apply` at all.

## Problem 3 — Triangle

**How to think about it.** Copy the shape of `Square`: a constructor
that stores the measurements, `area`, and `name`. The signatures must be
exactly the ones in `Shape`, `const` included. Write `override` on both,
then the compiler checks that for you.

```cpp
class Triangle : public Shape {
public:
    Triangle(double base, double height) : base_(base), height_(height) {}
    double area() const override { return base_ * height_ / 2; }
    std::string name() const override { return "triangle"; }

private:
    double base_;
    double height_;
};
```

The total is the sum pattern: a variable before the loop and
`total += shape->area();` inside.

```cpp
double total = 0;
for (const auto& shape : shapes) {
    std::cout << std::format("{}: {:.2f}\n", shape->name(), shape->area());
    total += shape->area();
}
std::cout << std::format("total: {:.2f}\n", total);
```

    square: 9.00
    triangle: 12.00
    total: 21.00

`total` is a `double`, like the areas. With `int total`, each `+=`
would cut off the fractions, and a triangle with an area of 7.5 would
count as 7.

**Common mistakes.**

- Forgetting `const` on `area`, and also `override`. Then the class
  does not replace `area() const`, and stays abstract.
- `int total = 0;`, which cuts off the fractions of every area.

`exercises/25/homework/solutions/03-add-triangle-wrong.cpp` makes the
first mistake. Only the lines of the compiler output that matter are
shown:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o add-triangle-wrong exercises/25/homework/solutions/03-add-triangle-wrong.cpp
```

Output:

    exercises/25/homework/solutions/03-add-triangle-wrong.cpp:16:20: warning: ‘virtual double Shape::area() const’ was hidden [-Woverloaded-virtual=]
       16 |     virtual double area() const = 0;
    /usr/include/c++/15/bits/unique_ptr.h:1084:30: error: invalid new-expression of abstract class type ‘Triangle’
    exercises/25/homework/solutions/03-add-triangle-wrong.cpp:20:7: note:   because the following virtual functions are pure within ‘Triangle’:
    exercises/25/homework/solutions/03-add-triangle-wrong.cpp:16:20: note:     ‘virtual double Shape::area() const’
       16 |     virtual double area() const = 0;

The warning is the cause: the function without `const` hides the one in
`Shape`. The error is the result: `area() const` is still pure in
`Triangle`, so `Triangle` is abstract and `make_unique` cannot create
one. When two messages appear, the first one is often the reason for the
second.

## Challenge — Strategies

**How to think about it.** The game only needs one thing from a player:
a move. How the player decides is its own business. The solution adds a
second function, `see`, with which a player learns what the opponent
did. Players that do not care inherit the empty version.

```cpp
class Player {
public:
    virtual ~Player() = default;
    virtual Move choose() = 0;
    virtual void see(Move) {}  // called with the opponent's move
};

class AlwaysRock : public Player {
public:
    Move choose() override { return Move::rock; }
};

class Random : public Player {
public:
    Move choose() override { return static_cast<Move>(pick_(generator_)); }

private:
    std::mt19937 generator_{std::random_device{}()};
    std::uniform_int_distribution<int> pick_{0, 2};
};

// Plays what would have won the round before.
class BeatLast : public Player {
public:
    Move choose() override { return next_; }
    void see(Move move) override { next_ = winner_against(move); }

private:
    Move next_ = Move::paper;
};
```

Some choices in this design:

- `choose` is pure virtual: every player must decide somehow. `see` has
  an empty body: most players may ignore it. A base class can mix both
  kinds.
- `choose` is not `const`. `Random` changes its generator with every
  call, and `BeatLast` could keep a history. A `const` function would
  forbid that.
- The generator is a member of `Random`, created once. A new
  `std::mt19937` in every call to `choose` would cost more and gain
  nothing.

The function that runs the game uses only `Player&`:

```cpp
void play(Player& a, Player& b, int rounds) {
    int wins_a = 0;
    int wins_b = 0;
    for (int i = 0; i < rounds; ++i) {
        Move move_a = a.choose();
        Move move_b = b.choose();
        if (move_a == winner_against(move_b)) {
            ++wins_a;
        } else if (move_b == winner_against(move_a)) {
            ++wins_b;
        }
        a.see(move_b);
        b.see(move_a);
    }
    std::cout << wins_a << " : " << wins_b << "\n";
}
```

One run printed:

    0 : 1000
    337 : 356

The first line is `AlwaysRock` against `BeatLast`. Trace the first
rounds:

| Round | `AlwaysRock` | `BeatLast` (`next_`) | Winner | `BeatLast` sees | New `next_` |
|---|---|---|---|---|---|
| 1 | rock | paper | BeatLast | rock | paper |
| 2 | rock | paper | BeatLast | rock | paper |
| 3 | rock | paper | BeatLast | rock | paper |

`BeatLast` starts with paper, which happens to beat rock, and from then
on it always plays what beats the last move. Against a player who never
changes, that wins every round. If it started with scissors, it would
lose the first round and win all the others. Against random moves, no
strategy has an advantage: the second line differs from run to run, and
both numbers stay near a third of 1000.

`play` takes `Player&`, so here no `unique_ptr` is needed. The players
are normal variables in `main`, and they live until `main` ends. A
`unique_ptr` is only needed when the program creates players whose type
it learns while running, for example from the command line.

**Common mistakes.**

- Calling `see` before both players have chosen. Then `b` would see the
  move of `a` before choosing, and `BeatLast` could cheat. The loop first
  takes both moves, then tells each player the other one.
- Writing `play(Player a, Player b, ...)`. `Player` is abstract, so this
  does not compile. If it were not abstract, the players would be
  sliced and play with the base version.
