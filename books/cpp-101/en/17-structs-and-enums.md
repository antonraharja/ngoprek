# 17. Structs and enums

Real things have several properties. A book has a title, a number of
pages, and you have finished it or not. With separate vectors for titles
and pages, it is easy to mix them up. A **struct** keeps them together
in a new type.

## The problem with separate vectors

Here is a shelf of books kept in two vectors. Element 0 of `titles`
belongs to element 0 of `pages`, element 1 to element 1, and so on. The
program sorts the titles.

From `exercises/17/04-parallel-vectors.cpp`:

```cpp
std::vector<std::string> titles = {"Laskar Pelangi", "Dune", "Emma"};
std::vector<int> pages = {529, 688, 474};

// Sort the titles alphabetically. The pages stay where they were.
std::ranges::sort(titles);

for (std::size_t i = 0; i < titles.size(); ++i) {
    std::cout << titles[i] << ": " << pages[i] << " pages\n";
}
```

    Dune: 529 pages
    Emma: 688 pages
    Laskar Pelangi: 474 pages

Every line is wrong. "Dune" has 688 pages, not 529. `sort` moved the
titles, but it knows nothing about the second vector, so the pages
stayed where they were. The link between a title and its page count
existed only in your head, as "same index". The compiler cannot check
that.

Vectors that must stay in step like this are called **parallel
vectors**. They work until somebody sorts, removes or inserts in one of
them and forgets the other. The cure is to put the values that belong
together into one value, and keep a single vector of those.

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

A struct definition is a recipe, like the plan of a house. It tells the
compiler two things: which members a `Book` has, and how much memory one
`Book` needs. In memory, a `Book` is its three members stored next to
each other. Copying a `Book` copies all three. Destroying it destroys
all three.

The semicolon is easy to forget, because a function body ends with `}`
alone. From `exercises/17/05-missing-semicolon.cpp`:

    exercises/17/05-missing-semicolon.cpp:9:2: error: expected ‘;’ after struct definition
        9 | }
          |  ^
          |  ;

The compiler even shows where the `;` should go. The rule exists
because a struct definition can be followed by a variable name, in the
style of `struct { int x; } point;`, and the compiler must know where
the whole statement ends. Nobody writes that today, but the rule stays.

::: warn
Give every member a default, such as `int pages = 0;`. A member without
one, in a variable created without values (`Book book;`), holds whatever
was in that piece of memory before. Reading it is undefined behaviour,
and g++ does not always warn about it. A `std::string` member is the
exception: it starts empty on its own.
:::

## Using it

From `exercises/17/01-struct.cpp`:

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
- `{"Emma", 474}` inside the vector creates a `Book` too. The compiler
  knows that the vector holds books, so it does not need the type name.

Filling in order is short, but you have to remember the order of the
members. `Book{"Dune", 612}` is clear. `Rectangle{1080, 1920}` is not:
is that the width or the height? Designated initialisers answer that in
the code itself. Use them when the meaning of the numbers is not
obvious.

The order rule for designated initialisers exists because the members
are always created from top to bottom. Writing them in a different
order would suggest a different order of creation. From
`exercises/17/06-designated-order.cpp`:

    exercises/17/06-designated-order.cpp: In function ‘int main()’:
    exercises/17/06-designated-order.cpp:16:44: warning: missing initializer for member ‘Book::title’ [-Wmissing-field-initializers]
       16 |     Book book{.pages = 612, .title = "Dune"};
          |                                            ^
    exercises/17/06-designated-order.cpp:16:44: error: designator order for field ‘Book::title’ does not match declaration order in ‘Book’

Read the `error:` line. The `warning:` before it is a side effect: after
the failed `.title`, the compiler considers `title` not set.

A struct is a type like any other. You can copy it, pass it to a
function, return it, and put it in a vector. Pass it as a `const`
reference when the function only reads it.

## Copies and references

A struct variable holds its members directly. Assigning it to another
variable copies every member, exactly as with an `int`.

From `exercises/17/08-copies.cpp`:

```cpp
struct Player {
    std::string name;
    int health = 100;
};

void hit_copy(Player player) {
    player.health -= 30;
}

void hit(Player& player) {
    player.health -= 30;
}

int main() {
    Player keiko{"Keiko"};
    Player backup = keiko;  // a complete, separate copy

    hit_copy(keiko);
    std::cout << "after hit_copy: " << keiko.health << "\n";

    hit(keiko);
    std::cout << "after hit:      " << keiko.health << "\n";
    std::cout << "backup:         " << backup.health << "\n";
```

    after hit_copy: 100
    after hit:      70
    backup:         100

