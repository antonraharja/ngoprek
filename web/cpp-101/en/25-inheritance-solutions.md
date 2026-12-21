# 25. Inheritance — Homework solutions

The solution files are in `exercises/25/homework/solutions/`.

## Problem 1 — Animals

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

**Common mistakes.**

- Forgetting `public` in `class Cat : public Animal`. Then nobody
  outside may know that a cat is an animal, and `push_back` does not
  compile.

## Problem 2 — The wrong function

The compiler says:

    exercises/25/homework/02-missing-override.cpp:12:20: warning: ‘virtual double Discount::apply(double) const’ was hidden [-Woverloaded-virtual=]
       12 |     virtual double apply(double price) const { return price; }
          |                    ^~~~~

**How to think about it.** The base has `apply(double) const`. The
derived class has `apply(double)` without `const`. For C++, these are
two different functions, so nothing was replaced. `show` calls the one
it knows, which returns the full price.

```cpp
class HalfPrice : public Discount {
public:
    double apply(double price) const override { return price / 2; }
};
```

With `override` in the original, this would have been an error in place
of a warning. That is what `override` is for.

## Problem 3 — Triangle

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

    square: 9.00
    triangle: 12.00
    total: 21.00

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
class Copycat : public Player {
public:
    Move choose() override { return next_; }
    void see(Move move) override { next_ = winner_against(move); }

private:
    Move next_ = Move::paper;
};
```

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
    333 : 315

After the first round, `Copycat` wins every time against a player who
never changes. Against
random moves, no strategy has an advantage.

`play` takes `Player&`, so here no `unique_ptr` is needed. The players
are normal variables.
