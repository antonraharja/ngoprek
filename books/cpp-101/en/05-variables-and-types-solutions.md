# 05. Variables and types — Homework solutions

The solution files are in `exercises/05/homework/solutions/`.

## Problem 1 — Pick the type

**How to think about it.** Ask what kind of value it is. Text is a
`std::string`. Something you count is an `int`. Something you measure
is a `double`. A yes/no question is a `bool`. One single character is a
`char`.

```cpp
std::string city = "Bandung";
double temperature = 31.5;
int student_count = 32;
bool is_raining = false;
char seat = 'C';

std::cout << std::boolalpha;
std::cout << "City: " << city << "\n";
std::cout << "Temperature: " << temperature << "\n";
std::cout << "Students: " << student_count << "\n";
std::cout << "Raining: " << is_raining << "\n";
std::cout << "Seat: " << seat << "\n";
```

**Common mistakes.**

- `char seat = "C";`. Double quotes make a string. A `char` needs single
  quotes.
- A phone number or postcode as an `int`. You never calculate with it,
  and a leading 0 would be lost. Use a string.

## Problem 2 — Swap

**How to think about it.** As soon as you write `left = right;`, the old
value of `left` is gone. Save it first.

```cpp
std::string saved = left;
left = right;
right = saved;
```

**Common mistakes.**

- `left = right; right = left;`. Both end up as `coffee`. Trace it and
  you will see why.

The standard library does this for you: `std::swap(left, right);`, from
`<utility>`.

## Problem 3 — Name things

**How to think about it.** Three values never change: the price, the
number of tickets and the discount. The total does change, so it cannot
be `const`.

```cpp
constexpr int price_per_ticket = 25;
constexpr int ticket_count = 4;
constexpr int discount = 10;

int total = price_per_ticket * ticket_count;
std::cout << total << "\n";
total = total - discount;
```

The plain `10` has become a name too. Numbers with no explanation in the
middle of the code are called **magic numbers**. Naming them is one of
the cheapest ways to make code readable.

## Challenge — Game state

**How to think about it.** List what can change: the gold, the potions
and the door. Each event is then a few assignments. The name and the
price stay the same.

```cpp
constexpr int potion_price = 30;
const std::string hero = "Arif";
int gold = 50;
int potions = 0;
bool door_open = false;

std::cout << std::boolalpha;
std::cout << hero << ": gold " << gold << ", potions " << potions
          << ", door open " << door_open << "\n";

gold = gold - potion_price;
potions = potions + 1;
std::cout << hero << ": gold " << gold << ", potions " << potions
          << ", door open " << door_open << "\n";

gold = gold * 2;
```

The complete file prints the state three times with the same long
statement. Chapter 12 shows how a function removes that repetition.

**Common mistakes.**

- Typing `20` and `40` into the program instead of calculating them. If
  the starting gold changes, those numbers are wrong.