The rules from Chapter 13 apply without change:

- `hit_copy` gets its own `Player`. It changes the copy, which
  disappears at the end of the function.
- `hit` gets a reference, so it changes `keiko` itself.
- `Player keiko{"Keiko"}` sets only the name, so `health` starts at its
  default, 100.
- `backup` was copied before the hits. It is a separate player, and it
  still has 100.

Copying a struct with a `std::string` and a `std::vector` inside copies
all the text and all the elements. That is why a function that only
reads a struct takes `const Player&`. It is the same rule as for
strings: small values by value, larger ones by `const` reference.

## Returning several values

A function returns one value. When it has to give back several, return
a struct that holds them:

```cpp
struct Stats {
    int lowest = 0;
    int highest = 0;
    double average = 0;
};

// The vector must not be empty.
Stats summarise(const std::vector<int>& values) {
    Stats result{values[0], values[0], 0};
    int sum = 0;
    for (int value : values) {
        result.lowest = std::min(result.lowest, value);
        result.highest = std::max(result.highest, value);
        sum += value;
    }
    result.average = static_cast<double>(sum) / values.size();
    return result;
}
```

```cpp
std::vector<int> scores = {72, 95, 64, 88};

Stats stats = summarise(scores);
std::cout << std::format("lowest {}, highest {}, average {:.1f}\n", stats.lowest,
                         stats.highest, stats.average);

auto [low, high, average] = summarise({5, 3, 9});
std::cout << std::format("lowest {}, highest {}, average {:.1f}\n", low, high, average);
```

    lowest 64, highest 95, average 79.8
    lowest 3, highest 9, average 5.7

The first call keeps the result in a variable and reads the members
with a dot. The second uses a **structured binding**, which you met
with maps in Chapter 15: `auto [low, high, average]` takes the struct
apart into three new variables, in the order of the members. The names
in the brackets are yours to choose. Only the order matters.

The second call also passes `{5, 3, 9}` where a vector is expected. The
compiler creates a temporary vector from the braces, as it does for
`std::vector<int> scores = {72, 95, 64, 88};`. The temporary exists
until the end of the statement, which is long enough, because the result is
copied out before that.

Without a struct, you would need three functions that each loop over
the values, or reference parameters that the function fills in. The
struct is shorter, and the call shows clearly what comes out.

::: try-this
In `exercises/17/07-stats.cpp`, add a member `count` to `Stats` and fill
it in `summarise`. Compile. The structured binding now fails, because it
needs exactly one name per member. Add a fourth name to fix it.
:::

## Structs inside structs

A member can have any type: a string, a vector, or another struct.

From `exercises/17/09-team.cpp`:

```cpp
struct Player {
    std::string name;
    int score = 0;
};

struct Team {
    std::string name;
    std::vector<Player> players;
};

int total_score(const Team& team) {
    int total = 0;
    for (const Player& player : team.players) {
        total += player.score;
    }
    return total;
}
```

```cpp
Team team{"Garuda", {{"Keiko", 70}, {"Arif", 95}}};
team.players.push_back({"Sari", 82});
team.players[0].score += 10;

for (const Player& player : team.players) {
    std::cout << std::format("{:<6}{:>4}\n", player.name, player.score);
}
std::cout << std::format("{} scored {} in total\n", team.name, total_score(team));
```

    Keiko   80
    Arif    95
    Sari    82
    Garuda scored 257 in total

The initialiser of `team` has braces inside braces. The outer pair is
the `Team`: a name and a vector. The vector's braces hold two pairs, and
each pair is a `Player`. Read it from the outside in.

`team.players[0].score` is read from left to right too: the team, its
vector of players, element 0 of that vector, the score of that player.
Each dot or `[]` goes one level deeper.

## Sorting by a member

Algorithms from `std::ranges` accept a **projection**: which part of the
element to look at.

From `exercises/17/03-sort-structs.cpp`:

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

