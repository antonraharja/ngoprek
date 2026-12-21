# 05. Variables and types — Homework solutions

The solution files are in `exercises/05/homework/solutions/`.

## Problem 1 — Pick the type

**How to think about it.** Ask what kind of value it is. Text is a
`std::string`. Something you count is an `int`. Something you measure
is a `double`. A yes/no question is a `bool`. One single character is a
`char`.

Go through the list with that question:

| Item | Kind of value | Type |
|---|---|---|
| a city name | text | `std::string` |
| a temperature such as 31.5 | measured, has decimals | `double` |
| the number of students | counted | `int` |
| whether it is raining | yes or no | `bool` |
| a seat letter | one character | `char` |

Then pick names that say what each value means. `is_raining` reads like
a yes/no question, which is a common style for `bool` names.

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

`std::boolalpha` is sent once, before the first line, so the `bool`
prints as `false` instead of `0`.

**Common mistakes.**

- `char seat = "C";`. Double quotes make a string. A `char` needs single
  quotes. From `exercises/05/14-char-quotes-error.cpp`:

      exercises/05/14-char-quotes-error.cpp: In function ‘int main()’:
      exercises/05/14-char-quotes-error.cpp:10:17: error: invalid conversion from ‘const char*’ to ‘char’ [-fpermissive]
         10 |     char seat = "C";
            |                 ^~~
            |                 |
            |                 const char*

  `"C"` is quoted text, whose basic type is `const char*`, as in the
  `auto` example of the chapter. A `char` holds one character code, and
  g++ refuses to turn text into one.

- A phone number or postcode as an `int`. You never calculate with it,
  and a leading 0 would be lost. Use a string.
- A temperature as an `int`. `int temperature = 31.5;` compiles and
  silently stores 31, as the chapter showed.

## Problem 2 — Swap

**How to think about it.** As soon as you write `left = right;`, the old
value of `left` is gone. Save it first.

Think of two cups, one with tea and one with coffee. To exchange the
drinks you need a third, empty cup. The same is true here: a third
variable holds one value while the other one is moved.

**A wrong attempt.** `exercises/05/15-wrong-swap.cpp` tries it with only
two variables:

```cpp
left = right;
right = left;
```

Output:

    left: coffee, right: coffee

Trace it line by line:

| Line | `left` | `right` |
|---|---|---|
| start | tea | coffee |
| `left = right;` | coffee | coffee |
| `right = left;` | coffee | coffee |

After the first assignment, `tea` exists nowhere in the program. The
second line copies `coffee` back to where it came from. Changing the
order of the two lines does not help: then both end up as `tea`.

The fix saves `left` before it is overwritten:

```cpp
std::string saved = left;
left = right;
right = saved;
```

| Line | `left` | `right` | `saved` |
|---|---|---|---|
| `std::string saved = left;` | tea | coffee | tea |
| `left = right;` | coffee | coffee | tea |
| `right = saved;` | coffee | tea | tea |

**Common mistakes.**

- `left = right; right = left;`. Both end up as `coffee`, as the trace
  above shows.
- `std::string saved = "tea";`. It works for these two values, but the
  problem said not to type them again. A swap has to work for whatever
  the variables hold.

The standard library does this for you: `std::swap(left, right);`, from
`<utility>`. It is still worth knowing how it works, because the same
"save it first" idea comes back whenever one step would destroy a value
that a later step needs.

## Problem 3 — Name things

**How to think about it.** Three values never change: the price, the
number of tickets and the discount. The total does change, so it cannot
be `const`.

Start by working out what each value means. `a * b` is printed as the
price of tickets, so one of them is a price and the other a count.
Which is which is not written anywhere. That is exactly the problem
with names like `a` and `b`: the reader has to guess. Here 25 is the
price and 4 the count, because the problem says "tickets".

| Old | New | Changes? |
|---|---|---|
| `a` | `price_per_ticket` | no, `constexpr` |
| `b` | `ticket_count` | no, `constexpr` |
| `10` | `discount` | no, `constexpr` |
| `c` | `total` | yes, it is lowered by the discount |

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
the cheapest ways to make code readable. They also make changes safer.
If the discount changes to 15, you change one line at the top, instead
of searching the program for every `10` and deciding which ones mean
the discount.

The output is the same as before, 100 and then 90. That is the point of
this kind of change: the program does the same thing, but it is easier
to read.

**Common mistakes.**

- Making `total` `const` as well. The line `total = total - discount;`
  then fails with the same "read-only variable" error as in the chapter.
- Names that describe the type instead of the meaning, such as
  `number1`. The reader already knows it is a number.

## Challenge — Game state

**How to think about it.** List what can change: the gold, the potions
and the door. Each event is then a few assignments. The name and the
price stay the same.

| Value | Type | Changes? |
|---|---|---|
| hero's name | `std::string` | no, `const` |
| potion price | `int` | no, `constexpr` |
| gold | `int` | yes |
| potions | `int` | yes |
| door open | `bool` | yes |

Then follow the events in order and write down what each one changes:

| Event | `gold` | `potions` | `door_open` |
|---|---|---|---|
| start | 50 | 0 | false |
| buy a potion | 50 - 30 = 20 | 1 | false |
| open the chest | 20 * 2 = 40 | 1 | true |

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

The order of the events matters. If the gold were doubled first and the
potion bought afterwards, Arif would end with 50 * 2 - 30 = 70 gold
instead of 40. The program runs the assignments in the order they are
written, so the code must follow the story.

The complete file prints the state three times with the same long
statement. Chapter 12 shows how a function removes that repetition.

**Common mistakes.**

- Typing `20` and `40` into the program instead of calculating them. If
  the starting gold changes, those numbers are wrong.
- `int potions = 0;` and then `potions = 1;` when buying. It gives the
  right output here, but a second potion would also set it to 1.
  `potions = potions + 1;` describes the event: one more potion.
- Forgetting `std::boolalpha`, so the door prints as `0` and `1`. That
  is the same value, but the expected output shows `false` and `true`.
