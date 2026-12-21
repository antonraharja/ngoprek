# 18. Classes

With a struct, anyone can change any member at any time. For a point on
a map that is fine. For a bank account it is not: no code should be able
to set the balance to whatever it likes. A **class** controls what may
be done with its data.

## A class with rules

```cpp
class Account {
public:
    explicit Account(std::string owner) : owner_(std::move(owner)) {}

    bool deposit(int amount) {
        if (amount <= 0) {
            return false;
        }
        balance_ += amount;
        return true;
    }

    bool withdraw(int amount) {
        if (amount <= 0 || amount > balance_) {
            return false;
        }
        balance_ -= amount;
        return true;
    }

    int balance() const { return balance_; }
    const std::string& owner() const { return owner_; }

private:
    std::string owner_;
    int balance_ = 0;
};
```

```cpp
Account account("Keiko");
account.deposit(100);

if (!account.withdraw(250)) {
    std::cout << "Not enough money.\n";
}
account.withdraw(30);
std::cout << account.owner() << " has " << account.balance() << "\n";
```

    Not enough money.
    Keiko has 70

What is new:

- **`public:`** is what everyone may use. **`private:`** is only for the
  class itself.
- Functions inside the class are **member functions**. They are called
  with a dot and can use the private members directly.
- The names of private members end in `_`. That is a convention of this
  book, so you can tell them from parameters.

The only ways to change the balance are `deposit` and `withdraw`, and
both check the amount. So the balance can never be negative. A rule that
always holds for a class is called an **invariant**. Protecting one is
the main reason to use a class.

Going around the rules does not compile. From
`exercises/18/02-private-error.cpp`:

    exercises/18/02-private-error.cpp: In function ‘int main()’:
    exercises/18/02-private-error.cpp:18:13: error: ‘int Counter::value_’ is private within this context
       18 |     counter.value_ = 1000;
          |             ^~~~~~

## const member functions

`int balance() const` promises that the function does not change the
object. That matters: through a `const Account&`, only `const` functions
can be called. Put `const` on every member function that only looks.

## The constructor

A **constructor** runs when an object is created. It has the name of the
class and no return type:

```cpp
explicit Account(std::string owner) : owner_(std::move(owner)) {}
```

The part after the `:` is the **member initialiser list**. It gives the
members their first values. `balance_` is not in it, so it uses its
default, 0.

`std::move(owner)` hands the text over to `owner_` in place of copying
it again. Chapter 23 explains it. `owner_(owner)` would work as well.

`explicit` prevents the compiler from turning a string into an account
by accident. Put it on constructors with one parameter.

An `Account` without an owner makes no sense, and now there is no way to
create one: `Account account;` does not compile.

## Hiding the details

```cpp
class Dice {
public:
    explicit Dice(int sides) : distribution_(1, sides) {}

    int roll() { return distribution_(generator_); }

private:
    std::mt19937 generator_{std::random_device{}()};
    std::uniform_int_distribution<int> distribution_;
};
```

Compare this with Chapter 11. All the parts of `<random>` are inside,
and the user only sees `die.roll()`. If you later change how the numbers
are made, no other code has to change. This separation between what a
class does and how it does it is called **encapsulation**.

`roll` is not `const`, because the generator changes with each number.

## struct or class?

In C++ they are almost the same. The only difference is that members of
a `struct` are public by default and those of a `class` are private. The
common convention is:

- **`struct`** for plain data, where any combination of values is fine.
- **`class`** when there are rules to protect.

Not everything needs a class. Functions and structs are a good design
too.

::: try-this
Add a member function `transfer_to(Account& other, int amount)` to
`Account`. Use `withdraw` and `deposit`, and return whether it worked.
:::

## Homework

::: homework
### Problem 1 — Counter

Open `exercises/18/homework/01-counter.cpp`. Write a class `Counter`
with `increment()`, `reset()` and `value()`. It must be impossible to
set the value to something else from outside.

### Problem 2 — Thermostat

Open `exercises/18/homework/02-thermostat.cpp`. Turn the struct into a
class that keeps the temperature between 10 and 30. A value outside that
range becomes the nearest limit.

### Problem 3 — Playlist

Open `exercises/18/homework/03-playlist.cpp`. Write a class `Playlist`
with `add(song)`, `current()` and `next()`. After the last song comes
the first. An empty playlist must not crash.

### Challenge — Tic-tac-toe board

Open `exercises/18/homework/04-tic-tac-toe.cpp`. Write a class `Board`
with `place(row, column, mark)`, which refuses squares that are taken or
outside the board, `winner()` and `print()`.
:::

Stuck or finished? Open the
[homework solutions page](18-classes-solutions.html).