`&Player::score` means "the member `score` of a `Player`". This is a
new use of the `&` sign. It has nothing to do with the references of
Chapter 13: written in front of a type name, `::` and a member name, it
names that member of the type, without naming any one player. `sort`
then reads that member from each element. You only need it for
projections. The second
argument is the comparison. `{}` uses the normal one, smallest first.
`std::ranges::greater()` turns it around, so the highest score comes
first.

Without a projection, `sort` would have to compare two whole `Player`
values, and it does not know how. Chapter 19 shows how to teach a type
to compare itself. With a projection, `sort` compares only the scores,
but it still moves the whole players. The names travel with their
scores, which is exactly what the parallel vectors could not do.

You could also pass a lambda, as in Chapter 16:

```cpp
std::ranges::sort(players, [](const Player& a, const Player& b) {
    return a.score > b.score;
});
```

The projection says the same in one short line. Use a lambda when the
order depends on more than one member.

The same projection works with other algorithms:

| Call | Result |
|---|---|
| `std::ranges::sort(v, {}, &Player::score)` | sorted by score, lowest first |
| `std::ranges::max(v, {}, &Player::score)` | the player with the highest score |
| `std::ranges::find(v, "Arif", &Player::name)` | an iterator to the player named Arif |
| `std::ranges::count(v, 0, &Player::score)` | how many players scored 0 |

`max` returns the whole player, not only the score. That is usually
what you want: the name of the winner, not only the number.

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

