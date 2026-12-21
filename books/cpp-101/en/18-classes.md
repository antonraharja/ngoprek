# 18. Classes

With a struct, anyone can change any member at any time. For a point on
a map that is fine. For a bank account it is not: no code should be able
to set the balance to whatever it likes. A **class** controls what may
be done with its data.

## Why a struct is not enough

Here is an account as a struct, with a function that checks every
withdrawal.

From `exercises/18/04-open-account.cpp`:

```cpp
struct Account {
    std::string owner;
    int balance = 0;
};

bool withdraw(Account& account, int amount) {
    if (amount <= 0 || amount > account.balance) {
        return false;
    }
    account.balance -= amount;
    return true;
}

int main() {
    Account account{"Keiko", 100};
    withdraw(account, 250);  // refused, as it should be

    account.balance -= 250;  // nothing stops this line
    std::cout << account.owner << " has " << account.balance << "\n";
```

    Keiko has -150

`withdraw` refuses the 250, as it should. But the next line takes the
money anyway, straight from the member. The check exists, but nobody is
forced to use it. In a program of 50 lines you can see this. In a
program of 50,000 lines, written by several people, someone will write
`account.balance -= amount` somewhere, because it is shorter. Then the
balance is negative, and the bug shows up far from the line that caused
it.

The rule "the balance is never negative" needs more than a function
that respects it. It needs a type that makes every other way
impossible.

## A class with rules

From `exercises/18/01-account.cpp`:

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
- `Account(std::string owner) : owner_(std::move(owner)) {}` is the
  **constructor**: it runs when an account is created, and the part
  after the `:` gives `owner_` its first value. `explicit` in front of
  it and `std::move` inside it are explained further down, in "The
  constructor" and "explicit". For now, read the line as "an account is
  created with the name of its owner".
- The `const` after `balance()` and `owner()` promises that these
  functions only read the account. "const member functions" below
  explains why that matters.
- `owner()` returns `const std::string&`, a `const` reference to the
  member `owner_`, so the caller can read the name without a copy but
  cannot change it through the result. That is safe here because the
  name lives as long as the account.
- `Account account("Keiko");` passes the value in parentheses to the
  constructor. Braces, `Account account{"Keiko"};`, do the same here.
  This book uses parentheses for a constructor and braces for a struct
  filled member by member, as in Chapter 17. The two forms can differ:
  `std::vector<int> a(3);` holds three zeros, `std::vector<int> b{3};`
  holds one element, 3.

The only ways to change the balance are `deposit` and `withdraw`, and
both check the amount. So the balance can never be negative. A rule that
always holds for a class is called an **invariant**. Protecting one is
the main reason to use a class.

`withdraw` returns `bool` to say whether it worked. The class does not
print a message itself. Whoever calls it decides what to tell the user.
That keeps the rules of the account apart from the way the program
talks, and the same class works in a program without a terminal.

Going around the rules does not compile. From
`exercises/18/02-private-error.cpp`:

    exercises/18/02-private-error.cpp: In function ‘int main()’:
    exercises/18/02-private-error.cpp:18:13: error: ‘int Counter::value_’ is private within this context
       18 |     counter.value_ = 1000;
          |             ^~~~~~
    exercises/18/02-private-error.cpp:12:9: note: declared private here
       12 |     int value_ = 0;
          |         ^~~~~~

The message says that `value_` is private "within this context". The
context is `main`, named on the first line, and `main` is not part of
the class. The `note:` shows the line where `value_` was declared, in
the `private:` part. The compiler checks this rule while compiling. A
private member costs nothing at run time; the program is exactly as
fast as with a struct. The protection is only for the people
who write and read the code, which is where the bugs come from.

::: note
`private` is about names in the code, not about security. It stops a
programmer from using a member by accident. It does not hide the data
from someone who looks at the program's memory, so it is no place to
keep passwords safe.
:::

## const member functions

`int balance() const` promises that the function does not change the
object. That matters: through a `const Account&`, only `const` functions
can be called. Put `const` on every member function that only looks.

