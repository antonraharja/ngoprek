# 25. Inheritance

A drawing program has circles, rectangles and more shapes to come. Each
calculates its area differently, but the program wants to treat them all
the same. **Inheritance** makes that possible.

## An interface

A **base class** says what all shapes can do:

```cpp
class Shape {
public:
    virtual ~Shape() = default;
    virtual double area() const = 0;
    virtual std::string name() const = 0;
};
```

- `virtual` means: classes built on this one may have their own version.
- `= 0` means: there is no version here, so they **must** have one. Such
  a function is **pure virtual**, and a class with one is **abstract**.
  You cannot create a plain `Shape`, which makes sense, because a shape
  of no kind has no area.
- The virtual destructor is needed when objects are destroyed through a
  pointer to the base. Give every base class one.

A **derived class** fills in the rest:

```cpp
class Circle : public Shape {
public:
    explicit Circle(double radius) : radius_(radius) {}
    double area() const override { return std::numbers::pi * radius_ * radius_; }
    std::string name() const override { return "circle"; }

private:
    double radius_;
};
```

Read `: public Shape` as "is a shape". `override` tells the compiler
that you mean to replace a virtual function. If the name or the types do
not match, you get an error. Always write it.

## One call, many behaviours

```cpp
void print(const Shape& shape) {
    std::cout << std::format("{}: {:.2f}\n", shape.name(), shape.area());
}
```

```cpp
std::vector<std::unique_ptr<Shape>> shapes;
shapes.push_back(std::make_unique<Circle>(1.5));
shapes.push_back(std::make_unique<Rectangle>(4, 2.5));

for (const auto& shape : shapes) {
    print(*shape);
}
```

    circle: 7.07
    rectangle: 10.00

`print` only knows `Shape`. Which `area` runs is decided while the
program runs, by the real type of the object. This is **polymorphism**.
A new shape needs no change in `print` or in the loop.

It only works through a reference or a pointer. A `std::vector<Shape>`
would have to hold plain shapes. That is why the vector holds
`unique_ptr`s.

## A base class with data

A base class may also have data and normal functions, which the derived
classes get for free:

```cpp
class Monster {
public:
    Monster(std::string name, int health) : name_(std::move(name)), health_(health) {}
    virtual ~Monster() = default;

    virtual int attack() const { return 5; }

    void hurt(int damage) { health_ -= damage; }
    bool alive() const { return health_ > 0; }
    const std::string& name() const { return name_; }

private:
    std::string name_;
    int health_;
};

class Slime : public Monster {
public:
    Slime() : Monster("Slime", 20) {}
};

class Dragon : public Monster {
public:
    Dragon() : Monster("Dragon", 120) {}
    int attack() const override { return 4 * Monster::attack(); }
};
```

    Slime attacks with 5, but it is defeated
    Dragon attacks with 20

- The constructor of `Slime` calls the one of `Monster` in its
  initialiser list.
- `attack` is virtual with a default. `Slime` keeps it, `Dragon`
  replaces it and calls the original with `Monster::attack()`.
- `hurt` is not virtual. It works the same for all monsters.

## Inheritance or a member?

Use inheritance for "is a": a circle *is a* shape. Use a member for "has
a": a car *has an* engine, so `Car` gets a member of type `Engine`. If
you are in doubt, use a member. Deep family trees of classes are hard to
change.

When all the types are known beforehand, there is another way.
`std::variant<Circle, Rectangle>` holds exactly one of the listed types,
with no base class and no pointers. See `exercises/25/03-variant.cpp`
for the same program in that style.

::: try-this
Add a class `Ghost` to `exercises/25/02-base-data.cpp` that attacks with
15. Which parts of the program did you not have to touch?
:::

## Homework

::: homework
### Problem 1 — Animals

Open `exercises/25/homework/01-animals.cpp`. Write an abstract class
`Animal` with `sound()`, and two animals. Put them in one vector and let
each make its sound.

### Problem 2 — The wrong function

`exercises/25/homework/02-missing-override.cpp` should print
`half price: 50` but prints 100. Read the compiler's warning, explain
what happened, and fix it.

### Problem 3 — Triangle

Open `exercises/25/homework/03-add-triangle.cpp`. Add a `Triangle`. Its
area is base times height divided by 2. Then print the total area of all
shapes.

### Challenge — Strategies

Open `exercises/25/homework/04-game-of-strategies.cpp`. Let computer
players play rock, paper, scissors against each other. Write an abstract
class `Player` with `choose()`, and at least two strategies, such as
"always rock" and "random". Play 1000 rounds and print the score.
:::

Stuck or finished? Open the
[homework solutions page](25-inheritance-solutions.html).