int main() {
    Light light = Light::red;
    for (int i = 0; i < 4; ++i) {
        std::cout << to_string(light) << "\n";
        light = next(light);
    }
```

    red
    green
    yellow
    red

`main` starts at red and moves to the next light four times. An enum
does not print itself, so `exercises/17/02-enum-class.cpp` also has a
function `to_string`: a `switch` that returns `"red"` for `Light::red`,
and so on.

You write the type in front of the value: `Light::red`. A misspelled
value is a compile error.

Compare the three ways to store the state of a traffic light:

| Stored as | A wrong value such as | Caught |
|---|---|---|
| `int` (0, 1, 2) | `7` | never; the program runs with nonsense |
| `std::string` | `"gren"` | never; every comparison with it is false |
| `enum class Light` | `Light::gren` | by the compiler |

An `enum class` also documents itself. A function `Light next(Light)`
says what it takes and returns. `int next(int)` says nothing.

An `enum class` and `switch` go well together. If you forget a value and
have no `default`, g++ warns that it is not handled. That is why there
is no `default` here. The last `return` satisfies the compiler, which
considers that an enum could hold an unlisted value.

This is what the warning looks like. The enum in
`exercises/17/10-missing-case.cpp` has a fourth value, `flashing`, that
the `switch` does not handle:

    exercises/17/10-missing-case.cpp: In function ‘std::string to_string(Light)’:
    exercises/17/10-missing-case.cpp:13:12: warning: enumeration value ‘flashing’ not handled in switch [-Wswitch]
       13 |     switch (light) {
          |            ^

    unknown

The program still compiles and runs, and it reaches the last `return`.
With a `default:` in the `switch`, the compiler would assume that you
had thought of every other value, and there would be no warning. The
warning is worth more than the `default`.

The warning names `to_string`, the function that turns a `Light` into
text, because that is where the `switch` is.

::: try-this
Add a value `flashing` to `Light` in `exercises/17/02-enum-class.cpp`
and compile. Read the warnings. They list every `switch` that has to
change.
:::

## The numbers behind an enum

Inside, each value of an enum is a whole number. The first is 0, the
next 1, and so on. You can choose the numbers yourself.

From `exercises/17/11-enum-values.cpp`:

```cpp
enum class Level { easy = 1, normal = 2, hard = 5 };

int bonus(Level level) {
    using enum Level;
    switch (level) {
    case easy:
        return 0;
    case normal:
        return 10;
    case hard:
        return 50;
    }
    return 0;
}

int main() {
    Level level = Level::hard;
    std::cout << "hard is " << static_cast<int>(level) << "\n";
    std::cout << "bonus " << bonus(level) << "\n";

    Level from_number = static_cast<Level>(2);
    std::cout << std::boolalpha;
    std::cout << "2 is normal: " << (from_number == Level::normal) << "\n";
    std::cout << "easy < hard: " << (Level::easy < Level::hard) << "\n";
```

    hard is 5
    bonus 50
    2 is normal: true
    easy < hard: true

- `static_cast<int>(level)` gives the number. An `enum class` never
  turns into a number by itself, so `level + 1` does not compile. The
  error is shown below the list, for the same mistake with a `Day`
  (`day + 1`).
- `static_cast<Level>(2)` goes the other way. The compiler trusts you
  here: `static_cast<Level>(3)` also compiles, and gives a `Level` that
  is none of the listed values. This is the case the last `return`
  after the `switch` is for.
- Values of the same enum can be compared with `<` and `>`. They
  compare by their numbers, so list them in a sensible order.
- `using enum Level;` inside the function lets you write `easy` in
  place of `Level::easy`. It is new in C++20. Keep it inside a function
  or a `switch`, so the short names do not spread through the file.

This is the error for arithmetic on an enum, from
`exercises/17/14-enum-arithmetic.cpp`:

    exercises/17/14-enum-arithmetic.cpp: In function ‘Day next_day(Day)’:
    exercises/17/14-enum-arithmetic.cpp:10:16: error: no match for ‘operator+’ (operand types are ‘Day’ and ‘int’)
       10 |     return day + 1;
          |            ~~~ ^ ~
          |            |     |
          |            Day   int

"No match for `operator+`" means that there is no `+` for these two
types. The marks under the line show the type of each side: a `Day` and
an `int`. The rule is deliberate. Adding 1 to a day might mean "the next
day", but adding two days, or a day and a price, means nothing, and the
compiler cannot tell these apart. So you convert explicitly, and the
conversion shows the reader what you meant.

You rarely need the numbers. Use them when the values have a real
order, or when you have to store an enum as a number in a file.

## A struct with an enum

Structs and enums work together. A task has a title, a priority from a
fixed list, and a done flag:

```cpp
enum class Priority { low, medium, high };

struct Task {
    std::string title;
    Priority priority = Priority::medium;
    bool done = false;
};
```

```cpp
std::vector<Task> tasks = {
    {"Water the plants", Priority::low},
    {"Finish homework", Priority::high},
    {"Buy bread"},
    {"Fix bike", Priority::high, true},
};

std::ranges::stable_sort(tasks, std::ranges::greater(), &Task::priority);
for (const Task& task : tasks) {
    std::cout << (task.done ? "[x] " : "[ ] ") << task.title << " (" << to_string(task.priority)
              << ")\n";
}

auto open = std::ranges::count(tasks, false, &Task::done);
std::cout << open << " tasks open\n";
```

    [ ] Finish homework (high)
    [x] Fix bike (high)
    [ ] Buy bread (medium)
    [ ] Water the plants (low)
    3 tasks open

- `to_string(task.priority)` is a `switch` like the one for `Light`; it
  is in `exercises/17/12-tasks.cpp`.
- `{"Buy bread"}` sets only the title. The priority and the done flag
  get their defaults, `medium` and `false`.
- Because `Priority` values compare by their numbers, `high` is the
  greatest, and `greater()` puts high-priority tasks first.
- `std::ranges::stable_sort` keeps elements that compare equal in their
  old order. Both high tasks keep the order they had in the vector.
  Plain `sort` may swap them, so use `stable_sort` when that matters.
- `std::ranges::count` with a projection counts the tasks whose `done`
  member is `false`.

## The older enum

C++ also has an older `enum`, without `class`. You will see it in older
code and in C libraries.

From `exercises/17/13-plain-enum.cpp`:

```cpp
enum Color { red, green, blue };

int main() {
    Color color = green;
    int number = color + 10;  // converts to int by itself
    std::cout << number << "\n";

    int red_apples = red;  // the name red is visible everywhere
    std::cout << red_apples << "\n";
```

    11
    0

It has two problems that `enum class` fixes:

| | `enum Color` | `enum class Color` |
|---|---|---|
| Name of a value | `red` | `Color::red` |
| Turns into `int` by itself | yes, `color + 10` compiles | no, needs `static_cast` |
| Two enums with a value `red` | clash | fine |

Because the names are visible everywhere, a second enum with a value
`red`, or a variable named `red`, clashes with this one. And because a
`Color` turns into an `int` without asking, mistakes like adding a
colour to a score compile without a word. Use `enum class` in your own
code.

::: try-this
In `exercises/17/12-tasks.cpp`, add a value `urgent` after `high` in
`Priority` and compile. Read the warning and handle the new value in
`to_string`. Then give one task `Priority::urgent`. Where does it appear
in the sorted list, and why?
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
