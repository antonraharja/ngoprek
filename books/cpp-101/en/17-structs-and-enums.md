# 17. Structs and enums

Real things have several properties. A book has a title, a number of
pages, and you have finished it or not. With separate vectors for titles
and pages, it is easy to mix them up. A **struct** keeps them together
in a new type.

## Defining a struct

```cpp
struct Book {
    std::string title;
    int pages = 0;
    bool finished = false;
};
```

This defines a type named `Book` with three **members**. Note the
semicolon after the closing brace. The default values apply when no
value is given. No book exists yet; this is only the plan.

Type names in this book start with a capital letter, so they are easy to
tell from variables.

## Using it

```cpp
void print(const Book& book) {
    std::cout << std::format("{} ({} pages){}\n", book.title, book.pages,
                             book.finished ? ", finished" : "");
}

int main() {
    Book first{"Laskar Pelangi", 529, true};
    Book second{.title = "Dune", .pages = 612};

    second.pages = 688;
    second.finished = true;

    std::vector<Book> shelf = {first, second, {"Emma", 474}};
    for (const Book& book : shelf) {
        print(book);
    }
```

    Laskar Pelangi (529 pages), finished
    Dune (688 pages), finished
    Emma (474 pages)

- `Book first{"Laskar Pelangi", 529, true};` fills the members in order.
- `Book second{.title = "Dune", .pages = 612};` names them. These are
  **designated initialisers**, new in C++20. The names must be in the
  same order as in the struct, and those left out get their default.
- The dot reaches a member: `second.pages`.

A struct is a type like any other. You can copy it, pass it to a
function, return it, and put it in a vector. Pass it as a `const`
reference when the function only reads it.

Returning a struct is also the clean way to return several values from
a function.

## Sorting by a member

Algorithms from `std::ranges` accept a **projection**: which part of the
element to look at.

```cpp
std::vector<Player> players = {{"Keiko", 70}, {"Arif", 95}, {"Sari", 82}};

std::ranges::sort(players, {}, &Player::name);
for (const auto& [name, score] : players) {
    std::cout << name << " ";
}
std::cout << "\n";

std::ranges::sort(players, std::ranges::greater(), &Player::score);
for (const auto& [name, score] : players) {
    std::cout << name << " " << score << "\n";
}
```

    Arif Keiko Sari
    Arif 95
    Sari 82
    Keiko 70

`&Player::score` means "the member `score` of a `Player`". The second
argument is the comparison. `{}` uses the normal one, smallest first.

## enum class

Some values come from a short, fixed list: the colours of a traffic
light, the suits of a deck, the state of a game. You could use numbers
or strings, but nothing would stop you from writing 7 or `"gren"`. An
`enum class` defines a type with exactly the values you list:

```cpp
enum class Light { red, yellow, green };

Light next(Light light) {
    switch (light) {
    case Light::red:
        return Light::green;
    case Light::green:
        return Light::yellow;
    case Light::yellow:
        return Light::red;
    }
    return Light::red;
}
```

    red
    green
    yellow
    red

You write the type in front of the value: `Light::red`. A misspelled
value is a compile error.

An `enum class` and `switch` go well together. If you forget a value and
have no `default`, g++ warns that it is not handled. That is why there
is no `default` here. The last `return` satisfies the compiler, which
considers that an enum could hold an unlisted value.

An enum does not print itself, so the example has its own `to_string`.

::: try-this
Add a value `flashing` to `Light` and compile. Read the warnings. They
list every `switch` that has to change.
:::

## Homework

::: homework
### Problem 1 — Rectangle

Open `exercises/17/homework/01-rectangle.cpp`. Define a struct
`Rectangle` with a width and a height, and the functions `area` and
`is_square`. Try them with a screen of 1920 by 1080 and a tile of 32 by
32.

### Problem 2 — Weekday

Open `exercises/17/homework/02-weekday.cpp`. Define an `enum class Day`
and the functions `is_weekend` and `next_day`. After Sunday comes
Monday.

### Problem 3 — Contacts

Open `exercises/17/homework/03-contacts.cpp`. Print everyone who lives
in Bandung, then the oldest contact.

### Challenge — A deck of cards

Open `exercises/17/homework/04-cards.cpp`. Define `Suit` and `Card`,
build a deck of 52 cards, shuffle it and deal five. Print them like
`queen of hearts`. `std::ranges::shuffle(deck, generator)` from
`<algorithm>` shuffles with a generator from Chapter 11.
:::

Stuck or finished? Open the
[homework solutions page](17-structs-and-enums-solutions.html).