Here is what happens when the `const` is missing. In
`exercises/18/05-const-error.cpp`, `value()` only reads, but it is not
marked `const`, and a function receives the counter as a
`const Counter&`:

```cpp
class Counter {
public:
    void add() { ++value_; }
    int value() { return value_; }  // const is missing

private:
    int value_ = 0;
};

void report(const Counter& counter) {
    std::cout << counter.value() << "\n";
```

    exercises/18/05-const-error.cpp: In function ‘void report(const Counter&)’:
    exercises/18/05-const-error.cpp:19:31: error: passing ‘const Counter’ as ‘this’ argument discards qualifiers [-fpermissive]
       19 |     std::cout << counter.value() << "\n";
          |                  ~~~~~~~~~~~~~^~
    exercises/18/05-const-error.cpp:12:9: note:   in call to ‘int Counter::value()’
       12 |     int value() { return value_; }  // const is missing
          |         ^~~~~

The message needs some translation:

- **`this`** stands for the object a member function is called on. In
  `counter.value()`, it stands for `counter`. Strictly, `this` is a
  pointer to that object; Chapter 19 uses it as `*this`, and Chapter 21
  explains pointers. For reading this message, "the object" is enough.
- **"discards qualifiers"** means that calling the function would drop
  the `const`. The compiler cannot know that `value` only reads, because
  it was not promised. So it refuses.
- The `note:` points at the function that needs the fix.
- `[-fpermissive]` at the end names a g++ option that would turn this
  error into a warning. Do not add it. Fix the code.

Adding `const` after `value()` fixes it. Inside a `const` member
function, the compiler checks the promise: `++value_;` there would be an
error.

The mistake shows up late, often only when someone first passes the
object as a `const` reference. That is why the habit matters: decide
for each member function whether it changes the object, when you write
it.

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

The members are always created in the order in which they are declared
in the class, not in the order of the list. Write the list in the same
order. If you mix them up, `-Wall` warns about it (`-Wreorder`), and a
member that uses another one in its initial value could use it before
it exists.

Why a list after the `:`, and not assignments in the body? By the time
the body `{ ... }` runs, all members already exist. An assignment there
would first create `owner_` empty and then replace its text. The list
creates it with the right value at once. For an `int` the difference is
small. For a member that cannot be changed later, such as a `const`
member, the list is the only way to give it a value that comes from
the constructor's arguments.

