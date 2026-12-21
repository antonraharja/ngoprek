# 25. Inheritance

A drawing program has circles, rectangles and more shapes to come. Each
calculates its area differently, but the program wants to treat them all
the same: put them in one list, print them, add up their areas.
**Inheritance** makes that possible.

Without it, you would need a separate vector for each kind of shape, and
every loop would exist once per kind. Or you would give one struct a
field `kind` and write `if (kind == "circle") ... else if ...` in every
function that touches a shape. Adding a triangle would then mean
finding and changing all of those places. Miss one, and the triangle is
silently treated as something else. With inheritance, a new shape is a
new class, and the code that uses shapes does not change.

The chapter has four ideas you need for the rest of the book: a base
class with `virtual` functions and derived classes that `override`
them, calls through a reference or a pointer that reach the version of
the real type, a `std::vector` of `std::unique_ptr<Base>` for objects
of different classes, and a virtual destructor in every base class.
Chapter 27 builds its exceptions on the same idea. Two parts only add
detail: the paragraph on the size of the hidden pointer and the section
"Another way: std::variant". Both are marked; skip them on a first
reading if the chapter feels like a lot. The homework does not need
them.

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
  pointer to the base. Give every base class one. The section "Making and
  destroying" below shows what happens without it.

A class like this, with only pure virtual functions besides its virtual
destructor, and no data, is called an **interface**. It is a promise: every shape can tell its area
and its name. It says nothing about how.

