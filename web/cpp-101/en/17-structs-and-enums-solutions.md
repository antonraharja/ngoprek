# 17. Structs and enums — Homework solutions

The solution files are in `exercises/17/homework/solutions/`.

## Problem 1 — Rectangle

**How to think about it.** The data goes in the struct. The functions
take one rectangle in place of two loose numbers, so width and height
cannot get swapped in a call.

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

**Common mistakes.**

- `day + 1` without the conversion. An `enum class` does not turn into a
  number by itself, which prevents mistakes such as adding two days.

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

## Challenge — A deck of cards

**How to think about it.** Build it from the bottom up: the suit, the
card, text for each, then the deck from two nested loops, 4 times 13.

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

    6 of diamonds
    king of diamonds
    10 of diamonds
    jack of diamonds
    jack of clubs

The file has two functions named `to_string`, one for a suit and one for
a card. They are overloads, so the compiler picks the right one.

**Common mistakes.**

- Drawing five random cards in place of shuffling. Then the same card
  can appear twice.