An `Account` without an owner makes no sense, and now there is no way to
create one: `Account account;` does not compile. From
`exercises/18/06-no-default.cpp`:

    exercises/18/06-no-default.cpp: In function ‘int main()’:
    exercises/18/06-no-default.cpp:20:13: error: no matching function for call to ‘Account::Account()’
       20 |     Account account;
          |             ^~~~~~~
    exercises/18/06-no-default.cpp:20:13: note: there are 3 candidates
    exercises/18/06-no-default.cpp:12:14: note: candidate 1: ‘Account::Account(std::string)’
       12 |     explicit Account(std::string owner) : owner_(std::move(owner)) {}
          |              ^~~~~~~
    exercises/18/06-no-default.cpp:12:14: note: candidate expects 1 argument, 0 provided
    exercises/18/06-no-default.cpp:10:7: note: candidate 2: ‘constexpr Account::Account(const Account&)’
       10 | class Account {
          |       ^~~~~~~
    exercises/18/06-no-default.cpp:10:7: note: candidate expects 1 argument, 0 provided
    exercises/18/06-no-default.cpp:10:7: note: candidate 3: ‘constexpr Account::Account(Account&&)’
    exercises/18/06-no-default.cpp:10:7: note: candidate expects 1 argument, 0 provided

`Account::Account()` is a constructor with no arguments, which the line
would need. The notes list the constructors that do exist. Candidate 1
is yours, and it "expects 1 argument". Candidates 2 and 3 are
constructors the compiler wrote for this class, to copy and to move an
object; Chapter 23 explains them. Each of them also needs one
argument, and the line gives none.

When you write no constructor at all, the compiler writes one without
arguments for you, which gives each member its default. That is why
`Counter counter;` works. As soon as you write a constructor yourself,
that free one disappears, because the compiler assumes your constructor
says what an object needs.

## explicit

`explicit` prevents the compiler from turning a value into an object by
accident. Here is a class without it.

From `exercises/18/07-implicit.cpp`:

```cpp
class Die {
public:
    Die(int sides) : sides_(sides) {}  // no explicit
    int sides() const { return sides_; }

private:
    int sides_ = 6;
};

void describe(const Die& die) {
    std::cout << "a die with " << die.sides() << " sides\n";
}

int main() {
    Die normal(6);
    describe(normal);
    describe(3);  // meant "three dice"? This makes a die with 3 sides.
```

    a die with 6 sides
    a die with 3 sides

`describe` wants a `Die`, and it gets the number 3. The compiler sees a
constructor that takes an `int`, so it quietly creates a temporary
`Die` with 3 sides and passes that. Perhaps the caller meant "describe
three dice". The program compiles and does something else.

With `explicit`, from `exercises/18/08-explicit-error.cpp`:

    exercises/18/08-explicit-error.cpp: In function ‘int main()’:
    exercises/18/08-explicit-error.cpp:24:14: error: invalid initialization of reference of type ‘const Die&’ from expression of type ‘int’
       24 |     describe(3);
          |              ^
    exercises/18/08-explicit-error.cpp:18:26: note: in passing argument 1 of ‘void describe(const Die&)’
       18 | void describe(const Die& die) {
          |               ~~~~~~~~~~~^~~

The compiler now says that it cannot make a `const Die&` from an `int`.
The conversion still exists, but only when you ask for it.
`describe(Die(6))` still works, because there the `Die` is created on
purpose. Only the hidden conversion is gone. Put `explicit` on
constructors with one parameter, unless the conversion is really what
you want.

## Keeping an invariant

The invariant of `Account` was simple. Here is a class where it takes
more work: a clock that shows the time of day. Internally it stores the
minutes since midnight, and the invariant is "always from 0 to 1439".

From `exercises/18/09-clock.cpp`:

```cpp
class Clock {
public:
    Clock(int hours, int minutes) { set(hours * 60 + minutes); }

    void add_minutes(int minutes) { set(since_midnight_ + minutes); }

    int hours() const { return since_midnight_ / 60; }
    int minutes() const { return since_midnight_ % 60; }
    std::string text() const { return std::format("{:02}:{:02}", hours(), minutes()); }

private:
    static constexpr int minutes_per_day = 24 * 60;

    // Brings any number of minutes into the range 0 to 1439.
    void set(int total) {
        since_midnight_ = (total % minutes_per_day + minutes_per_day) % minutes_per_day;
    }

    int since_midnight_ = 0;  // always 0 to 1439
};
```

```cpp
Clock alarm(6, 30);
std::cout << "alarm      " << alarm.text() << "\n";

alarm.add_minutes(45);
std::cout << "+45 min    " << alarm.text() << "\n";

alarm.add_minutes(-8 * 60);
std::cout << "-8 hours   " << alarm.text() << "\n";

Clock odd(25, 70);
std::cout << "25:70 is   " << odd.text() << "\n";
```

    alarm      06:30
    +45 min    07:15
    -8 hours   23:15
    25:70 is   02:10

Every change goes through the private member function `set`, which
brings any number into the range. A member function can be private
too: it is a helper for the class, and code outside cannot call it.

The constructor calls `set`, although `set` comes further down in the
class. Inside a class that is allowed: the compiler reads the whole
class before it compiles the bodies of the member functions. Outside a
class, as in Chapter 12, a function must be declared before the line
that calls it.

The parameters of the constructor are named `hours` and `minutes`, like
the member functions `hours()` and `minutes()`. Inside the constructor,
the names mean the parameters, and the member functions with the same
names are hidden there. That is allowed, and the constructor does not
need the member functions. The same holds for the parameter `minutes`
of `add_minutes`.

The calculation in `set` handles numbers below 0 as well. In C++, `%`
of a negative number is negative or 0, so one `%` is not enough. The
steps for the `-8 hours` line:

| Step | Value |
|---|---|
| `since_midnight_ + minutes` | 435 − 480 = −45 |
| `% minutes_per_day` | −45 |
| `+ minutes_per_day` | 1395 |
| `% minutes_per_day` | 1395, which is 23:15 |

And for `Clock odd(25, 70)`: 25 × 60 + 70 = 1570, then 130 after the
`%`, then 1570 again after `+ 1440`, then 130, which is 02:10. The
constructor uses `set` as well, so even a strange start time gives a
valid clock.

`static constexpr int minutes_per_day` is a constant that belongs to
the class. `static` means that there is one for the whole class, not
one copy in each object. It is private, because it is a detail of how
the clock counts.

Because every function that changes the clock keeps the invariant, the
other functions can rely on it. `hours()` never has to check whether the
number is valid. That is the benefit of an invariant: it is checked in
a few places and trusted everywhere else.

## Hiding the details

From `exercises/18/03-dice.cpp`:

```cpp
class Die {
public:
    explicit Die(int sides) : distribution_(1, sides) {}

    int roll() { return distribution_(generator_); }

private:
    std::mt19937 generator_{std::random_device{}()};
    std::uniform_int_distribution<int> distribution_;
};
```

```cpp
int main() {
    Die die(6);
    Die big_die(20);
    std::cout << die.roll() << " " << die.roll() << " " << big_die.roll() << "\n";
    return 0;
}
```

    2 4 20

The numbers change on every run.

`std::random_device{}()` is the seed of Chapter 11 in one expression.
`std::random_device{}` creates a temporary `random_device` without a
name, and the `()` after it asks it for one number. The generator
starts from that number. The temporary is destroyed right after that;
it is only needed once.

Compare this with Chapter 11. All the parts of `<random>` are inside,
and the user only sees `die.roll()`. If you later change how the numbers
are made, no other code has to change. This separation between what a
class does and how it does it is called **encapsulation**.

`roll` is not `const`, because the generator changes with each number.

The `Clock` shows the same idea. It could have stored `hours_` and
`minutes_` as two members. Then `add_minutes` would need to carry
minutes over into hours, and hours over midnight. The code that uses
the clock would not notice the difference: it calls `add_minutes`,
`hours()` and `text()` either way. The public functions are a promise;
the private members are a choice you may change later.

| Part of a class | Who sees it | Can change later without breaking other code |
|---|---|---|
| public member functions | everyone | no, every caller depends on them |
| private member functions | the class | yes |
| private data members | the class | yes |

## struct or class?

In C++ they are almost the same. The only difference is that members of
a `struct` are public by default and those of a `class` are private. The
common convention is:

- **`struct`** for plain data, where any combination of values is fine.
- **`class`** when there are rules to protect.

A `Point` with `x` and `y` is a struct: every pair of numbers is a valid
point. A `Clock` is a class: 25:70 is not a valid time, so something
must stop it.

A sign that a class has gone wrong is a pair of functions for every
member, such as `get_balance()` and `set_balance(int)`. A `set_balance`
that accepts any number protects nothing, and the class is a struct
with extra typing. Ask instead what a user needs to do: deposit and
withdraw, not set.

Not everything needs a class. Functions and structs are a good design
too.

::: try-this
In `exercises/18/01-account.cpp`, add a member function
`transfer_to(Account& other, int amount)` to `Account`. Use `withdraw`
and `deposit`, and return whether it worked.
:::

::: try-this
In `exercises/18/09-clock.cpp`, add a member function
`bool is_morning() const` that is true before 12:00. Then remove
`const` from `hours()` and compile. Which functions now fail, and why?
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
the first. An empty playlist must not crash: there, `current()`
returns the text `(empty)`, and `next()` does nothing.

### Challenge — Tic-tac-toe board

Open `exercises/18/homework/04-tic-tac-toe.cpp`. Write a class `Board`
with `place(row, column, mark)`, which refuses squares that are taken or
outside the board, `winner()` and `print()`.
:::

Stuck or finished? Open the
[homework solutions page](18-classes-solutions.html).
