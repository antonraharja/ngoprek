# 17. Structs and enums — Homework solutions

The solution files are in `exercises/17/homework/solutions/`.

## Problem 1 — Rectangle

**How to think about it.** The data goes in the struct. The functions
take one rectangle in place of two loose numbers, so width and height
cannot get swapped in a call.

Start with the question "what is a rectangle made of?" Two whole
numbers, a width and a height. That is the struct. Then ask "what do I
want to know about one?" Its area and whether it is a square. Those are
the functions. Both only read the rectangle, so both take
`const Rectangle&`.

```cpp
struct Rectangle {
    int width = 0;
    int height = 0;
};

int area(const Rectangle& shape) {
    return shape.width * shape.height;
}

bool is_square(const Rectangle& shape) {
    return shape.width == shape.height;
}
```

```cpp
Rectangle screen{1920, 1080};
Rectangle tile{.width = 32, .height = 32};

std::cout << std::boolalpha;
std::cout << area(screen) << " " << is_square(screen) << "\n";
std::cout << area(tile) << " " << is_square(tile) << "\n";
```

    2073600 false
    1024 true

The two rectangles are created in the two ways from the chapter: in
order for the screen, by name for the tile. `std::boolalpha` prints
`true` and `false` in place of 1 and 0.

Compare the version without a struct:

```cpp
int area(int width, int height);
bool is_square(int width, int height);
```

It works, but every call has two numbers of the same type, and nothing
stops `area(height, width)` or `area(width, width)`. For the area the
order happens not to matter. For a function `aspect_ratio(width,
height)` it would, and the mistake would compile without a word. With a
`Rectangle`, the width and the height travel together, and the order is
decided once, where the rectangle is created.

**Common mistakes.**

- `Rectangle screen{1080, 1920};`. That is a portrait screen. Use the
  designated form, `{.width = 1920, .height = 1080}`, when it is not
  obvious which number comes first.
- Taking `Rectangle shape` by value. It works, and for two `int`s the
  copy costs almost nothing, but `const Rectangle&` is the habit to
  build for structs, because most structs are larger.
- Forgetting the semicolon after the struct. The error points at the
  line after the `}`, so look one line up.

## Problem 2 — Weekday

**How to think about it.** `is_weekend` is a comparison. `next_day`
could be a `switch` with seven cases. It is shorter with numbers: inside
an enum, the values are numbered from 0. Convert to `int`, add 1, wrap
around with `%`, convert back.

```cpp
enum class Day { monday, tuesday, wednesday, thursday, friday, saturday, sunday };

bool is_weekend(Day day) {
    return day == Day::saturday || day == Day::sunday;
}

Day next_day(Day day) {
    constexpr int days_per_week = 7;
    return static_cast<Day>((static_cast<int>(day) + 1) % days_per_week);
}
```

    friday: false
    after friday: true
    sunday, then monday: true

The calculation in `next_day` for two days:

| `day` | `static_cast<int>(day)` | `+ 1` | `% 7` | result |
|---|---|---|---|---|
| `friday` | 4 | 5 | 5 | `saturday` |
| `sunday` | 6 | 7 | 0 | `monday` |

The `% 7` is what turns 7 back into 0. Without it, Sunday would become
`static_cast<Day>(7)`, which compiles but is none of the seven days.

This solution depends on the order of the values in the enum. If
someone later writes the days starting with Sunday, `next_day` still
works, but `is_weekend` must also still name the right two days. A
comment above the enum, or the `switch` version, protects against that.
The `switch` is longer, but the compiler warns when a day is missing.

**Common mistakes.**

- `day + 1` without the conversion. An `enum class` does not turn into a
  number by itself, which prevents mistakes such as adding two days.
  This is the error, from `exercises/17/14-enum-arithmetic.cpp`:

```
exercises/17/14-enum-arithmetic.cpp: In function ‘Day next_day(Day)’:
exercises/17/14-enum-arithmetic.cpp:10:16: error: no match for ‘operator+’ (operand types are ‘Day’ and ‘int’)
   10 |     return day + 1;
      |            ~~~ ^ ~
      |            |     |
      |            Day   int
```

- Converting to `int` but forgetting to convert back. An `int` does not
  turn into a `Day` by itself either, so
  `return static_cast<int>(day) + 1;` in a function that returns `Day`
  does not compile.
- Writing `is_weekend` as `day >= Day::saturday`. It works with this
  order of values, but it breaks silently when the order changes. Name
  the days you mean.