The compiler enforces the "cannot create" rule.
`exercises/25/04-abstract-error.cpp` tries to make a plain `Shape`:

    exercises/25/04-abstract-error.cpp: In function ‘int main()’:
    exercises/25/04-abstract-error.cpp:16:11: error: cannot declare variable ‘shape’ to be of abstract type ‘Shape’
       16 |     Shape shape;
          |           ^~~~~
    exercises/25/04-abstract-error.cpp:9:7: note:   because the following virtual functions are pure within ‘Shape’:
        9 | class Shape {
          |       ^~~~~
    exercises/25/04-abstract-error.cpp:12:20: note:     ‘virtual double Shape::area() const’
       12 |     virtual double area() const = 0;
          |                    ^~~~

The first line says what is wrong, and the notes say why: `area` is
still pure in `Shape`. The same message appears for a derived class
that forgets to write one of the pure virtual functions. A `Circle`
without `area` would also be abstract, and the note would list the
missing function. That makes the message a checklist of what you still
have to write.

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

Read `: public Shape` as "is a shape". A `Circle` now has everything
`Shape` has, plus its own member `radius_`. It writes both pure virtual
functions, so it is not abstract, and you can create circles.

`override` tells the compiler that you mean to replace a virtual
function. If the name or the types do not match, you get an error.
Always write it. Here is a misspelled name, in
`exercises/25/05-override-typo.cpp`. Its `Shape` is not abstract:
`area` has a version that returns 0, so a class without its own `area`
can still be created:

```cpp
class Shape {
public:
    virtual ~Shape() = default;
    virtual double area() const { return 0; }
};

class Square : public Shape {
public:
    double aera() const override { return 4; }
};
```

    exercises/25/05-override-typo.cpp:17:12: error: ‘double Square::aera() const’ marked ‘override’, but does not override
       17 |     double aera() const override { return 4; }
          |            ^~~~

Without `override`, this compiles. `Square` then simply has one more
function, `aera`, nobody calls it, and every square reports the area of
the base class: 0. Problem 2 of the homework shows a version of this
mistake where only a `const` is missing.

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
program runs, by the real type of the object. This is **polymorphism**,
Greek for "many forms". A new shape needs no change in `print` or in the
loop.

### What `virtual` changes

Two types matter for every call through a reference or a pointer:

- The **static type**: what the code says. In `print`, `shape` is a
  `const Shape&`. The compiler knows this while compiling.
- The **dynamic type**: what the object really is, a `Circle` or a
  `Rectangle`. This is only known while the program runs.

For a normal function, the compiler picks the version from the static
type. For a virtual function, the program picks it from the dynamic
type, at the moment of the call. `exercises/25/06-virtual-or-not.cpp`
has one function of each kind with the same name in both classes:

```cpp
class Shape {
public:
    virtual ~Shape() = default;
    std::string kind() const { return "shape"; }             // normal
    virtual std::string name() const { return "shape"; }     // virtual
};

class Circle : public Shape {
public:
    std::string kind() const { return "circle"; }
    std::string name() const override { return "circle"; }
};

void describe(const Shape& shape) {
    std::cout << "kind: " << shape.kind() << ", name: " << shape.name() << "\n";
}

int main() {
    Circle circle;
    std::cout << "kind: " << circle.kind() << ", name: " << circle.name() << "\n";
    describe(circle);
```

    kind: circle, name: circle
    kind: shape, name: circle

| Where the calls are | Static type | Dynamic type | `kind()` (normal) | `name()` (virtual) |
|---|---|---|---|---|
| `main`, on `circle` | `Circle` | `Circle` | `circle` | `circle` |
| `describe`, through `shape` | `Shape` | `Circle` | `shape` | `circle` |

Called directly on the circle, both say `circle`. Called through the
`Shape&` in `describe`, only the virtual one does. The normal `kind` in
`Circle` does not replace anything. It only **hides** the one in
`Shape` when you call it on a `Circle`. This is a quiet source of bugs:
there is no warning, because hiding a function is allowed.

### How the program finds the right function

You do not need this to use `virtual`, but it explains the rules. For
every class with virtual functions, the compiler makes a small table
with the addresses of that class's versions: one table for `Circle`,
one for `Rectangle`. Every object of such a class gets a hidden pointer
to the table of its own class. A virtual call follows that pointer and
calls the function it finds there.

*Detail; you can skip this paragraph on a first reading.* The hidden
pointer takes space. `exercises/25/10-hidden-pointer.cpp` prints the
size of two classes, `Plain` and `WithVirtual`, with `sizeof` from
Chapter 21. On 64-bit Linux, a pointer is 8
bytes:

    Plain:       8 bytes
    WithVirtual: 16 bytes

Both classes hold one `double`. The one with virtual functions is twice
as large. For a few hundred shapes this does not matter. It is the
reason C++ does not make every function virtual by default: you only
pay for it where you ask for it.

### Only through a reference or a pointer

Polymorphism only works through a reference or a pointer. A
`std::vector<Shape>` would have to hold plain shapes, and you cannot
put anything into one, because an abstract `Shape` cannot be created.
That is why the vector holds `unique_ptr`s: each one points to a
circle or a rectangle that lives on the heap, and the vector only stores
the pointers, which all have the same size.

With a base class that is not abstract, copying into a base object
compiles, and it is a trap. `exercises/25/07-slicing.cpp` passes a
dragon in two ways:

```cpp
void by_reference(const Monster& monster) {
    std::cout << "by reference: " << monster.attack() << "\n";
}

void by_value(Monster monster) {
    std::cout << "by value:     " << monster.attack() << "\n";
}

int main() {
    Dragon dragon;
    by_reference(dragon);
    by_value(dragon);

    Monster copy = dragon;
    std::cout << "copy:         " << copy.attack() << "\n";
```

    by reference: 20
    by value:     5
    copy:         5

A `Monster` variable has room for a `Monster` and nothing more. Copying
a `Dragon` into it copies only the `Monster` part and cuts the rest
off. This is called **slicing**. The copy is a real `Monster`, its
hidden pointer points to the table of `Monster`, and it attacks with 5.
Pass objects of a class family as `const Base&`, or hold them in a
`std::unique_ptr<Base>`.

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

int main() {
    std::vector<std::unique_ptr<Monster>> monsters;
    monsters.push_back(std::make_unique<Slime>());
    monsters.push_back(std::make_unique<Dragon>());

    for (const auto& monster : monsters) {
        monster->hurt(30);
        std::cout << monster->name() << " attacks with " << monster->attack()
                  << (monster->alive() ? "" : ", but it is defeated") << "\n";
    }
```

    Slime attacks with 5, but it is defeated
    Dragon attacks with 20

- The constructor of `Slime` calls the one of `Monster` in its
  initialiser list. `name_` and `health_` are private to `Monster`, so
  `Slime` cannot set them itself. It hands the values to the constructor
  that may.
- `attack` is virtual with a default. `Slime` keeps it, `Dragon`
  replaces it and calls the original with `Monster::attack()`. Without
  `Monster::`, the call would be `attack()` of `Dragon` again, which
  would call itself forever.
- `hurt` is not virtual. It works the same for all monsters, so there
  is no reason to let a derived class change it.

Trace the loop. Both monsters take 30 damage:

| Monster | Health before | After `hurt(30)` | `attack()` runs | Printed |
|---|---|---|---|---|
| Slime | 20 | -10 | `Monster::attack` | 5, defeated |
| Dragon | 120 | 90 | `Dragon::attack` | 4 * 5 = 20 |

::: note
Besides `public` and `private` there is `protected`: members that the
class itself and its derived classes may use, but no one else. It is
tempting for data, so that `Dragon` could change `health_` directly.
Prefer `private` data with functions such as `hurt`. Then the rules for
health stay in one place, in `Monster`.
:::

## Making and destroying

An object of a derived class is built in layers. The base part is made
first, then the derived part. Destruction runs the other way round.
`exercises/25/08-lifetime.cpp` prints a line in each constructor and
destructor:

```cpp
class Monster {
public:
    Monster() { std::cout << "Monster part made\n"; }
    virtual ~Monster() { std::cout << "Monster part destroyed\n"; }
};

class Dragon : public Monster {
public:
    Dragon() { std::cout << "Dragon part made\n"; }
    ~Dragon() { std::cout << "Dragon part destroyed\n"; }
};

int main() {
    std::unique_ptr<Monster> monster = std::make_unique<Dragon>();
    std::cout << "-- using the dragon --\n";
```

    Monster part made
    Dragon part made
    -- using the dragon --
    Dragon part destroyed
    Monster part destroyed

This order is what you would choose yourself. The `Dragon` constructor
may use everything in `Monster`, so `Monster` must be ready. The
`Dragon` destructor may still use `Monster`, so `Monster` must be
destroyed last.

The `unique_ptr` has the type `std::unique_ptr<Monster>`. When it
destroys the object, it calls the destructor through a `Monster*`. That
destructor call is a call like any other: because it is virtual, the
program looks up the destructor of the real type, `Dragon`, which then
continues with the one of `Monster`.

`exercises/25/09-forgotten-destructor.cpp` is the same program without
`virtual` before `~Monster`. It compiles without a warning:

    Monster part made
    Dragon part made
    -- using the dragon --
    Monster part destroyed

The `Dragon` part was never destroyed. If it owned a string or a vector,
that memory would leak. The C++ standard calls this undefined behaviour,
so it is not even certain that the output stays this harmless. One word
in the base class prevents it: `virtual ~Monster() = default;`.

::: note
Two more rules for class families. A virtual function called in a
constructor or a destructor does not reach the derived version. While
the `Monster` part is being made, the `Dragon` part does not exist yet,
and while the `Monster` part is destroyed, the `Dragon` part is already
gone. So the call runs the `Monster` version. And a class marked
`final`, as in `class Dragon final : public Monster`, cannot be used as
a base class. A class that tries `: public Dragon` gets the error
"cannot derive from ‘final’ base".
:::

## Inheritance or a member?

Use inheritance for "is a": a circle *is a* shape. Use a member for "has
a": a car *has an* engine, so `Car` gets a member of type `Engine`. If
you are in doubt, use a member. Deep family trees of classes are hard to
change: a change in a base class reaches every class below it, and a
class that inherits from a class that inherits from a third one is hard
to understand without reading all three.

A useful test: could every function of the base class be called on the
derived object, with the result the base class promises? A `Square`
that inherits from a `Rectangle` with `set_width` fails it, because
changing only the width of a square makes it stop being a square.

### Another way: std::variant

*Detail; you can skip this section on a first reading.*

When all the types are known beforehand, there is another way.
`std::variant<Circle, Rectangle>` holds exactly one of the listed types,
with no base class and no pointers. See `exercises/25/03-variant.cpp`
for the same program in that style:

```cpp
struct Circle {
    double radius = 0;
};

struct Rectangle {
    double width = 0;
    double height = 0;
};

using Shape = std::variant<Circle, Rectangle>;

double area(const Circle& c) { return std::numbers::pi * c.radius * c.radius; }
double area(const Rectangle& r) { return r.width * r.height; }

int main() {
    std::vector<Shape> shapes = {Circle{1.5}, Rectangle{4, 2.5}};
    for (const Shape& shape : shapes) {
        std::cout << std::visit([](const auto& s) { return area(s); }, shape) << "\n";
    }
```

    7.06858
    10

`std::visit` looks at which type the variant holds right now and calls
the lambda with it. The lambda has an `auto` parameter, so it works for
both, and the right `area` is chosen by overloading. Chapter 26 shows
that such a lambda is a template: the compiler writes one version of it
for `Circle` and one for `Rectangle`. Each element of the
vector is as large as the largest type in the list, plus a small number
that says which one it holds. No heap and no `unique_ptr` are needed.

| | Inheritance with `virtual` | `std::variant` |
|---|---|---|
| The list of types | open: anyone can add a class later | fixed in one line |
| Storage | through a pointer or a reference | the value itself |
| A new type | a new class, nothing else changes | add it to the list, and every visit must handle it |
| A new operation | a new virtual function in every class | a new function, the classes stay the same |
| Typical use | plugins, game objects, strategies | messages, tokens, results of a fixed set of kinds |

Both are good tools. For the rest of this book, inheritance is used
where a program must work with types it does not know yet, such as the
players in the homework.

::: try-this
Add a class `Ghost` to `exercises/25/02-base-data.cpp` that attacks with
15. Which parts of the program did you not have to touch?
:::

::: try-this
In `exercises/25/06-virtual-or-not.cpp`, write `virtual` before `kind`
in `Shape`. Compile and run it. Which line of the output changes? Then
add `override` to `kind` in `Circle`, which is now allowed.
:::

::: try-this
This one goes with the detail paragraph on size. In
`exercises/25/10-hidden-pointer.cpp`, add a second virtual function
to `WithVirtual`. Does the size change? Think about where the addresses
of the functions are stored.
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