## Problem 3 — Contacts

**How to think about it.** The first part is a loop with an `if`. For
the second, `std::ranges::max` with a projection compares by age and
returns the whole contact.

```cpp
for (const Contact& contact : contacts) {
    if (contact.city == "Bandung") {
        std::cout << contact.name << "\n";
    }
}

const Contact& oldest = std::ranges::max(contacts, {}, &Contact::age);
std::cout << "oldest: " << oldest.name << "\n";
```

    Keiko
    Sari
    oldest: Arif

`oldest` is a `const Contact&`: a reference to the element inside the
vector, not a copy. That is safe here because the vector lives until
the end of `main` and is not changed in between.

Without the projection, you would write the search yourself: start
with `contacts[0]`, and replace it whenever a contact is older. That
loop is a good exercise to write once. The algorithm says the same in
one line, and the name `max` tells the reader what it does.

**Common mistakes.**

- `std::ranges::max(contacts)` without the projection. The compiler
  does not know how to compare two contacts, and the error message is
  long. Look for the line with `error:` and `operator<`.
- `std::ranges::max(contacts, {}, &Contact::age)` on an empty vector.
  There is no oldest contact then, and the result is undefined
  behaviour. Check `contacts.empty()` first in a real program.
- When two contacts have the same highest age, `max` returns the first
  of them. If the order of the vector matters for the answer, say so in
  a comment.

## Challenge — A deck of cards

**How to think about it.** Build it from the bottom up: the suit, the
card, text for each, then the deck from two nested loops, 4 times 13.

Plan the types first. A suit is one of four fixed values, so it is an
`enum class`. A card is a suit and a rank together, so it is a struct.
The rank stays an `int` from 1 to 13, because you calculate with ranks
and they have a natural order. Only the names for 1, 11, 12 and 13 need
special text.

```cpp
std::vector<Card> make_deck() {
    std::vector<Card> deck;
    for (Suit suit : {Suit::clubs, Suit::diamonds, Suit::hearts, Suit::spades}) {
        for (int rank = 1; rank <= 13; ++rank) {
            deck.push_back({suit, rank});
        }
    }
    return deck;
}
```

```cpp
std::vector<Card> deck = make_deck();
std::random_device seed;
std::mt19937 generator(seed());
std::ranges::shuffle(deck, generator);

for (const Card& card : deck | std::views::take(5)) {
    std::cout << to_string(card) << "\n";
}
```

One possible hand:

    4 of spades
    5 of spades
    2 of diamonds
    7 of clubs
    7 of hearts

The outer loop runs over a list of the four suits written in braces.
For each suit, the inner loop runs 13 times, so the deck gets 4 × 13 =
52 cards. Before the shuffle, the deck starts with the ace of clubs, 2
of clubs, and so on, and ends with the king of spades.

`std::views::take(5)` from Chapter 16 looks at the first five cards
after the shuffle without copying them. Because the deck has no
duplicates, the five cards are always different.

The file has two functions named `to_string`, one for a suit and one for
a card. They are overloads, so the compiler picks the right one. Inside
the card version, `std::to_string(card.rank)` is the library's function
for numbers. The `std::` makes sure the compiler looks there, and not at
your two overloads.

The `switch` on the rank needs a `break` after each case. Without one,
the program falls through into the next case. From
`exercises/17/15-fallthrough.cpp`, where `case 1` has no `break`:

```cpp
switch (rank) {
case 1:
    name = "ace";
case 11:
    name = "jack";
    break;
default:
    name = std::to_string(rank);
    break;
}
```

    exercises/17/15-fallthrough.cpp: In function ‘std::string rank_name(int)’:
    exercises/17/15-fallthrough.cpp:14:16: warning: this statement may fall through [-Wimplicit-fallthrough=]
       14 |         name = "ace";
          |                ^~~~~
    exercises/17/15-fallthrough.cpp:15:5: note: here
       15 |     case 11:
          |     ^~~~

    jack jack 7

The ace becomes a jack: the program sets `"ace"`, falls into `case 11`
and sets `"jack"`. `-Wextra` turns on the fall-through warning, which
is one reason to always compile with it. The suit's `switch` does not
need `break`, because every case ends with `return`.

**Common mistakes.**

- Drawing five random cards in place of shuffling. Then the same card
  can appear twice.
- A rank loop from 0 to 12, or from 1 while `rank < 13`. Count the deck
  with `deck.size()` once; it must be 52.
